#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

class TemperatureSubscriber : public rclcpp::Node {
public:
    TemperatureSubscriber() : Node("temperature_subscriber") {
        // TODO(task-01): 创建 subscription，订阅 /temperature。
        // 提示：回调参数用 const std_msgs::msg::Float64&。
        subscription_ = this->create_subscription<std_msgs::msg::Float64>(
        "/temperature",
        10,
        [this](const std_msgs::msg::Float64& msg){
        	this->on_temperature(msg);
        });
    }

private:
    void on_temperature(const std_msgs::msg::Float64& msg) {
        // TODO(task-01): 打印收到的数值；大于 30.0 时用 RCLCPP_WARN 告警。
        RCLCPP_INFO(this->get_logger(), "Received temperature: %.2f", msg.data);
        if(msg.data>30.0){
        	RCLCPP_WARN(this->get_logger(), "Temperature too high: %.2f (> 30.0)", msg.data);
        }
    }

    // TODO(task-01): 声明 subscription_ 成员。
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TemperatureSubscriber>());
    rclcpp::shutdown();
    return 0;
}
