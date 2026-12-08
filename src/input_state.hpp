// C++20, tracks the physical left mouse button via WH_MOUSE_LL, ignores injected events
#pragma once
#include <windows.h>
#include <atomic>
#include <thread>

class MouseTracker {
public:
    bool start(HMODULE self);
    void stop();
    bool physical_lmb_down() const { return lmb_down_.load(std::memory_order_relaxed); }

private:
    static LRESULT CALLBACK hook_proc(int code, WPARAM wp, LPARAM lp);
    void run(HMODULE self);

    std::thread thread_;
    std::atomic<DWORD> tid_{0};
    std::atomic<int> state_{0};  // 0 pending, 1 ok, 2 failed
    inline static std::atomic<bool> lmb_down_{false};
};
