#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv); // 初始化ROS2客户端库

    // 创建一个名为"publisher_node"的节点
    auto node = std::make_shared<rclcpp::Node>("publisher_node");
    // 创建一个std_msgs::msg::String类型的发布者，发布话题"/topic"，队列长度为10
    auto publisher = node->create_publisher<std_msgs::msg::String>("/topic", 10);

    // 创建一个std_msgs::msg::String类型的消息，并设置其数据字段
    std_msgs::msg::String message;
    message.data = "Hello, ROS2!";

    rclcpp::Rate loop_rate(1); // 1 Hz

    while (rclcpp::ok())
    {
        publisher->publish(message); // 发布消息
        loop_rate.sleep();           // 睡眠以控制发布频率
    }

    rclcpp::shutdown();
    return 0;
}
