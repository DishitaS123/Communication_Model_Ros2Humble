#include <cmath>
#include "radio_rule.h"
#include "radio.h"

using namespace std::chrono_literals;
using std::placeholders::_1;

bool RadioRule(
  double distance_to_receiving_radio_m, double angle_to_receiving_radio_rad, double elipse_a,
  double elipse_b, double elipse_offset_x)
{
  //Curr_Distance in m and Angle in radians subcribed
  double x = distance_to_receiving_radio_m * cos(angle_to_receiving_radio_rad);
  double y = distance_to_receiving_radio_m * sin(angle_to_receiving_radio_rad);

  // Guard against invalid ellipse parameters (avoid divide-by-zero)
  if (elipse_a <= 0.0 || elipse_b <= 0.0) {
    // Invalid ellipse size: treat as out-of-range (radio off)
    return false;
  }
  bool ret = false;
  // return based on ellipse math: point is inside ellipse if calculation <= 1
  double calculation = (pow((x - elipse_offset_x), 2) / (elipse_a * elipse_a)) +
    ((y * y) / (elipse_b * elipse_b));
  if (calculation <= 1) {
    ret = true;
  }

  return ret;
}

bool RadioPublisher::RadioRule(
  double distance_to_receiving_radio_m, double angle_to_receiving_radio_rad, double elipse_a,
  double elipse_b, double elipse_offset_x)
{
  return ::RadioRule(
    distance_to_receiving_radio_m, angle_to_receiving_radio_rad, elipse_a,
    elipse_b, elipse_offset_x);
}
