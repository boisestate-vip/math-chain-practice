

#include <chrono>
#include <memory>
#include <string>
#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/vector3.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;

class StepA : public rclcpp::Node {
public:
   StepA(): Node("step_a") {

    publisher = this->create_publisher<geometry_msgs::msg::Vector3>("/stepA", 10);

    timer = this->create_wall_timer(
          500ms, std::bind(&StepA::timer_callback, this));
  }

private:
  rclcpp::Publisher<geometry_msgs::msg::Vector3>::SharedPtr publisher;
  rclcpp::TimerBase::SharedPtr timer;

  void timer_callback() {

     geometry_msgs::msg::Vector3 msg;

     msg.x = 1.0;
     msg.y = 2.0;
     msg.z = 3.0;

     publisher->publish(msg);
  }

};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StepA>());
  rclcpp::shutdown();
  return 0;
}
