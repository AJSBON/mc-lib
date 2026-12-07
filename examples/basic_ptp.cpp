#include <iostream>
#include <mc/controller.hpp>

int main() {
    mc::MotionController ctrl(std::make_unique<mc::MockDriver>());
    mc::PtPCommand cmd{100.0, 50.0};

    auto result = ctrl.execute(cmd);
    std::cout << "[mock] move to " << cmd.target << " @ " << cmd.velocity
              << " -> " << (result.ok ? "ok" : "fail") << "\n";
    std::cout << "reached = " << result.reached << "\n";
    return result.ok ? 0 : 1;
}
