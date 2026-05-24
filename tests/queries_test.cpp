#include "geometry.hpp"
#include "queries.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace queries;

TEST(QueriesTest, DistanceToPointCheck) {
    Line line({0, 0}, {2, 0});
    Point2D point(1, 1);
    auto result = DistanceToPoint(line, point);
    EXPECT_DOUBLE_EQ(result, 1);
}

TEST(QueriesTest, GetBoundBoxCheck) {
    Circle circle({1, 1}, 1);
    auto result = GetBoundBox(circle);
    EXPECT_EQ(result, BoundingBox(0, 0, 2, 2));
}

TEST(QueriesTest, GetHeightCheck) {
    Triangle triangle({0, 0}, {2, 1}, {1, 5});
    auto result = GetHeight(triangle);
    EXPECT_DOUBLE_EQ(result, 5);
}

TEST(QueriesTest, DistanceBetweenShapesTest) {
    Circle circle1({0, 0}, 1);
    Circle circle2({5, 0}, 1);
    auto result = DistanceBetweenShapes(circle1, circle2);
    EXPECT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(result.value(), 3);
}

TEST(QueriesTest, EmptyDistanceTest) {
    Triangle triangle({0, 0}, {2, 1}, {1, 5});
    Circle circle({5, 0}, 1);
    auto result = DistanceBetweenShapes(circle, triangle);
    EXPECT_FALSE(result.has_value());
}