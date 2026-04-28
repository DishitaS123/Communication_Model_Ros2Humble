#include "test_load_node.h"


using namespace std::chrono_literals;
using std::placeholders::_1;


TestLoadNode::TestLoadNode()
: Node("test_load_node")
{
  //publish radio
  curr_rad_pos_pub = this->create_publisher<sensor_msgs::msg::JointState>(
    "curr_to_receiving_radio_m", 10);

  // publish every 2 seconds (currently in our load launch file we have that each load is published over two seconds -> ask about this)
  timer_ = this->create_wall_timer(
    std::chrono::milliseconds(2000),
    std::bind(&TestLoadNode::publishRadio, this));
}

void TestLoadNode::publishRadio()
{
  // angle_rad
  auto radio_msg = sensor_msgs::msg::JointState();

  // push back the angle in radians as position
  radio_msg.position.push_back(0.5);       // angle testing for radio
  radio_msg.name.push_back("Current Angle (radians)");

  // push back power dr in watts to position
  radio_msg.position.push_back(1.0);
  radio_msg.name.push_back("Current Distance (meters)");
  curr_rad_pos_pub->publish(radio_msg);
}
