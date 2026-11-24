#pragma once
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <cmath>

namespace tomato_core
{

inline bool isFinitePose(const geometry_msgs::msg::PoseStamped & p)
{
  const auto & x = p.pose.position.x;
  const auto & y = p.pose.position.y;
  const auto & z = p.pose.position.z;
  return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
}

}  // namespace tomato_core
