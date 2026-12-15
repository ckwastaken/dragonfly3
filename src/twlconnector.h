#ifndef TWLCONNECTOR_H
#define TWLCONNECTOR_H

#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef uint32_t twl_window_id;

typedef struct {
    void (*on_window_map)(twl_window_id id, pid_t pid, const char *title, const char *app_id, void *user_data);
    void (*on_window_unmap)(twl_window_id id, void *user_data);
    void *user_data;
} twl_callbacks;

/* Lifecycle */
int twl_run(const char *startup_cmd, const twl_callbacks *callbacks);
const char *twl_wait_until_ready(void);
void twl_exit(void);

/* Window Management (Thread-Safe) */
void twl_window_move(twl_window_id id, int x, int y);
void twl_window_resize(twl_window_id id, int width, int height);
void twl_window_set_geometry(twl_window_id id, int x, int y, int width, int height);
void twl_window_focus(twl_window_id id);
void twl_window_close(twl_window_id id);
void twl_window_set_maximized(twl_window_id id, bool maximized);
void twl_window_set_fullscreen(twl_window_id id, bool fullscreen);

/* Display Control (Thread-Safe) */
void twl_set_display_power(bool on);

#ifdef __cplusplus
}
#endif

#endif // TWLCONNECTOR_H