#include <chrono>
#include <cmath>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

using namespace std::chrono_literals;

class SensorNode : public rclcpp::Node {
public:
    SensorNode() : Node("sensor") {
        // TODO(task-02): 声明并读取参数 sensor_id / publish_rate_hz / alarm_threshold。
        // 提示：declare_parameter<T>("名字", 默认值)。
        sensor_id_ = this->declare_parameter<std::string>("sensor_id", "sensor_0");
        publish_rate_hz_ = this->declare_parameter<double>("publish_rate_hz", 2.0);
        alarm_threshold_ = this->declare_parameter<double>("alarm_threshold", 30.0);
        // TODO(task-02): 校验 publish_rate_hz（> 0 且 <= 100）和 alarm_threshold。
        // 非法值要记录日志并回退到安全默认值，不能让节点崩溃。
        if (!std::isfinite(publish_rate_hz_) || publish_rate_hz_ <= 0.0 ||
            publish_rate_hz_ > 100.0) {
            RCLCPP_WARN(this->get_logger(), "非法 频率, 回退到2.0"); // AI补充的
            publish_rate_hz_ = 2.0;
            set_parameter(rclcpp::Parameter("publish_rate_hz", 2.0));
        }

        // TODO(task-02): 创建 publisher（/temperature，std_msgs::msg::Float64）和定时器。
        pub_ = this->create_publisher<std_msgs::msg::Float64>("temperature", 10);
        reset_timer();
        // TODO(task-02): 注册参数回调（add_on_set_parameters_callback）
        // 频率变化时先 cancel 旧定时器，再按新周期创建。
        cb_handle_ = this->add_on_set_parameters_callback(
            [this](const std::vector<rclcpp::Parameter>& params) {
                rcl_interfaces::msg::SetParametersResult result;
                result.successful = true;

                for (const auto& p : params) {
                    if (p.get_name() == "publish_rate_hz" &&
                        (!std::isfinite(p.as_double()) || p.as_double() <= 0.0 ||
                         p.as_double() > 100.0)) {
                        result.successful = false;
                        result.reason = "非法频率";
                    }
                    if (p.get_name() == "alarm_threshold" && !std::isfinite(p.as_double())) {
                        result.successful = false;
                        result.reason = "非法阈值";
                    }
                }
                if (!result.successful) {
                    RCLCPP_WARN(this->get_logger(), "%s", result.reason.c_str());
                    return result;
                }
                for (const auto& p : params) {
                    if (p.get_name() == "sensor_id")
                        sensor_id_ = p.as_string();
                    else if (p.get_name() == "alarm_threshold")
                        alarm_threshold_ = p.as_double();
                    else if (p.get_name() == "publish_rate_hz") {
                        publish_rate_hz_ = p.as_double();
                        reset_timer();
                    }
                }
                return result;
            });
    }

private:
    // TODO(task-02): 成员：publisher_、timer_、sensor_id_、alarm_threshold_、publish_rate_hz_，
    // 以及参数回调句柄。
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr cb_handle_;

    std::string sensor_id_;
    double publish_rate_hz_;
    double alarm_threshold_;
    double step_ = 0.0;

    void reset_timer() {
        if (timer_)
            timer_->cancel();
        timer_ = create_wall_timer(std::chrono::duration<double>(1.0 / publish_rate_hz_),
                                   [this]() { on_timer(); });
    }
    void on_timer() {
        // TODO(task-02): 发布数值；超过 alarm_threshold_ 时用 RCLCPP_WARN，并带上 sensor_id_。
        std_msgs::msg::Float64 msg;
        msg.data = 25.0 + 10.0 * std::sin(step_++ * 2.0);
        pub_->publish(msg);
        if (msg.data > alarm_threshold_)
            RCLCPP_WARN(get_logger(), "[%s] 温度  %.2f 超过阈值", sensor_id_.c_str(), msg.data);
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SensorNode>());
    rclcpp::shutdown();
    return 0;
}
