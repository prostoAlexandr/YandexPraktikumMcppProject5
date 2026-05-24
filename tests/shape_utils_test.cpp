#include <algorithm>
#include <gtest/gtest.h>
#include <variant>
#include "geometry.hpp"
#include "shape_utils.hpp"

using namespace geometry;
using namespace utils;

TEST(ShapeUtilsTest, MakeCircleCheck) {
    auto shapes = ParseShapes("circle 1 2 3;");
    EXPECT_EQ(shapes.size(), 1);
    auto circle = shapes[0];
    EXPECT_TRUE(std::holds_alternative<Circle>(circle));
    EXPECT_EQ(std::get<Circle>(circle), Circle({1, 2}, 3));
}

TEST(ShapeUtilsTest, MakeLineCheck) {
    auto shapes = ParseShapes("line 1 2 3 4;");
    EXPECT_EQ(shapes.size(), 1);
    auto line = shapes[0];
    EXPECT_TRUE(std::holds_alternative<Line>(line));
    EXPECT_EQ(std::get<Line>(line), Line({1, 2}, {3, 4}));
}

TEST(ShapeUtilsTest, MakeTriangleCheck) {
    auto shapes = ParseShapes("triangle 1 2 3 4 5 6;");
    EXPECT_EQ(shapes.size(), 1);
    auto triangle = shapes[0];
    EXPECT_TRUE(std::holds_alternative<Triangle>(triangle));
    EXPECT_EQ(std::get<Triangle>(triangle), Triangle({1, 2}, {3, 4}, {5, 6}));
}

TEST(ShapeUtilsTest, MakeRectangleCheck){
    auto shapes = ParseShapes("rectangle 1 2 3 4");
    EXPECT_EQ(shapes.size(), 1);
    auto rectangle = shapes[0];
    EXPECT_TRUE(std::holds_alternative<Rectangle>(rectangle));
    EXPECT_EQ(std::get<Rectangle>(rectangle), Rectangle({1, 2}, 3, 4));
}

TEST(ShapeUtilsTest, MakePolygonCheck){
    auto shapes = ParseShapes("polygon 1 2 3 4");
    EXPECT_EQ(shapes.size(), 1);
    auto polygon = shapes[0];
    EXPECT_TRUE(std::holds_alternative<RegularPolygon>(polygon));
    EXPECT_EQ(std::get<RegularPolygon>(polygon), RegularPolygon({1, 2}, 3, 4));
}

const std::vector<Shape> shapes = {Circle({0, 0}, 1), Rectangle({10, 10}, 2, 2), Circle({1, 1}, 1.1), Rectangle({11, 11}, 3, 3)};

TEST(ShapeUtilsTest, FindAllCollisionsCheck)
{
    auto result = FindAllCollisions(shapes);
    EXPECT_EQ(result.size(), 2);
    auto pair = result[0];
    EXPECT_TRUE(std::holds_alternative<Circle>(pair.first) && std::holds_alternative<Circle>(pair.second));
    pair = result[1];
    EXPECT_TRUE(std::holds_alternative<Rectangle>(pair.first) && std::holds_alternative<Rectangle>(pair.second));
}

TEST(ShapeUtilsTest, FindHighestShapeCheck){
    auto result = FindHighestShape(shapes);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 3);
}

TEST(ShapeUtilsTest, FindLowestShapeCheck){
    auto result = FindLowestShape(shapes);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 0);
}