#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

#include "data_curator/msg/float32_enhanced.hpp"

using namespace std::chrono_literals;

class LaserSubSyncNode : public rclcpp::Node
{
public:
    LaserSubSyncNode() : Node("laser_sub_sync_node")
    {
        auto topic_callback =
            [this](data_curator::msg::Float32Enhanced::UniquePtr msg)  -> void { // passes the pointer to msg to the subscriber, publisher no longer have this memory (I think)
                rclcpp::Time time = msg->header.stamp;
                RCLCPP_INFO(this->get_logger(), "I heard: '%f' s, %.9ld ns", 
                    time.seconds(), time.nanoseconds() % 1000000000); 
        };
        subscription_ = this->create_subscription<data_curator::msg::Float32Enhanced>("sensors/laser_repub_topic", 10, topic_callback);
    }

private:
  rclcpp::Subscription<data_curator::msg::Float32Enhanced>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LaserSubSyncNode>()); // what is make_shared?
  rclcpp::shutdown();
  return 0;
}
// pass use_sim_time while running