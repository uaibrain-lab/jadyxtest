// SPDX-FileCopyrightText: Copyright 2026 Jadyx Project
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <future>
#include <string>
#include <vector>
#include <windows.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.Gaming.Input.h>
#include "jadyx/app/boot_session.h"
#include "jadyx/app/boot_diag.h"
#include "jadyx/app/ps2_embedded_core_v2.h"
#include "jadyx/library/game_library.h"
#include "jadyx/library/play_history.h"
#include "jadyx/storage/storage_path.h"
#include "jadyx/storage/uwp_rom_storage.h"

namespace Jadyx {
inline constexpr int NativePs2Unavailable = 10001;
inline constexpr int NativePs2ReleaseFailed = 10003;

// Opt-in local package only. A marker is not a runtime proof: the actual ABI
// is checked on launch. Never load DLLs from user-writable game folders.
inline bool NativePs2Staged() {
    try {
        const std::filesystem::path root{
            winrt::Windows::ApplicationModel::Package::Current().InstalledLocation().Path().c_str()};
        return std::filesystem::is_regular_file(root / L"PS2-Native-Dependencies.json") &&
               std::filesystem::is_regular_file(root / L"uaibrain_ps2_embedded.dll");
    } catch (...) { return false; }
}

inline bool NativePs2Candidate(std::string_view path) {
    return ClassifyMediaPath(path) == MediaKind::PS2Disc;
}

// Runs on the owning CoreWindow UI thread. PCSX2 starts its own CPU thread;
// the Jadyx dispatcher remains responsive. No XAML app or second package.
inline int RunNativePs2(const winrt::Windows::UI::Core::CoreWindow& window,
                        const BootSurface& surface, const std::string& path) {
    if (!NativePs2Staged() || !NativePs2Candidate(path)) return NativePs2Unavailable;
    // Resolve only the existing authorized game-folder token, not arbitrary USB paths.
    // The physical path is transient; history and focus continue using the logical path.
    using namespace winrt::Windows::UI::Core;
    bool window_closed = false;
    bool focused = true;
    bool input_focus_lost = false;
    CoreWindow::Closed_revoker closed;
    CoreWindow::Activated_revoker activation;
    std::wstring native_game;
    try {
        closed = window.Closed(winrt::auto_revoke, [&](auto&&, auto&&) { window_closed = true; });
        activation = window.Activated(winrt::auto_revoke, [&](auto&&, const WindowActivatedEventArgs& args) {
            focused = args.WindowActivationState() != CoreWindowActivationState::Deactivated;
            if (!focused) input_focus_lost = true;
        });
        if (IsStoragePath(path)) {
            auto task = std::async(std::launch::async, [path] { return ResolveDirectExternalGame(path); });
            while (task.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {
                if (window_closed) { task.wait(); return 0; }
                window.Dispatcher().ProcessEvents(winrt::Windows::UI::Core::CoreProcessEventsOption::ProcessAllIfPresent);
                ::Sleep(16);
            }
            if (window_closed) return 0;
            native_game = task.get();
            if (native_game.empty()) { WriteDiag("PS2: authorized media has no direct FromApp access"); return 16; }
        } else {
            native_game = winrt::to_hstring(path).c_str();
        }
        window.Dispatcher().ProcessEvents(CoreProcessEventsOption::ProcessAllIfPresent);
        if (window_closed) return 0;
        if (native_game.empty() || !std::filesystem::path(native_game).is_absolute()) return 16;
    } catch (...) { WriteDiag("PS2: media resolution failed"); return 16; }
    // Keep the module loaded for the process lifetime: WinRT callbacks may
    // still have code addresses in it even after the VM/CPU thread is joined.
    static HMODULE module = nullptr;
    if (!module) module = LoadPackagedLibrary(L"uaibrain_ps2_embedded.dll", 0);
    if (!module) { WriteDiag("PS2: LoadPackagedLibrary failed"); return NativePs2Unavailable; }
    using GetApi = const UaiBrainPs2CoreApiV2* (*)();
    using Status = int (*)();
    const auto get_api = reinterpret_cast<GetApi>(GetProcAddress(module, "uaibrain_ps2_core_api_v2"));
    const auto state = reinterpret_cast<Status>(GetProcAddress(module, "uaibrain_ps2_core_session_state_v2"));
    const auto release = reinterpret_cast<Status>(GetProcAddress(module, "uaibrain_ps2_core_release_v2"));
    if (!get_api || !state || !release) { WriteDiag("PS2: ABI export missing"); return NativePs2Unavailable; }
    const auto api = get_api();
    if (!api || api->abi_version != UAIBRAIN_PS2_CORE_ABI_V2 ||
        api->struct_size < sizeof(UaiBrainPs2CoreApiV2) || !api->attach_xaml_surface ||
        !api->is_ready || !api->boot_disc || !api->poll_ui || !api->request_exit) {
        WriteDiag("PS2: ABI v2 table invalid");
        return NativePs2Unavailable;
    }
    bool attached = false;
    int result = 2;
    try {
        const auto local = winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path();
        if (window_closed) return 0;
        if (!surface.core_window || !surface.width || !surface.height) {
            WriteDiag("PS2: invalid initial CoreWindow surface");
            return NativePs2Unavailable;
        }
        attached = api->attach_xaml_surface(surface.core_window, surface.width, surface.height) != 0;
        if (!attached && !window_closed) WriteDiag("PS2: attach_xaml_surface failed");
        // The synchronous attach can outlast a queued Closed event. Give it a
        // chance to arrive before scheduling a new VM, but still release below.
        window.Dispatcher().ProcessEvents(CoreProcessEventsOption::ProcessAllIfPresent);
        int boot_result = -1;
        if (!window_closed && attached) {
            if (!api->is_ready()) {
                WriteDiag("PS2: engine thread not ready after attach");
            } else {
                boot_result = static_cast<int>(api->boot_disc(native_game.c_str(), local.c_str(), 0));
                if (boot_result != UAIBRAIN_PS2_V2_BOOT_ACCEPTED)
                    WriteDiag("PS2: boot_disc rejected, code " + std::to_string(boot_result));
            }
        }
        if (boot_result == UAIBRAIN_PS2_V2_BOOT_ACCEPTED) {
            using namespace winrt::Windows::UI::Core;
            using namespace winrt::Windows::Gaming::Input;
            using Clock = std::chrono::steady_clock;
            constexpr auto startup_limit = std::chrono::minutes(2);
            constexpr auto shutdown_limit = std::chrono::minutes(1);
            const auto startup_deadline = Clock::now() + startup_limit;
            auto shutdown_deadline = Clock::time_point::max();
            bool saw_active = false;
            bool exit_requested = false;
            bool user_exit_requested = false;
            int last_state = -1;
            // Require a release from the same connected pad, while focused.
            std::vector<Gamepad> released_pads;
            const auto chord = GamepadButtons::Menu | GamepadButtons::View;
            auto dispatcher = window.Dispatcher();
            for (;;) {
                dispatcher.ProcessEvents(CoreProcessEventsOption::ProcessAllIfPresent);
                api->poll_ui();
                const int current = state();
                if (current != last_state) {
                    WriteDiag("PS2: session state " + std::to_string(last_state) + " -> " +
                              std::to_string(current));
                    last_state = current;
                }
                if (current == 3 || current == 0) {
                    // A deliberate exit during startup is not a load failure.
                    // Keep genuine startup timeouts and unsolicited failures visible.
                    if (exit_requested && user_exit_requested)
                        result = RETURN_TO_LIBRARY;
                    break;
                }
                if (current == 4) {
                    result = window_closed ? 0 : ((saw_active || user_exit_requested) ? RETURN_TO_LIBRARY : 2);
                    break;
                }
                if (current == 2 && !saw_active) {
                    saw_active = true;
                    WriteDiag("PS2: VM initialized (not a first-frame claim)");
                    // Only record the launch; the v2 API cannot distinguish paused
                    // time yet. Never add a foreign title to Eden's playtime.bin.
                    try { PlaySession history{path, 0}; } catch (...) {}
                }
                bool exit_chord = false;
                if (input_focus_lost || !focused) {
                    released_pads.clear();
                    input_focus_lost = false;
                }
                if (focused && !window_closed) {
                    try {
                        std::vector<Gamepad> next_released;
                        for (const auto& pad : Gamepad::Gamepads()) {
                            const auto buttons = pad.GetCurrentReading().Buttons;
                            const bool armed = std::find(released_pads.begin(), released_pads.end(), pad) != released_pads.end();
                            if ((buttons & chord) == chord) {
                                if (armed) exit_chord = true;
                            } else if ((buttons & chord) == GamepadButtons::None || armed) {
                                next_released.push_back(pad);
                            }
                        }
                        released_pads.swap(next_released);
                    } catch (...) {
                        // A disappearing or unreadable controller is not a quit request.
                        released_pads.clear();
                        exit_chord = false;
                    }
                }
                const auto now = Clock::now();
                const bool startup_expired = !saw_active && now >= startup_deadline;
                if (!exit_requested && (window_closed || startup_expired ||
                                        exit_chord)) {
                    if (startup_expired) WriteDiag("PS2: VM startup deadline exceeded; requesting stop");
                    else WriteDiag(window_closed ? "PS2: window closed; requesting stop"
                                                 : "PS2: exit chord; requesting stop");
                    user_exit_requested = exit_chord && !startup_expired && !window_closed;
                    exit_requested = true;
                    shutdown_deadline = now + shutdown_limit;
                    api->request_exit();
                }
                if (exit_requested && now >= shutdown_deadline) {
                    // A pending VM still owns the window. Never return to Eden until the
                    // provider confirms release; the caller ends this host on failure.
                    WriteDiag("PS2: VM shutdown deadline exceeded");
                    break;
                }
                ::Sleep(16);
            }
            if (window_closed) result = 0;
        }
    } catch (...) {
        WriteDiag("PS2: native host exception");
        if (attached) {
            try { api->request_exit(); }
            catch (...) { WriteDiag("PS2: exit request raised an exception"); }
        }
    }
    // Do not start Eden or rebuild its library swapchain while PCSX2 still
    // owns GPU/CPU resources. A failed release terminates this host session.
    bool released = false;
    try { released = release() == 1; }
    catch (...) { WriteDiag("PS2: release raised an exception"); }
    if (!released) {
        WriteDiag("PS2: release failed; refusing another engine in this process");
        return NativePs2ReleaseFailed;
    }
    WriteDiag("PS2: engine released, result " + std::to_string(window_closed ? 0 : result));
    return window_closed ? 0 : result;
}
} // namespace Jadyx
