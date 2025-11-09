#ifndef W_OUTPUT_H
#define W_OUTPUT_H

#include "w_connection.h"

struct w_output;

struct w_output_listener {
    void (*destroy)(struct w_output *output);
    void (*update)(struct w_output *output);
};

struct w_output_state {
    enum wl_output_subpixel subpixel;
    enum wl_output_transform transform;
    int width, height, refresh;
    float scale;

    char *name, *description;
};

struct w_output {
    struct wl_output *wl_output;
    struct w_output_listener *listener;
    struct w_output_state current, pending;

    uint32_t name;  // wayland object id

    struct wl_list link;

    void *data;
};

struct w_output_manager;

struct w_output_manager_listener {
    void (*new_output)(struct w_output_manager *manager, struct w_output *output);
};

struct w_output_manager {
    struct w_connection *conn;

    struct wl_list outputs;
    struct w_output_manager_listener *listener;

    void *data;
};

struct w_output *
w_output_create(struct w_connection *conn, struct w_interface *interface);

void
w_output_add_listener(struct w_output *output, struct w_output_listener *listener);

void
w_output_destroy(struct w_output *output);

struct w_output_manager *
w_output_manager_create(struct w_connection *conn);

void
w_output_manager_add_listener(struct w_output_manager *manager, struct w_output_manager_listener *listener);

void
w_output_manager_destroy(struct w_output_manager *manager);

#endif
