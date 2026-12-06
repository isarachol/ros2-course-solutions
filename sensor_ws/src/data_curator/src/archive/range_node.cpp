#include <chrono>
#include <memory>
#include <string>
#include <cstdlib>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/float64.hpp"

using namespace std::chrono_literals;

/* This example creates a subclass of Node and uses a fancy C++11 lambda
* function to shorten the callback syntax, at the expense of making the
* code somewhat more difficult to understand at first glance. */

class RangePublisher : public rclcpp::Node
{
public:
  RangePublisher()
  : Node("range_publisher"), count_(0) // private variables / objects
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float64>("sensors/laser", 10); // topic name and buffer size (QoS history depth)
    auto timer_callback =
      [this]() -> void { // this is a pointer to the current obj allowing this lambda func to access private vars
        auto message = std_msgs::msg::Float64(); // float 64 is actually double
        std::srand(this->count_++); // set random seed
        message.data = static_cast<double>(std::rand() % 10) * 0.628;
        RCLCPP_INFO(this->get_logger(), "Range: '%f' m", message.data); // rclcpp::Logger, standard params for printf()
        this->publisher_->publish(message);
      }; // lambda function
    timer_ = this->create_wall_timer(500ms, timer_callback); // timer_callback executed every 0.5 s
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RangePublisher>());
  rclcpp::shutdown();
  return 0;
}