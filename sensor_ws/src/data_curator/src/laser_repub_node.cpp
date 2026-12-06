#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

#include "data_curator/msg/float32_enhanced.hpp"

using namespace std::chrono_literals;

/* This example creates a subclass of Node and uses a fancy C++11 lambda
* function to shorten the callback syntax, at the expense of making the
* code somewhat more difficult to understand at first glance. */

class LaserRepubNode : public rclcpp::Node
{
public:
    LaserRepubNode() : Node("laser_repub_node")
    {
        publisher_ = this->create_publisher<data_curator::msg::Float32Enhanced>("sensors/laser_repub_topic", 10); // topic name and buffer size

        auto topic_callback =
            [this](std_msgs::msg::Float32::UniquePtr msg)  -> void { // passes the pointer to msg to the subscriber, publisher no longer have this memory (I think)
                RCLCPP_INFO(this->get_logger(), "I heard: '%f' m", msg->data); // rclcpp::Logger, standard params for printf()
            
                auto output_msg = data_curator::msg::Float32Enhanced(); // custom message
                
                output_msg.header.frame_id = "laser_frame";
                output_msg.header.stamp = this->get_clock()->now(); // interfaces::msg::Time, this->get_clock() is rclcpp::Clock::SharedPtr
                // So . is for accessing components in obj, and -> is for accessing the component from a pointer ('this' is a pointer)
                output_msg.data = msg->data; // if doesn't work, add static_cast<float>

                this->publisher_->publish(output_msg); //  true : false
        }; // lambda function
        subscription_ = this->create_subscription<std_msgs::msg::Float32>("sensors/laser", 10, topic_callback);
    }

private:
  rclcpp::Publisher<data_curator::msg::Float32Enhanced>::SharedPtr publisher_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LaserRepubNode>()); // what is make_shared?
  rclcpp::shutdown();
  return 0;
}
// pass use_sim_time while running