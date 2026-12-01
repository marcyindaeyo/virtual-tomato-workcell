#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <queue>
#include <functional>
#include <chrono>
#include <optional>
#include <tomato_core/target_utils.hpp>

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
  // onTarget(), msg event callback
  // once receive msg, onTarget(), operation: target_queue_.push(*msg)
  void onTarget(
    const geometry_msgs::msg::PoseStamped::SharedPtr msg)
  {
    if (!tomato_core::isFinitePose(*msg)) {
      RCLCPP_WARN(
        this->get_logger(),
        "Rejected invalid tomato target");
      return;
    }
    target_queue_.push(*msg); //dereference

    RCLCPP_INFO(
      this->get_logger(),
      "Queued tomato: x=%.3f y=%.3f z=%.3f | queue size=%zu",
      msg->pose.position.x,
      msg->pose.position.y,
      msg->pose.position.z,
      target_queue_.size()
    );
    processQueue();
  }

  void processQueue()
  {
    if (target_queue_.empty() || is_executing_) {
      return;
    }

    current_target_ = target_queue_.front();
    target_queue_.pop();
    is_executing_ = true;

    RCLCPP_INFO(
      this->get_logger(),
      "Executing tomato: x=%.3f y=%.3f z=%.3f | remaining=%zu",
      current_target_->pose.position.x,
      current_target_->pose.position.y,
      current_target_->pose.position.z,
      target_queue_.size()
    );
    execution_timer_ = this->create_wall_timer(
      std::chrono::milliseconds(2000),
      std::bind(&ExecutorNode::finishExecution, this));

  }
  void finishExecution()
  {
    RCLCPP_INFO(
      this->get_logger(),
      "Executed tomato: x=%.3f y=%.3f z=%.3f",
      current_target_->pose.position.x,
      current_target_->pose.position.y,
      current_target_->pose.position.z// msg, ->pose.position.z
    );
    is_executing_ = false;
    current_target_.reset(); // Optional, .reset()

    execution_timer_->cancel(); // Timer, ->cancel()
    execution_timer_.reset(); // SharedPtr, .reset()
    processQueue();
  }


  // member variables
  // runtime state
  rclcpp::Subscription<
    geometry_msgs::msg::PoseStamped
  >::SharedPtr subscription_;
  std::queue<geometry_msgs::msg::PoseStamped> target_queue_;
  rclcpp::TimerBase::SharedPtr execution_timer_;
  bool is_executing_{false};
  std::optional<geometry_msgs::msg::PoseStamped> current_target_;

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
