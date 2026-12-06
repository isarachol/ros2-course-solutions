#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/float64.hpp"

using namespace std::chrono_literals;

/* This example creates a subclass of Node and uses a fancy C++11 lambda
 * function to shorten the callback syntax, at the expense of making the
 * code somewhat more difficult to understand at first glance. */

class RangeClipper : public rclcpp::Node
{
public:
  RangeClipper()
      : Node("range_clipper")
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float64>("sensors/laser_clipper", 10); // topic name and buffer size

    auto topic_callback =
        [this](std_msgs::msg::Float64::UniquePtr msg) -> void
    {
      RCLCPP_INFO(this->get_logger(), "I heard: '%f' m", msg->data); // rclcpp::Logger, standard params for printf()

      auto output_msg = std_msgs::msg::Float64();            // AAA format (almost always auto)
      output_msg.data = (msg->data > 3.0) ? 3.0 : msg->data; //  true : false
      this->publisher_->publish(output_msg);
    }; // lambda function
    subscription_ = this->create_subscription<std_msgs::msg::Float64>("sensors/laser", 10, topic_callback);
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;
  size_t count_;
};

int main(int argc, char *argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RangeClipper>());
  rclcpp::shutdown();
  return 0;
}