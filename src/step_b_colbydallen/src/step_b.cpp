// step_b.cpp
// ROS2 Practice Step B: /stepA -> /stepB, x = y + z

#include <chrono>
#include <memory>
#include <string>
#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/vector3.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;

/* 
    NODE CLASS
    Defines a ROS2 node named "step_b" 
*/
class StepB : public rclcpp::Node {
public:
    StepB(): Node("step_b") {
        /* 
            Publishes on /stepB topic (depth 10). 
        */
        publisher = this->create_publisher<geometry_msgs::msg::Vector3>(
            "/stepB", 
            10
        );

        /*         
            Listens on /stepA (depth 10).
            Calls stepA_callback on each message. 
        */
        subscriber = this->create_subscription<geometry_msgs::msg::Vector3>(
            "/stepA", 
            10,
            std::bind(&StepB::stepA_callback, this, _1)
        );

        RCLCPP_INFO(get_logger(), "B: /stepA -> /stepB (x = y + z)");
    }

private:
    /* 
        MEMBER FIELDS 
    */
    rclcpp::Publisher<geometry_msgs::msg::Vector3>::SharedPtr publisher;
    rclcpp::Subscription<geometry_msgs::msg::Vector3>::SharedPtr subscriber;

    /*     
        CALLBACKS
    */
    void stepA_callback(const geometry_msgs::msg::Vector3 & in) {

        geometry_msgs::msg::Vector3 out;

        out.x = in.y + in.z;     // Step B operation
        out.y = in.y;
        out.z = in.z;
        
        publisher->publish(out);

    }
};

int main (int argc, char * argv[])  {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<StepB>());
    rclcpp::shutdown();
    return 0;
}

