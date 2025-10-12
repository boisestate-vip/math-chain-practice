#include <chrono>
#include <memory>
#include <string>
#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/vector3.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;

class StepC : public rclcpp::Node {
public:
    StepC(): Node("step_c") {
        subscriber = this->create_subscription<geometry_msgs::msg::Vector3>("/stepA", 10, std::bind(&StepC::subscriber_callback, this, _1));
        publisher = this->create_publisher<geometry_msgs::msg::Vector3>("/stepC", 10);

        //timer = this->create_wall_timer(500ms, std::bind(&StepC::timer_callback, this));
  }
    

private:
  rclcpp::Publisher<geometry_msgs::msg::Vector3>::SharedPtr publisher;
  rclcpp::Subscription<geometry_msgs::msg::Vector3>::SharedPtr subscriber;
  //rclcpp::TimerBase::SharedPtr timer;

    void subscriber_callback(const geometry_msgs::msg::Vector3::SharedPtr msg) {
        geometry_msgs::msg::Vector3 message;
        message.x = msg->x;
        message.y = msg->x * msg->z;
        message.z = msg->z;
        publisher->publish(message);
    }
/*
      void timer_callback()
      {
        //auto message = std_msgs::msg::String();
        //message.data = "Hello, world! " + std::to_string(count_++);
        //RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
        geometry_msgs::msg::Vector3 message;
        message.x = 999.0;
        publisher->publish(message);
      }
    
        //void subscriber_callback(geometry_msgs::msg::Vector3 message) {
          //geometry_msgs::msg::Vector3 msg;
          //publisher->publish(message);
        //}
*/
};


int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StepC>());
  rclcpp::shutdown();
  return 0;
}
