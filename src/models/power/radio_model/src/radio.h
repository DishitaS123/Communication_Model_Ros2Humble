#ifndef RADIO_H
#define RADIO_H

#include <thread>
#include <memory>
#include <optional>
#include <string>
#include <chrono>

#include <random>
#include <ctime>
#include <cmath>


#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joint_state.hpp>

#include <functional>
#include "test_load_node.h"
#include "radio_rule.h"

/**
 * @class RadioPublisher
 *
 * @brief Radio Panel Publisher Class inherits from C++ ROS client library
 */
class RadioPublisher: public rclcpp::Node
{
public:
  /**
   * @brief Radio Publisher Constructor
   */
  RadioPublisher();

  /**
   * Exposed helper for determining whether a point (distance, angle) lies inside an
   * ellipse defined by (a, b) with an x-offset. Angle is in radians.
   * Made static so tests can call it without needing a fully-initialized node.
   * This delegates to the global RadioRule function.
   *
   * @param distance_to_receiving_radio_m How far away point is in meters
   * @param angle_to_receiving_radio_rad Angle of point from radio in radians
   * @param elipse_a 'A' value of ellipse
   * @param elipse_b 'B' value of ellipse
   * @param elipse_offset_x Offset of ellipse on x-coordinate
   */
  static bool RadioRule(
    double distance_to_receiving_radio_m, double angle_to_receiving_radio_rad,
    double elipse_a, double elipse_b, double elipse_offset_x);

private:
  /**
   * @brief Radio Initializer Method which retrieves values for Radio from launch file
   */
  void init();

  /**
   * @brief Schedules how often we send message about final communication radio status (on/off)
   */
  void send_message();

  /**
   * @brief Pointer for timer
   */
  rclcpp::TimerBase::SharedPtr timer_;

  /**
   * @brief Pointer for publishing to topic
   */
  rclcpp::Publisher < sensor_msgs::msg::JointState > ::SharedPtr publisher_;

  /* RadioRule moved to public static above */

  /**
   * @brief Initializes variables for comms radio calculations
   */
  double elipse_a = 0.0;

  /**
   * @brief Initializes variables for comms radio calculations
   */
  double elipse_b = 0.0;

  /**
   * @brief Initializes variables for comms radio calculations
   */
  double elipse_offset_x = 0.0;

  /**
   * @brief Initializes variables for comms radio calculations
   */
  double curr_distance_to_receiving_radio_m;

  /**
   * @brief Initializes variables for comms radio calculations
   */
  double curr_angle_to_receiving_radio_rad;

  /**
   * @brief Callback functions for subscriptions to radius_m topics
   */
  void curr_receiving_radioCallback(const sensor_msgs::msg::JointState::SharedPtr msg);

  /**
   * @brief Subscription pointers for radius topic
   */
  rclcpp::Subscription < sensor_msgs::msg::JointState > ::SharedPtr curr_receiving_radio_m_sub_;

};

#endif // RADIO_H
