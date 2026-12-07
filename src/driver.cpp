#include "mc/driver.hpp"

namespace mc {

bool MockDriver::move_to(double target, double velocity) {
    if (velocity <= 0.0) {
        return false;
    }
    history_.push_back(PtPCommand{target, velocity});
    position_ = target;
    return true;
}

} // namespace mc
