#include "mc/controller.hpp"

namespace mc {

MotionController::MotionController(std::unique_ptr<IDriver> driver)
    : driver_(std::move(driver)) {}

Result MotionController::execute(const PtPCommand& cmd) {
    Result r;
    r.ok = driver_ && driver_->move_to(cmd.target, cmd.velocity);
    if (r.ok) {
        r.reached = driver_->position();
    }
    return r;
}

} // namespace mc
