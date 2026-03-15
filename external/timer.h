/*
 * Licensed under MIT License.
 * Author: Patrick Steil
 */

#pragma once

#include <chrono>

class Timer {
public:
  Timer() : running(false) {}

  inline void start() noexcept {
    startTime = std::chrono::high_resolution_clock::now();
    running = true;
  }

  inline void restart() noexcept {
    startTime = std::chrono::high_resolution_clock::now();
    running = true;
  }

  inline void stop() noexcept {
    endTime = std::chrono::high_resolution_clock::now();
    running = false;
  }

  inline void reset() noexcept { running = false; }

  inline double elapsedMicroseconds() const noexcept {
    auto diff = running ? std::chrono::high_resolution_clock::now() - startTime
                        : endTime - startTime;
    return std::chrono::duration<double, std::micro>(diff).count();
  }

  inline double elapsedMilliseconds() const noexcept {
    auto diff = running ? std::chrono::high_resolution_clock::now() - startTime
                        : endTime - startTime;
    return std::chrono::duration<double, std::milli>(diff).count();
  }

private:
  std::chrono::high_resolution_clock::time_point startTime;
  std::chrono::high_resolution_clock::time_point endTime;
  bool running;
};
