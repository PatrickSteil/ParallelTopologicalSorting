// Taken from Ben Strasser

#pragma once

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

template <typename Duration = std::chrono::milliseconds> class StatusLog {
  static_assert(
      std::is_base_of<std::chrono::duration<typename Duration::rep,
                                            typename Duration::period>,
                      Duration>::value,
      "Duration must be a std::chrono::duration type");

  StatusLog() = delete;
  StatusLog(const StatusLog &) = delete;
  StatusLog &operator=(const StatusLog &) = delete;

  std::chrono::high_resolution_clock::time_point startTime;

public:
  explicit StatusLog(const std::string &msg) {
    std::cout << msg << " ... " << std::flush;
    startTime = std::chrono::high_resolution_clock::now();
  }

  explicit StatusLog(const char *msg) {
    std::cout << msg << " ... " << std::flush;
    startTime = std::chrono::high_resolution_clock::now();
  }

  ~StatusLog() {
    auto endTime = std::chrono::high_resolution_clock::now();
    auto elapsed =
        std::chrono::duration_cast<Duration>(endTime - startTime).count();

    if constexpr (std::is_same_v<Duration, std::chrono::microseconds>)
      std::cout << "done [" << elapsed << "µs]" << std::endl;
    else if constexpr (std::is_same_v<Duration, std::chrono::milliseconds>)
      std::cout << "done [" << elapsed << "ms]" << std::endl;
    else if constexpr (std::is_same_v<Duration, std::chrono::seconds>)
      std::cout << "done [" << elapsed << "s]" << std::endl;
    else
      std::cout << "done [" << elapsed << " ticks]" << std::endl;
  }
};

using StatusLogMicro = StatusLog<std::chrono::microseconds>;
using StatusLogMilli = StatusLog<std::chrono::milliseconds>;
using StatusLogSecond = StatusLog<std::chrono::seconds>;
