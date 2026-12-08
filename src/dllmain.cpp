// C++20, Minecraft Bedrock game process, internal DLL, hotkeys only: F6 autoclicker, END unload
#include <windows.h>

#include <chrono>
#include <cwchar>
#include <iterator>
#include <thread>

#include "autoclicker.hpp"
#include "game_config.hpp"
#include "input_state.hpp"

namespace {

constexpr int key_toggle_autoclicker = VK_F6;
constexpr int key_unload = VK_END;

bool is_expected_process() {
    wchar_t path[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;

    wchar_t msg[MAX_PATH + 64]{};
    swprintf(msg, std::size(msg), L"[bedrock_client] host process: %ls\n", name);
    OutputDebugStringW(msg);

    if (!cfg::process_check_enabled) return true;
    for (const wchar_t* allowed : cfg::allowed_exes) {
        if (_wcsicmp(name, allowed) == 0) return true;
    }
    return false;
}

bool edge(int vk, bool& prev) {
    const bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    const bool pressed = down && !prev;
    prev = down;
    return pressed;
}

DWORD WINAPI worker(LPVOID param) {
    HMODULE self = static_cast<HMODULE>(param);

    // single cleanup path for failed init and normal unload
    MouseTracker tracker;
    if (is_expected_process() && tracker.start(self)) {
        AutoClicker clicker(tracker);
        bool prev_toggle = false, prev_unload = false;
        OutputDebugStringW(L"[bedrock_client] loaded: F6 autoclicker, END unload\n");

        while (true) {
            if (edge(key_unload, prev_unload)) break;
            if (edge(key_toggle_autoclicker, prev_toggle)) clicker.toggle();
            clicker.tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    } else {
        OutputDebugStringW(L"[bedrock_client] init failed: wrong process or mouse hook failed\n");
    }

    tracker.stop();  // hook removed and thread joined before the module goes away
    FreeLibraryAndExitThread(self, 0);
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        HANDLE h = CreateThread(nullptr, 0, worker, module, 0, nullptr);
        if (h) CloseHandle(h);
    }
    return TRUE;
}
