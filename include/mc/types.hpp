#pragma once

#include <cstdint>

namespace mc {

// 点到点指令：目标位置(pulse)、最大速度(pulse/s)
struct PtPCommand {
    double target = 0.0;
    double velocity = 0.0;
};

struct Result {
    bool ok = false;
    double reached = 0.0;
};

} // namespace mc
