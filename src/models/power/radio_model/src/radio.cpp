#include "radio.h"

using namespace std::chrono_literals;
using std::placeholders::_1;


RadioPublisher::RadioPublisher()
: Node("radio_publisher")
{
  // sensible defaults so node behaves predictably if launch doesn't pass params
  this->declare_parameter("elipse_a", 0.0);
  this->declare_parameter("elipse_b", 0.0);
  this->declare_parameter("elipse_offset_x", 0.0);

  this->init();

  this->publisher_ = this->create_publisher<sensor_msgs::msg::JointState>("comms_radio_bool", 10);

  this->timer_ = this->create_wall_timer(
    500ms, std::bind(&RadioPublisher::send_message, this)); // binds timer

  this->curr_receiving_radio_m_sub_ = this->create_subscription<sensor_msgs::msg::JointState>(
    "curr_to_receiving_radio_m", 10,
    std::bind(&RadioPublisher::curr_receiving_radioCallback, this, _1));

  timer_ = this->create_wall_timer(
    std::chrono::milliseconds(2000),     // publish every (2 seconds)
    std::bind(&RadioPublisher::send_message, this));
}

void RadioPublisher::init()
{
  //From launch file
  this->elipse_offset_x = this->get_parameter("elipse_offset_x").as_double(); //

  this->elipse_a = this->get_parameter("elipse_a").as_double();

  this->elipse_b = this->get_parameter("elipse_b").as_double();

  //Values Subscribed too
  this->curr_distance_to_receiving_radio_m = 0.0;

  this->curr_angle_to_receiving_radio_rad = 0.0;
}

void RadioPublisher::curr_receiving_radioCallback(const sensor_msgs::msg::JointState::SharedPtr msg)
{
  //read in data if message is in correct format
  if (!msg->position.empty()) {

    this->curr_angle_to_receiving_radio_rad = msg->position[0];

    if ((msg->position.size()) > 1) {
      this->curr_distance_to_receiving_radio_m = msg->position[1];
    } else {
      RCLCPP_ERROR(this->get_logger(), "Message does not contain current distance value.");
    }

  } else {
    // Reset to sensible defaults when message empty
    this->curr_angle_to_receiving_radio_rad = 0.0;
    this->curr_distance_to_receiving_radio_m = 0.0;
    RCLCPP_ERROR(this->get_logger(), "Message is empty.");

  }
}

void RadioPublisher::send_message()
{
  bool final_comms_radio_bool = (this->RadioRule(
      this->curr_distance_to_receiving_radio_m,
      this->curr_angle_to_receiving_radio_rad, this->elipse_a, this->elipse_b,
      this->elipse_offset_x));

  // create message of type joint state
  auto message = sensor_msgs::msg::JointState();

  // name of the message is the final comms radio status
  message.name.push_back("final_comms_radio_bool");

  // push back just position
  message.position.push_back(final_comms_radio_bool);

  RCLCPP_INFO(
    this->get_logger(), "Publishing Final Radio Status %d (Distance %.2f m, Angle: %.2f radians)",
    final_comms_radio_bool, this->curr_distance_to_receiving_radio_m,
    this->curr_angle_to_receiving_radio_rad);

  publisher_->publish(message);
}
