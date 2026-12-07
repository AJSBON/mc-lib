#pragma once

#include <string>
#include <vector>
#include "mc/types.hpp"

namespace mc {

// 驱动抽象：真实 EtherCAT 驱动与测试桩都实现此接口
class IDriver {
public:
    virtual ~IDriver() = default;
    virtual bool move_to(double target, double velocity) = 0;
    virtual double position() const = 0;
    virtual std::string name() const = 0;
};

// 测试/架构验证用桩：记录每次指令，不做真实运动
class MockDriver final : public IDriver {
public:
    bool move_to(double target, double velocity) override;
    double position() const override { return position_; }
    std::string name() const override { return "mock"; }

    const std::vector<PtPCommand>& commands() const { return history_; }
    int call_count() const { return static_cast<int>(history_.size()); }

private:
    double position_ = 0.0;
    std::vector<PtPCommand> history_;
};

} // namespace mc
