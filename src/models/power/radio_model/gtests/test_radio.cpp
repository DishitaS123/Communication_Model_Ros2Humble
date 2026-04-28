#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cmath>

#include "radio_rule.h"

using ::testing::_;
using ::testing::Return;

/**
 * @class RadioRuleTest
 *
 * @brief Test fixture for RadioRule functionality
 *
 * This class provides a test environment for the RadioRule ellipse
 * calculation used in radio communication modeling.
 */
class RadioRuleTest : public ::testing::Test
{
protected:
  RadioRuleTest() = default;

  ~RadioRuleTest() override = default;
};

/**
 * @test PointAtOriginIsInside
 *
 * @brief Point @ origin
 */
TEST_F(RadioRuleTest, PointAtOriginIsInside)
{
  double distance = 0.0;
  double angle = 0.0;
  double a = 10.0;
  double b = 5.0;
  double offset_x = 0.0;

  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_TRUE(result) << "Point at origin should be inside ellipse";
}

/**
 * @test PointInsideEllipseOnXAxis
 *
 * @brief True case on x-axis
 */
TEST_F(RadioRuleTest, PointInsideEllipseOnXAxis)
{
  double distance = 5.0;
  double angle = 0.0;  // on x-axis
  double a = 10.0;
  double b = 5.0;
  double offset_x = 0.0;

  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_TRUE(result) << "Point (5, 0) should be inside ellipse";
}


/**
 * @test PointOutsideEllipseXAxis
 *
 * @brief False case on x-axis
 */
TEST_F(RadioRuleTest, PointOutsideEllipseXAxis)
{
  double distance = 15.0;
  double angle = 0.0;
  double a = 10.0;
  double b = 5.0;
  double offset_x = 0.0;

  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_FALSE(result) << "Point (15, 0) should be outside the ellipse";
}


/**
 * @test PointOutsideEllipseYAxis
 *
 * @brief False case on y-axis
 */
TEST_F(RadioRuleTest, PointOutsideEllipseYAxis)
{
  double distance = 10.0;
  double angle = M_PI / 2.0;  // pi/2 = 90 degrees
  double a = 10.0;
  double b = 5.0;
  double offset_x = 0.0;

  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_FALSE(result) << "Point (0, 10) should be outside ellipse with b=5";
}


/**
 * @test NegativeOffsetShiftsCenter
 *
 * @brief True case: Negative x_offset
 */
TEST_F(RadioRuleTest, NegativeOffsetShiftsCenter)
{
  double distance = -5.0;
  double angle = M_PI;    // pi = 180 degrees
  double a = 10.0;
  double b = 5.0;
  double offset_x = -5.0;


  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_TRUE(result) << "Point at offset center should be inside";
}

/**
 * @test DiagonalPointInsideEllipse
 *
 * @brief True case: diagonal point
 */
TEST_F(RadioRuleTest, DiagonalPointInsideEllipse)
{
  double distance = 4.0;
  double angle = M_PI / 4.0;  // pi/4 = 45 degrees
  double a = 10.0;
  double b = 5.0;
  double offset_x = 0.0;

  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_TRUE(result) << "Diagonal point should be inside ellipse";
}


/**
 * @test CircularCase
 *
 * @brief True case: testing a circle
 */
TEST_F(RadioRuleTest, CircularCase)
{
  double distance = 5.0;
  double angle = M_PI / 4.0;
  double a = 10.0;
  double b = 10.0;  // same as a, so it's a circle
  double offset_x = 0.0;

  bool result = RadioRule(distance, angle, a, b, offset_x);
  EXPECT_TRUE(result) << "Point should be inside circular ellipse";
}

int main(int argc, char ** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
