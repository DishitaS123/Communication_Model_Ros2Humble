#ifndef RADIO_RULE_H
#define RADIO_RULE_H

/**
 * Determines whether a point (distance, angle) lies inside an ellipse
 * defined by (a, b) with an x-offset. Angle is in radians and distance is in meters.
 *
 * @param distance_to_receiving_radio_m How far away point is in meters
 * @param angle_to_receiving_radio_rad Angle of point from radio in radians
 * @param elipse_a 'A' value of ellipse
 * @param elipse_b 'B' value of ellipse
 * @param elipse_offset_x Offset of ellipse on x-coordinate
 */
bool RadioRule(
  double distance_to_receiving_radio_m,
  double angle_to_receiving_radio_rad,
  double elipse_a,
  double elipse_b,
  double elipse_offset_x);

#endif // RADIO_RULE_H
