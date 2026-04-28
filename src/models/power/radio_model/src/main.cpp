#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "radio.h"
#include "test_load_node.h"


#include "rclcpp/rclcpp.hpp"

/**
 * Initializes radio publisher node and handles functionality
 */
int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);

  // only needs to start the `loads` executable
  auto radio_publisher_node = std::make_shared<RadioPublisher>();

  rclcpp::executors::MultiThreadedExecutor executor;
  //executor.add_node(test_load_node);
  executor.add_node(radio_publisher_node);
  executor.spin();

  rclcpp::shutdown();
  return 0;
}
