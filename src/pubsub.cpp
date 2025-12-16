#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/component_manager.hpp"
#include "std_msgs/msg/string.hpp"
#include "rclcpp/qos.hpp"

using namespace std::chrono_literals;

namespace pubsub {

class TalkListenComponent : public rclcpp::Node {
public:
    explicit TalkListenComponent(const rclcpp::NodeOptions &options) 
        : Node("both", options), count_(0) {
        
        auto qos_profile = rclcpp::QoS(rclcpp::KeepLast(10)).reliability(RMW_QOS_POLICY_RELIABILITY_RELIABLE);

        publisher_ = this->create_publisher<std_msgs::msg::String>("no_topic", qos_profile);
        
        subscription_ = create_subscription<std_msgs::msg::String>(
            "no_topic", 
            qos_profile, 
            std::bind(&TalkListenComponent::topic_callback, this, std::placeholders::_1));
        
        timer_ = create_wall_timer(
            std::chrono::milliseconds(10), 
            std::bind(&TalkListenComponent::timer_callback, this));
        
        RCLCPP_INFO(get_logger(), "TalkListenComponent initialized");
    }

private:
    void timer_callback() {
        auto message = std_msgs::msg::String();
        message.data = "Hello World " + std::to_string(count_++);
        RCLCPP_INFO(get_logger(), "Publishing: %s", message.data.c_str());
        publisher_->publish(message);
    }
    
    void topic_callback(const std_msgs::msg::String::SharedPtr msg) const {
        RCLCPP_INFO(get_logger(), "Received: '%s'", msg->data.c_str());
    }
    
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    rclcpp::TimerBase::SharedPtr timer_;
    uint16_t count_;
};

} // namespace pubsub

#include <rclcpp_components/register_node_macro.hpp>
RCLCPP_COMPONENTS_REGISTER_NODE(pubsub::TalkListenComponent)