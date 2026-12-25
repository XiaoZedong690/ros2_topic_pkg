#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

// 声明一个全局的节点指针，以便在回调函数中使用
std::shared_ptr<rclcpp::Node> node;

// 回调函数，当接收到消息时被调用
void Callback(const std_msgs::msg::String::SharedPtr msg)
{
    RCLCPP_INFO(node->get_logger(), "Received: '%s'", msg->data.c_str());
}

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv); // 初始化ROS2客户端库
    // 创建一个名为"subscriber_node"的节点
    node = std::make_shared<rclcpp::Node>("subscriber_node");
    // 创建一个std_msgs::msg::String类型的订阅者，订阅话题"/topic"，队列长度为10，并指定回调函数
    auto subscription = node->create_subscription<std_msgs::msg::String>(
        "/topic",
        10,
        &Callback);
    // 使用rclcpp::spin()函数进入监听循环，等待消息的到来并调用回调函数
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}