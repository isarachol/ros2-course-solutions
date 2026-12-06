#include <chrono> // ??
#include <memory>
#include <string>
#include <functional>
#include <sstream>

#include "rclcpp/rclcpp.hpp"

#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include "tf2_ros/transform_broadcaster.hpp"
#include "tf2_ros/transform_listener.hpp"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "nav_msgs/msg/odometry.hpp"

#include "tf2/exceptions.hpp"
#include "tf2_ros/buffer.hpp"

using namespace std::chrono_literals; // ??

class SmbTfPublisher : public rclcpp::Node
{
public:
    SmbTfPublisher() : Node("smb_tf_publisher")
    {
        tf_buffer_ =
            std::make_unique<tf2_ros::Buffer>(this->get_clock());

        tf_listener_ =
            std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        tf_broadcaster_ =
            std::make_unique<tf2_ros::TransformBroadcaster>(*this);

        auto topic_callback =
            [this](const nav_msgs::msg::Odometry::ConstSharedPtr msg) -> void { // read-only msg, and read-only ptr (can't move the ptr --> good practice)
            std::string targetFrame = "BASE";
            std::string sourceFrame = "gps_link";

            try
            {
                geometry_msgs::msg::TransformStamped gps_to_base_msg;

                // Look up
                gps_to_base_msg = tf_buffer_->lookupTransform(
                    sourceFrame, targetFrame,
                    tf2::TimePointZero);

                // Extract from /pose_gt
                tf2::Transform map_to_gps_tf;
                map_to_gps_tf.setOrigin(tf2::Vector3(
                    msg->pose.pose.position.x,
                    msg->pose.pose.position.y,
                    msg->pose.pose.position.z));

                map_to_gps_tf.setRotation(tf2::Quaternion(
                    msg->pose.pose.orientation.x,
                    msg->pose.pose.orientation.y,
                    msg->pose.pose.orientation.z,
                    msg->pose.pose.orientation.w));

                // convert msg to transform for math
                tf2::Transform gps_to_base_tf;
                tf2::fromMsg(gps_to_base_msg.transform, gps_to_base_tf);

                // Math
                tf2::Transform map_to_base_tf = map_to_gps_tf * gps_to_base_tf;

                // Output tf2
                geometry_msgs::msg::TransformStamped map_to_base_out; // output msg

                map_to_base_out.header.stamp = msg->header.stamp;
                map_to_base_out.header.frame_id = "map";      // global origin;
                map_to_base_out.child_frame_id = targetFrame; // BASE of robot (defined in gps);

                map_to_base_out.transform.translation.x = map_to_base_tf.getOrigin().x();
                map_to_base_out.transform.translation.y = map_to_base_tf.getOrigin().y();
                map_to_base_out.transform.translation.z = map_to_base_tf.getOrigin().z();

                // For debugging
                // RCLCPP_WARN(
                //     this->get_logger(), "pose_gt z is %f\ngps_to_base z is %f\noutput z is %f\n",
                //     msg->pose.pose.position.z, gps_to_base_tf.getOrigin().z(), map_to_base_out.transform.translation.z);

                map_to_base_out.transform.rotation.x = map_to_base_tf.getRotation().x();
                map_to_base_out.transform.rotation.y = map_to_base_tf.getRotation().y();
                map_to_base_out.transform.rotation.z = map_to_base_tf.getRotation().z();
                map_to_base_out.transform.rotation.w = map_to_base_tf.getRotation().w();

                tf_broadcaster_->sendTransform(map_to_base_out);
            }
            catch (const tf2::TransformException &ex)
            {
                RCLCPP_WARN(
                    this->get_logger(), "Could not transform %s to %s: %s",
                    sourceFrame.c_str(), targetFrame.c_str(), ex.what());
                return;
            }
        };

        subscription_ = this->create_subscription<nav_msgs::msg::Odometry>("/pose_gt", 10, topic_callback);
    }

private:
    // class-member variable have '_' at the end
    std::unique_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_{nullptr}; // same as = nullptr but prevents type narrowing conversion
    std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr subscription_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SmbTfPublisher>()); // instantiate a node
    rclcpp::shutdown();
    return 0;
}
// pass use_sim_time while running