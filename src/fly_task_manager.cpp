//
// Created by may on 11/26/26.
//

#include "fly_task_manager.h"

#include <filesystem>
#include <iostream>

#include "buildconfigs.h"
#include "include/cef_app.h"
#include "include/cef_browser.h"
#include "include/wrapper/cef_helpers.h"


// compositor bridge
#include "twlconnector.h"
#include <functional>
#include <mutex>
#include <queue>
#include <string>
#include <unordered_map>
#include <unistd.h>

#include "CompositorBridge.h"


namespace FTM {
    const std::string url = "file:" + std::filesystem::current_path().string() + "/../test_files/";

    CefRefPtr<CefClient> G_client;
    CefBrowserSettings G_settings;
    CefRefPtr<CefDictionaryValue> G_extra_info = nullptr;
    CefRefPtr<CefRequestContext> G_request_context = nullptr;

    void InitalizationLogic(
        CefRefPtr<CefClient> client,
        const CefBrowserSettings & settings
    ) {
        G_client = client;
        G_settings = settings;

        /*
        std::cout << "device - " +
            configs::make + " " + configs::model
        + " (" + std::to_string(configs::major) + "."
        + std::to_string(configs::minor) + "."
        + std::to_string(configs::patch) + ")";
        */
    }

    void New(std::string url) {
        std::cout << "\033[30;42mSPAWNED new flytask: " << url << "\033[0m" << std::endl;

        CefWindowInfo window_info;
        //window_info.runtime_style = CEF_RUNTIME_STYLE_ALLOY;
        window_info.bounds = CefRect(0, 0, 414, 848);
        CefString(&window_info.window_name) = "a";

        // Register what to do as soon as the compositor maps it
        CompositorBridge::instance().on_next_window([](twl_window_id id) {
            std::cout << "New window: " << id << std::endl;
            twl_window_set_geometry(id, 0, 0, 300, 500);
        });

        CefBrowserHost::CreateBrowser(
            window_info, G_client, url, G_settings, nullptr, nullptr);
    }
}
