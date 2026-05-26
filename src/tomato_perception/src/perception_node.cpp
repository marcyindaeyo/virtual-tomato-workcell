#include <rclcpp/rclcpp.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

class PerceptionNode : public rclcpp::Node
{
public:
  PerceptionNode()
  : Node("perception_node")
  {
    marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("tomato_markers", 10);
    target_pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("tomato_target", 10);

    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(200),
      std::bind(&PerceptionNode::onTimer, this));
  }

private:
  void onTimer()
  {
    // 发布一个“番茄点”（Marker）
    visualization_msgs::msg::Marker m;
    m.header.frame_id = "world";
    m.header.stamp = this->now();
    m.ns = "tomatoes";
    m.id = counter_ % 10;
    m.type = visualization_msgs::msg::Marker::SPHERE;
    m.action = visualization_msgs::msg::Marker::ADD;

    // 随便生成一些点（圆环上）
    double t = 0.3 * counter_;
    m.pose.position.x = 0.5 + 0.2 * std::cos(t);
    m.pose.position.y = 0.0 + 0.2 * std::sin(t);
    m.pose.position.z = 0.4;
    m.pose.orientation.w = 1.0;

    m.scale.x = 0.04;
    m.scale.y = 0.04;
    m.scale.z = 0.04;

    // 颜色：红
    m.color.r = 1.0f;
    m.color.g = 0.1f;
    m.color.b = 0.1f;
    m.color.a = 1.0f;

    marker_pub_->publish(m);

    // 同时发布一个目标点 PoseStamped（给之后 executor 用）
    geometry_msgs::msg::PoseStamped p;
    p.header = m.header;
    p.pose = m.pose;
    target_pub_->publish(p);

    counter_++;
  }

  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;
  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr target_pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  int counter_{0};
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PerceptionNode>());
  rclcpp::shutdown();
  return 0;
}
