#include <gtest/gtest.h>
#include <mc/controller.hpp>

TEST(ControllerTest, ExecutesPtPCommand) {
    mc::MotionController ctrl(std::make_unique<mc::MockDriver>());
    auto r = ctrl.execute(mc::PtPCommand{100.0, 50.0});
    EXPECT_TRUE(r.ok);
    EXPECT_DOUBLE_EQ(r.reached, 100.0);
}

TEST(ControllerTest, RecordsCommandInMock) {
    auto driver = std::make_unique<mc::MockDriver>();
    auto* raw = driver.get();
    mc::MotionController ctrl(std::move(driver));

    ctrl.execute(mc::PtPCommand{10.0, 20.0});
    ctrl.execute(mc::PtPCommand{30.0, 40.0});

    EXPECT_EQ(raw->call_count(), 2);
    EXPECT_DOUBLE_EQ(raw->commands()[0].target, 10.0);
    EXPECT_DOUBLE_EQ(raw->commands()[1].velocity, 40.0);
}

TEST(ControllerTest, RejectsNonPositiveVelocity) {
    mc::MotionController ctrl(std::make_unique<mc::MockDriver>());
    auto r = ctrl.execute(mc::PtPCommand{100.0, 0.0});
    EXPECT_FALSE(r.ok);
}
