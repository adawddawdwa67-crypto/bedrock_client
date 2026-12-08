// C++20, autoclicker module, uses MouseTracker for physical LMB state
#pragma once
#include <atomic>
#include <chrono>
#include <random>

#include "input_state.hpp"

struct AutoClickerConfig {
    double min_cps = 8.0;       // uncalibrated, tune by feel
    double max_cps = 12.0;      // uncalibrated
    double jitter = 0.15;       // +-fraction applied to each interval
    int release_gap_min_ms = 8;
    int release_gap_max_ms = 18;
};

class AutoClicker {
public:
    explicit AutoClicker(const MouseTracker& tracker) : tracker_(tracker), rng_(std::random_device{}()) {}

    void toggle() { enabled_.store(!enabled_.load()); }
    bool enabled() const { return enabled_.load(); }
    void tick();  // call in a ~1ms loop

    AutoClickerConfig config;

private:
    bool game_focused_and_in_world() const;
    void click_once();

    const MouseTracker& tracker_;
    std::atomic<bool> enabled_{false};
    std::mt19937 rng_;
    std::chrono::steady_clock::time_point next_click_{};
};
