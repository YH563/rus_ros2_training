#include <chrono>
#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

using namespace std::chrono_literals;

class TemperaturePublisher : public rclcpp::Node {
public:
    TemperaturePublisher() : Node("temperature_publisher") {
        // TODO(task-01): 创建 publisher：话题 /temperature，类型 std_msgs::msg::Float64。
        // 提示：成员变量要保存下来，否则构造结束后就被销毁。
        publisher_ =this->create_publisher<std_msgs::msg::Float64>("/temperature",10);

        // TODO(task-01): 创建 1 Hz 定时器，回调绑定到 on_timer。
        timer_ =this->create_wall_timer(
        1s,
        [this](){this->on_timer();});
    }

private:
    void on_timer() {
        // TODO(task-01): 计算 value = 20.0 + 10.0 * sin(运行秒数)。
        // 提示：用 rclcpp::Clock 或 std::chrono::steady_clock 记录起点。
        static const auto start_time = std::chrono::steady_clock::now();
        const auto now = std::chrono::steady_clock::now();
        const std::chrono::duration<double> elapsed = now-start_time;
        const double value = 20.0+15.0*std::sin(elapsed.count());
        // TODO(task-01): 填入 Float64 消息并发布，再用 RCLCPP_INFO 打印本次的值。
        std_msgs::msg::Float64 msg;
        msg.data = value;
        publisher_ ->publish(msg);
        
        RCLCPP_INFO(this->get_logger(), "Published temperature: %.2f", msg.data);
    }

    // TODO(task-01): 声明 publisher_（std_msgs::msg::Float64 的 publisher）。
    std::chrono::steady_clock::time_point start_time_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
    // TODO(task-01): 声明 timer_（rclcpp::TimerBase::SharedPtr）。
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TemperaturePublisher>());
    rclcpp::shutdown();
    return 0;
}
