#include "geometry.hpp"
#include "intersections.hpp"
#include <gtest/gtest.h>
#include <print>
#include <stdexcept>

using namespace geometry;
using namespace intersections;

TEST(IntersectionsTest, LinesCheck) {
    Line line1{{0, 0}, {2, 2}};
    Line line2{{2, 0}, {0, 2}};
    auto result = GetIntersectPoint(line1, line2);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), Point2D(1, 1));
}

TEST(IntersectionsTest, CircleLineCheck){
    Line line{{0, 0}, {2, 0}};
    Circle circle({0, 0}, 1.0);
    auto result = GetIntersectPoint(line, circle);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), Point2D(1, 0));
}

TEST(IntersectionsTest, CirclesCheck){
    Circle circle1({0, 0}, 1);
    Circle circle2({1, 1}, 1);
    auto result = GetIntersectPoint(circle1, circle2);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), Point2D(0, 1));
}

TEST(IntersectionsTest, NoResultCheck){
    Line line{{0, 0}, {2, 2}};
    Rectangle rect({-1, -1}, 2, 2);
    EXPECT_FALSE(GetIntersectPoint(line, rect).has_value());
}