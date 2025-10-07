// vector_viz.cpp
// Visualizes /stepA and /stepB as arrows + labels from the origin in RViz.

#include <chrono>
#include <memory>
#include <functional>
#include <optional>
#include <sstream>   // for formatting numbers

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/vector3.hpp"
#include "visualization_msgs/msg/marker_array.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include <optional> 
#include <sstream> 

using namespace std::chrono_literals;
using std::placeholders::_1;

class VectorViz : public rclcpp::Node {
public:
  VectorViz() : rclcpp::Node("vector_viz")
  {
    auto qos = rclcpp::QoS(10);

    sub_a_ = create_subscription<geometry_msgs::msg::Vector3>(
      "/stepA", qos, std::bind(&VectorViz::on_a, this, _1));
      
    sub_b_ = create_subscription<geometry_msgs::msg::Vector3>(
      "/stepB", qos, std::bind(&VectorViz::on_b, this, _1));

    pub_ = create_publisher<visualization_msgs::msg::MarkerArray>("/vector_markers", 10);

    timer_ = create_wall_timer(100ms, std::bind(&VectorViz::tick, this));

    RCLCPP_INFO(get_logger(), "VectorViz: listening to /stepA and /stepB, publishing /vector_markers");
  }

private:
  rclcpp::Subscription<geometry_msgs::msg::Vector3>::SharedPtr sub_a_;
  rclcpp::Subscription<geometry_msgs::msg::Vector3>::SharedPtr sub_b_;
  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;

  std::optional<geometry_msgs::msg::Vector3> a_;
  std::optional<geometry_msgs::msg::Vector3> b_;

  void on_a(const geometry_msgs::msg::Vector3 & msg) { a_ = msg; }
  void on_b(const geometry_msgs::msg::Vector3 & msg) { b_ = msg; }

  visualization_msgs::msg::Marker make_arrow(const std::string& ns, int id,
                                             double x, double y, double z,
                                             float r, float g, float b, float a)
  {
    visualization_msgs::msg::Marker m;
    m.header.frame_id = "map";                 // Set RViz fixed frame to "map"
    m.header.stamp = this->get_clock()->now();
    m.ns = ns;
    m.id = id;
    m.type = visualization_msgs::msg::Marker::ARROW;
    m.action = visualization_msgs::msg::Marker::ADD;

    geometry_msgs::msg::Point p0, p1;
    p0.x = 0; p0.y = 0; p0.z = 0;
    p1.x = x; p1.y = y; p1.z = z;
    m.points = {p0, p1};

    // ARROW scales: x = shaft diameter, y = head diameter, z = head length
    m.scale.x = 0.03;
    m.scale.y = 0.06;
    m.scale.z = 0.12;

    m.color.r = r; m.color.g = g; m.color.b = b; m.color.a = a;
    m.lifetime = rclcpp::Duration(0, 700000000); // ~0.7s
    return m;
  }

  visualization_msgs::msg::Marker make_text(const std::string& ns, int id,
                                            double x, double y, double z,
                                            const std::string& text)
  {
    visualization_msgs::msg::Marker m;
    m.header.frame_id = "map";
    m.header.stamp = this->get_clock()->now();
    m.ns = ns;
    m.id = id;
    m.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
    m.action = visualization_msgs::msg::Marker::ADD;

    m.pose.position.x = x;
    m.pose.position.y = y;
    m.pose.position.z = z + 0.12;   // float a bit above arrow head

    m.scale.z = 0.12;               // text height
    m.color.r = 1.0f; m.color.g = 1.0f; m.color.b = 1.0f; m.color.a = 1.0f;
    m.text = text;
    m.lifetime = rclcpp::Duration(0, 700000000);
    return m;
  }

  static std::string fmt_vec(const geometry_msgs::msg::Vector3& v, int prec = 3)
  {
    std::ostringstream ss;
    ss.setf(std::ios::fixed); ss.precision(prec);
    ss << "(x=" << v.x << ", y=" << v.y << ", z=" << v.z << ")";
    return ss.str();
  }

  void tick()
  {
    visualization_msgs::msg::MarkerArray arr;

    if (a_) {
      // StepA arrow + label
      arr.markers.push_back(make_arrow("stepA", 0, a_->x, a_->y, a_->z,
                                       0.2f, 0.4f, 1.0f, 0.9f));
      arr.markers.push_back(make_text("stepA", 1, a_->x, a_->y, a_->z,
                        std::string("StepA ") + fmt_vec(*a_)));
    }

    if (b_) {
      // StepB arrow + label (include the “x=y+z ->” hint)
      arr.markers.push_back(make_arrow("stepB", 0, b_->x, b_->y, b_->z,
                                       0.2f, 1.0f, 0.2f, 0.9f));
      std::ostringstream note;
      note.setf(std::ios::fixed); note.precision(3);
      note << "StepB x=y+z -> " << b_->x << " " << fmt_vec(*b_);
      arr.markers.push_back(make_text("stepB", 1, b_->x, b_->y, b_->z, note.str()));
    }

    if (!arr.markers.empty()) {
      pub_->publish(arr);
    }
  }
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<VectorViz>());
  rclcpp::shutdown();
  return 0;
}
