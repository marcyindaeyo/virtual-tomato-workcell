#include <gtest/gtest.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include "tomato_core/target_utils.hpp"
#include <limits>

TEST(TargetUtils, FinitePoseTrue) {
  geometry_msgs::msg::PoseStamped p;
  p.pose.position.x = 1.0;
  p.pose.position.y = 2.0;
  p.pose.position.z = 3.0;
  EXPECT_TRUE(tomato_core::isFinitePose(p));
}

TEST(TargetUtils, FinitePoseFalse) {
  geometry_msgs::msg::PoseStamped p;
  p.pose.position.x = std::numeric_limits<double>::infinity();
  p.pose.position.y = 0.0;
  p.pose.position.z = 0.0;
  EXPECT_FALSE(tomato_core::isFinitePose(p));
}
