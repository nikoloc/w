#ifndef W_BUFFER_H
#define W_BUFFER_H

#include <wayland-client-protocol.h>

#include "ints.h"
#include "list.h"
#include "w_connection.h"

struct w_buffer {
    struct wl_buffer *wl_buffer;
    struct wl_shm_pool *wl_shm_pool;

    struct w_buffer_pool *pool;

    u32 *data;
    size_t size;

    struct list link;
};

struct w_buffer_pool {
    struct wl_shm *wl_shm;

    int count, max_count;
    struct list buffers;
};

struct w_buffer_pool *
w_buffer_pool_create(struct w_connection *conn, int max_cache_count);

void
w_buffer_pool_destroy(struct w_buffer_pool *pool);

struct w_buffer *
w_buffer_pool_get_buffer(struct w_buffer_pool *pool, int width, int height, float scale);

#endif
