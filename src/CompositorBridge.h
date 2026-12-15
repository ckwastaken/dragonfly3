#pragma once

#include "twlconnector.h"
#include <functional>
#include <mutex>
#include <queue>
#include <unistd.h>

class CompositorBridge {
public:
    using WindowCallback = std::function<void(twl_window_id)>;

    // Single shared instance accessible from any .cpp file
    static CompositorBridge &instance() {
        static CompositorBridge inst;
        return inst;
    }

    void on_next_window(WindowCallback cb) {
        std::lock_guard<std::mutex> lock(mtx_);
        queue_.push(std::move(cb));
    }

    twl_callbacks make_callbacks() {
        twl_callbacks cbs = {};
        cbs.on_window_map = &CompositorBridge::handle_map;
        cbs.on_window_unmap = &CompositorBridge::handle_unmap;
        cbs.user_data = this;
        return cbs;
    }

private:
    CompositorBridge() = default;

    static void handle_map(twl_window_id id, pid_t pid, const char *title,
                           const char *app_id, void *user_data) {
        auto *self = static_cast<CompositorBridge *>(user_data);
        if (pid != getpid()) {
            return;
        }

        WindowCallback cb;
        {
            std::lock_guard<std::mutex> lock(self->mtx_);
            if (!self->queue_.empty()) {
                cb = std::move(self->queue_.front());
                self->queue_.pop();
            }
        }

        if (cb) {
            cb(id);
        }
    }

    static void handle_unmap(twl_window_id id, void *user_data) {
        (void)id;
        (void)user_data;
    }

    std::mutex mtx_;
    std::queue<WindowCallback> queue_;
};