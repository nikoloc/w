#include "w_output.h"

#include <string.h>

#include "macros.h"

void
handle_geometry(void *data, struct wl_output *wl_output, int32_t x, int32_t y, int32_t physical_width,
        int32_t physical_height, int32_t subpixel, const char *make, const char *model, int32_t transform) {
    unused(wl_output), unused(x), unused(y), unused(physical_width), unused(physical_height), unused(make),
            unused(model);

    struct w_output *output = data;
    output->pending.subpixel = subpixel;
    output->pending.transform = transform;
}

void
handle_mode(void *data, struct wl_output *wl_output, uint32_t flags, int32_t width, int32_t height, int32_t refresh) {
    unused(wl_output), unused(flags);

    struct w_output *output = data;
    output->pending.width = width;
    output->pending.height = height;
    output->pending.refresh = refresh;
}

static void
output_state_copy(struct w_output_state *dest, struct w_output_state *src) {
    *dest = *src;
    dest->name = strdup(src->name);
    dest->description = strdup(src->description);
}

static void
output_state_destroy(struct w_output_state *state) {
    if(state->name) {
        free(state->name);
    }
    if(state->description) {
        free(state->description);
    }

    // reset the fields
    *state = (struct w_output_state){0};
}

void
handle_done(void *data, struct wl_output *wl_output) {
    unused(wl_output);

    struct w_output *output = data;

    // free the current state, and set the pending one to current. this gives the current state the ownership of `name`
    // and `description` strings, so we copy this state to the pending one which is going to be built upon in the next
    // events until the next `done` event
    output_state_destroy(&output->current);
    output->current = output->pending;
    output_state_copy(&output->pending, &output->current);

    if(output->listener && output->listener->update) {
        output->listener->update(output);
    }
}

void
handle_scale(void *data, struct wl_output *wl_output, int32_t factor) {
    unused(wl_output);

    struct w_output *output = data;
    output->pending.scale = factor;
}

void
handle_name(void *data, struct wl_output *wl_output, const char *name) {
    unused(wl_output);

    struct w_output *output = data;

    if(output->pending.name) {
        free(output->pending.name);
    }
    output->pending.name = strdup(name);
}

void
handle_description(void *data, struct wl_output *wl_output, const char *description) {
    unused(wl_output);

    struct w_output *output = data;

    if(output->pending.description) {
        free(output->pending.description);
    }
    output->pending.description = strdup(description);
}

const struct wl_output_listener output_listener = {
        .geometry = handle_geometry,
        .mode = handle_mode,
        .done = handle_done,
        .scale = handle_scale,
        .name = handle_name,
        .description = handle_description,
};

struct w_output *
w_output_create(struct w_connection *conn, struct w_interface *interface) {
    struct w_output *output = calloc(1, sizeof(*output));
    if(!output) {
        return NULL;
    }

    output->name = interface->name;
    output->wl_output = wl_registry_bind(conn->registry, interface->name, &wl_output_interface, interface->version);
    wl_output_add_listener(output->wl_output, &output_listener, output);

    return output;
}

void
w_output_add_listener(struct w_output *output, struct w_output_listener *listener) {
    output->listener = listener;
}

void
w_output_destroy(struct w_output *output) {
    if(output->listener && output->listener->destroy) {
        output->listener->destroy(output);
    }

    output_state_destroy(&output->current);
    output_state_destroy(&output->pending);

    wl_output_destroy(output->wl_output);
    free(output);
}

struct w_output_manager *
w_output_manager_create(struct w_connection *conn) {
    struct w_output_manager *manager = calloc(1, sizeof(*manager));
    if(!manager) {
        return NULL;
    }

    manager->conn = conn;
    conn->output_manager = manager;

    wl_list_init(&manager->outputs);

    struct w_interface *interface;
    wl_list_for_each(interface, &conn->interfaces, link) {
        if(strcmp(interface->protocol, "wl_output") == 0) {
            struct w_output *output = w_output_create(conn, interface);
            wl_list_insert(&manager->outputs, &output->link);
        }
    }

    return manager;
}

void
w_output_manager_add_listener(struct w_output_manager *manager, struct w_output_manager_listener *listener) {
    manager->listener = listener;

    // since there might already be some outputs we will call the handler right away
    if(listener->new_output) {
        struct w_output *output;
        wl_list_for_each(output, &manager->outputs, link) {
            listener->new_output(manager, output);
        }
    }
}

void
w_output_manager_destroy(struct w_output_manager *manager) {
    manager->conn->output_manager = NULL;

    struct w_output *output, *output_temp;
    wl_list_for_each_safe(output, output_temp, &manager->outputs, link) {
        w_output_destroy(output);
    }

    free(manager);
}
