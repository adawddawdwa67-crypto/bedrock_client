// C++20, autoclicker module, uses MouseTracker for physical LMB state
#pragma once
#include <atomic>
#include <chrono>
#include <random>

#include "input_state.hpp"

struct AutoClickerConfig {
double min_cps = 19.0;      // uncalibrated, target ~20 CPS
double max_cps = 21.0;      // uncalibrated
double jitter = 0.10;       // +-fraction applied to each interval
int release_gap_min_ms = 6;
int release_gap_max_ms = 12;
};

class AutoClicker {
public:
    explicit AutoClicker(const MouseTracker& tracker) : tracker_(tracker), rng_(std::random_device{}()) {}

class AutoClicker {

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
