#ifndef TEST_LOAD_NODE_H
#define TEST_LOAD_NODE_H

#include <thread>
#include <memory>
#include <optional>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <ctime>

/**
 * Test Load Node Class inherits from C++ ROS client library
 */
class TestLoadNode: public rclcpp::Node
{
public:
  /**
   * @brief Test Load Node Constructor
   */
  TestLoadNode();

private:
  /**
   * @brief Test Load Node function for handling the message publishing functionality
   */
  void publishRadio();

  /**
   * @brief Test Load Node Initiialize our publisher objects representing our radio
   */
  rclcpp::Publisher < sensor_msgs::msg::JointState > ::SharedPtr curr_rad_pos_pub;

  /**
   * @brief Timer object
   * */
  rclcpp::TimerBase::SharedPtr timer_;
};

#endif // TEST_LOAD_NODE_H
