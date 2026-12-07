#pragma once

#include <memory>
#include "mc/driver.hpp"
#include "mc/types.hpp"

namespace mc {

// 调度层：接收指令并下发给驱动，是架构中的中间层
class MotionController {
public:
    explicit MotionController(std::unique_ptr<IDriver> driver);

    Result execute(const PtPCommand& cmd);
    IDriver* driver() const { return driver_.get(); }

private:
    std::unique_ptr<IDriver> driver_;
};

} // namespace mc
