#include "w_buffer.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>
#include <wayland-client-protocol.h>

#include "alloc.h"
#include "ints.h"
#include "list.h"
#include "macros.h"

static void
random_name(char *dest) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);

    u64 r = ts.tv_nsec;
    for(int i = 0; i < 6; i++) {
        dest[i] = 'A' + (r & 15) + (r & 16) * 2;
        r >>= 5;
    }
}

static int
create_shm_file(void) {
    int retries = 100;
    do {
        char name[] = "/shm-XXXXXX";
        random_name(name + sizeof(name) - 7);
        retries--;

        int fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
        if(fd >= 0) {
            shm_unlink(name);
            return fd;
        }
    } while(retries > 0 && errno == EEXIST);

    return -1;
}

static int
allocate_shm_file(size_t size) {
    int fd = create_shm_file();
    if(fd < 0) {
        return -1;
    }

    int ret = ftruncate(fd, size);
    if(ret < 0) {
        close(fd);
        return -1;
    }

    return fd;
}

static void
w_buffer_destroy(struct w_buffer *buffer) {
    wl_buffer_destroy(buffer->wl_buffer);
    wl_shm_pool_destroy(buffer->wl_shm_pool);
    munmap(buffer->data, buffer->size);

    free(buffer);
}

static void
insert_sorted(struct w_buffer_pool *pool, struct w_buffer *buffer) {
    // list is always sorted in the ascending order
    list_for_each(struct w_buffer, iter, &pool->buffers, link) {
        if(iter->size > buffer->size) {
            list_insert(iter->link.prev, &buffer->link);
            return;
        }
    }

    list_insert(pool->buffers.prev, &buffer->link);
}

static void
buffer_put(struct w_buffer *buffer) {
    struct w_buffer_pool *pool = buffer->pool;

    // cache this chunk for later use
    if(pool->count < pool->max_count) {
        list_insert(&pool->buffers, &buffer->link);
        pool->count++;
    } else {
        // cache this chunk if its larger than some other in cache
        struct w_buffer *first = container_of(pool->buffers.next, struct w_buffer, link);
        if(first->size >= buffer->size) {
            // this chunk is smaller than any, so we have no use for it
            w_buffer_destroy(buffer);
        } else {
            // we remove the first one, and insert this one in the list instead
            list_remove(&first->link);
            w_buffer_destroy(first);
            insert_sorted(pool, buffer);
        }
    }
}

static void
handle_release(void *data, struct wl_buffer *wl_buffer) {
    unused(wl_buffer);

    struct w_buffer *buffer = data;
    buffer_put(buffer);
}

static const struct wl_buffer_listener wl_buffer_listener = {
        .release = handle_release,
};

static struct w_buffer *
buffer_create(struct w_buffer_pool *pool, int width, int height, float scale) {
    size_t stride = width * 4 * scale;
    size_t size = stride * height * scale;

    int fd = allocate_shm_file(size);
    if(fd < 0) {
        return NULL;
    }

    u32 *data = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if(data == MAP_FAILED) {
        close(fd);
        return NULL;
    }

    struct w_buffer *buffer = alloc(sizeof(*buffer));
    buffer->size = size;
    buffer->pool = pool;
    buffer->wl_shm_pool = wl_shm_create_pool(pool->wl_shm, fd, size);
    buffer->wl_buffer =
            wl_shm_pool_create_buffer(buffer->wl_shm_pool, 0, width, height, stride, WL_SHM_FORMAT_ARGB8888);
    buffer->data = data;

    close(fd);
    wl_buffer_add_listener(buffer->wl_buffer, &wl_buffer_listener, buffer);

    return buffer;
}

struct w_buffer *
w_buffer_pool_get_buffer(struct w_buffer_pool *pool, int width, int height, float scale) {
    size_t size = width * scale * height * scale * 4;

    // lookup cached ones
    list_for_each_safe(struct w_buffer, iter, &pool->buffers, link) {
        if(size <= iter->size) {
            // and return if there is a large enough chunk
            list_remove(&iter->link);
            pool->count--;
            return iter;
        }
    }

    // else create a new one
    return buffer_create(pool, width, height, scale);
}

struct w_buffer_pool *
w_buffer_pool_create(struct w_connection *conn, int max_cache_count) {
    struct w_interface *interface = w_connection_get_interface(conn, "wl_shm");
    if(interface == NULL) {
        return NULL;
    }

    struct w_buffer_pool *pool = alloc(sizeof(*pool));
    pool->wl_shm = wl_registry_bind(conn->wl_registry, interface->name, &wl_shm_interface, interface->version);
    pool->max_count = max_cache_count;

    list_init(&pool->buffers);

    return pool;
}

void
w_buffer_pool_destroy(struct w_buffer_pool *pool) {
    // destroy the cached memory chunks
    list_for_each_safe(struct w_buffer, iter, &pool->buffers, link) {
        w_buffer_destroy(iter);
    }

    wl_shm_destroy(pool->wl_shm);
    free(pool);
}
