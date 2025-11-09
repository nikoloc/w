#include "w_buffer.h"

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#include "macros.h"
#include "w_connection.h"

static void
random_name(char *dest) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);

    uint64_t r = ts.tv_nsec;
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
allocate_shm(size_t size) {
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
handle_release(void *data, struct wl_buffer *wl_buffer) {
    unused(wl_buffer);

    struct w_buffer *buffer = data;
    buffer->busy = false;
}

static const struct wl_buffer_listener buffer_listener = {
        .release = handle_release,
};

struct w_buffer_pool *
w_buffer_pool_create(struct w_connection *conn, int width, int height, int count) {
    if(!conn->shm) {
        goto err;
    }

    size_t stride = width * 4;
    size_t size = stride * height;

    int fd = allocate_shm(count * size);
    if(fd < 0) {
        goto err;
    }

    struct w_buffer_pool *pool = calloc(1, sizeof(*pool));
    if(!pool) {
        goto err_alloc;
    }

    pool->conn = conn;
    pool->fd = fd;
    pool->width = width;
    pool->height = height;
    pool->count = count;
    pool->wl_shm_pool = wl_shm_create_pool(conn->shm, fd, count * size);

    char *mapped = mmap(NULL, count * size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if(mapped == MAP_FAILED) {
        goto err_map;
    }

    pool->buffers = calloc(count, sizeof(*pool->buffers));
    if(!pool->buffers) {
        goto err_buffers;
    }

    for(int i = 0; i < count; i++) {
        pool->buffers[i].wl_buffer =
                wl_shm_pool_create_buffer(pool->wl_shm_pool, size * i, width, height, stride, WL_SHM_FORMAT_ARGB8888);
        pool->buffers[i].data = (uint32_t *)&mapped[i * size];

        wl_buffer_add_listener(pool->buffers[i].wl_buffer, &buffer_listener, &pool->buffers[i]);
    }

    return pool;

err_buffers:
    munmap(mapped, count * size);
err_map:
    wl_shm_pool_destroy(pool->wl_shm_pool);
    free(pool);
err_alloc:
    close(fd);
err:
    return NULL;
}

void
w_buffer_pool_destroy(struct w_buffer_pool *pool) {
    for(int i = 0; i < pool->count; i++) {
        wl_buffer_destroy(pool->buffers[i].wl_buffer);
    }

    size_t total = pool->count * pool->width * pool->height * 4;
    munmap(pool->buffers[0].data, total);
    wl_shm_pool_destroy(pool->wl_shm_pool);
    close(pool->fd);
    free(pool->buffers);
    free(pool);
}

struct w_buffer *
w_buffer_pool_get_buffer(struct w_buffer_pool *pool) {
    for(int i = 0; i < pool->count; i++) {
        if(!pool->buffers[i].busy) {
            pool->buffers[i].busy = true;
            return &pool->buffers[i];
        }
    }

    return NULL;
}
