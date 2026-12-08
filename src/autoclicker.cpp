// C++20, Minecraft Bedrock game process, internal DLL
#include "autoclicker.hpp"

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <thread>

namespace {
void send_mouse(DWORD flag) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = flag;
    SendInput(1, &in, sizeof(INPUT));
}
}  // namespace

// Heuristic: foreground window belongs to this process and the cursor is hidden (mouse captured by the game).
// Menus, inventory and chat show the cursor, so no clicks are sent there.
bool AutoClicker::game_focused_and_in_world() const {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid != GetCurrentProcessId()) return false;

    CURSORINFO ci{sizeof(CURSORINFO)};
    if (!GetCursorInfo(&ci)) return false;
    return (ci.flags & CURSOR_SHOWING) == 0;
}

void AutoClicker::click_once() {
    // Physical button is already down: send up, wait, send down again only if it is still physically held.
    send_mouse(MOUSEEVENTF_LEFTUP);
    std::uniform_int_distribution<int> gap(config.release_gap_min_ms, config.release_gap_max_ms);
    std::this_thread::sleep_for(std::chrono::milliseconds(gap(rng_)));
    if (tracker_.physical_lmb_down()) send_mouse(MOUSEEVENTF_LEFTDOWN);
}

void AutoClicker::tick() {
    using clock = std::chrono::steady_clock;
    if (!enabled_.load() || !tracker_.physical_lmb_down() || !game_focused_and_in_world()) {
        next_click_ = clock::now();
        return;
    }
    const auto start = clock::now();
    if (start < next_click_) return;

    click_once();

    const double lo = std::max(1.0, std::min(config.min_cps, config.max_cps));
    const double hi = std::max(lo, config.max_cps);
    std::uniform_real_distribution<double> cps_d(lo, hi);
    std::uniform_real_distribution<double> jit_d(-config.jitter, config.jitter);
    const double interval_ms = (1000.0 / cps_d(rng_)) * (1.0 + jit_d(rng_));
    // schedule from the start of this click, so the release gap does not lower the real CPS
    next_click_ = start + std::chrono::microseconds(static_cast<long long>(interval_ms * 1000.0));
}
