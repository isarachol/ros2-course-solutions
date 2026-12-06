#include <chrono>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"

#include "message_filters/subscriber.h"
#include "message_filters/synchronizer.h"
#include "message_filters/sync_policies/approximate_time.h"

#include <sensor_msgs/msg/fluid_pressure.hpp>
#include "data_curator/msg/float32_enhanced.hpp"

using namespace std::chrono_literals;

using std::placeholders::_1;
using std::placeholders::_2;

class SensorSyncNode : public rclcpp::Node
{
public:
  SensorSyncNode() : Node("sensor_sync_node")
  {
    rclcpp::QoS qos = rclcpp::QoS(10); // qos history depth 10
    prod_pub = this->create_publisher<data_curator::msg::Float32Enhanced>("/product", qos);

    laser_sub.subscribe(this, "/sensors/laser_repub_topic", qos.get_rmw_qos_profile());
    tank_sub.subscribe(this, "/sensors/tank_pressure", qos.get_rmw_qos_profile());

    uint32_t queue_size = 50;
    sync = std::make_shared<message_filters::Synchronizer<message_filters::sync_policies::
                                                              ApproximateTime<data_curator::msg::Float32Enhanced, sensor_msgs::msg::FluidPressure>>>(
        message_filters::sync_policies::ApproximateTime<data_curator::msg::Float32Enhanced,
                                                        sensor_msgs::msg::FluidPressure>(queue_size),
        laser_sub, tank_sub);

    sync->setAgePenalty(0.50);
    sync->registerCallback(std::bind(&SensorSyncNode::SyncCallback, this, _1, _2));
  }

private:
  rclcpp::Publisher<data_curator::msg::Float32Enhanced>::SharedPtr prod_pub;
  message_filters::Subscriber<data_curator::msg::Float32Enhanced> laser_sub;
  message_filters::Subscriber<sensor_msgs::msg::FluidPressure> tank_sub;
  std::shared_ptr<message_filters::Synchronizer<message_filters::sync_policies::ApproximateTime<
      data_curator::msg::Float32Enhanced, sensor_msgs::msg::FluidPressure>>>
      sync;

  void SyncCallback(const data_curator::msg::Float32Enhanced::ConstSharedPtr &laser,
                    const sensor_msgs::msg::FluidPressure::ConstSharedPtr &tank)
  {
    RCLCPP_INFO(this->get_logger(), "Sync callback with laser: %u and tank: %u as times",
                laser->header.stamp.sec, tank->header.stamp.sec);

    data_curator::msg::Float32Enhanced prod;
    prod.header.stamp = laser->header.stamp;
    prod.header.frame_id = "product_frame";
    prod.data = laser->data * tank->fluid_pressure;

    prod_pub->publish(prod);
  }
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<SensorSyncNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();

  return 0;
}