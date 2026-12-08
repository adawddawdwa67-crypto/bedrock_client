// C++20, Minecraft Bedrock game process, internal DLL
#include "input_state.hpp"

#include <chrono>

LRESULT CALLBACK MouseTracker::hook_proc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && lp) {
        const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        if (!(ms->flags & LLMHF_INJECTED)) {
            if (wp == WM_LBUTTONDOWN) lmb_down_.store(true);
            else if (wp == WM_LBUTTONUP) lmb_down_.store(false);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

void MouseTracker::run(HMODULE self) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the message queue
    tid_.store(GetCurrentThreadId());

    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, hook_proc, self, 0);
    state_.store(hook ? 1 : 2);
    if (!hook) return;

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnhookWindowsHookEx(hook);
    lmb_down_.store(false);
}

bool MouseTracker::start(HMODULE self) {
    thread_ = std::thread([this, self] { run(self); });
    while (state_.load() == 0) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    if (state_.load() != 1) {
        if (thread_.joinable()) thread_.join();
        return false;
    }
    return true;
}

void MouseTracker::stop() {
    if (!thread_.joinable()) return;
    PostThreadMessageW(tid_.load(), WM_QUIT, 0, 0);
    thread_.join();
}
