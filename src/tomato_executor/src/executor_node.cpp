#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

class ExecutorNode : public rclcpp::Node
{
public:
  ExecutorNode()
  : Node("executor_node")
  {
    subscription_ =
      this->create_subscription<geometry_msgs::msg::PoseStamped>(
        "tomato_target",
        10,
        std::bind(
          &ExecutorNode::onTarget,
          this,
          std::placeholders::_1
        )
      );
  }

private:
  void onTarget(
    const geometry_msgs::msg::PoseStamped::SharedPtr msg)
  {
    RCLCPP_INFO(
      this->get_logger(),
      "Received tomato: x=%.3f y=%.3f z=%.3f",
      msg->pose.position.x,
      msg->pose.position.y,
      msg->pose.position.z
    );
  }

  rclcpp::Subscription<
    geometry_msgs::msg::PoseStamped
  >::SharedPtr subscription_;
};
int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  rclcpp::spin(
    std::make_shared<ExecutorNode>()
  );

  rclcpp::shutdown();
  return 0;
}
