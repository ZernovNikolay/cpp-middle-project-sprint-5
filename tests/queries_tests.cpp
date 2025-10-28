#include "queries.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::queries;

class PointToShapeDistanceTest : public ::testing::Test {
protected:
    Point2D origin{0.0, 0.0};
    Point2D point{1.0, 1.0};
};

TEST_F(PointToShapeDistanceTest, DistanceToLine) {
    Shape line{Line{{2.0, 0.0}, {2.0, 2.0}}};
    double distance = DistanceToPoint(line, origin);
    EXPECT_DOUBLE_EQ(distance, 2.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToLinePerpendicular) {
    Shape line{Line{{0.0, 2.0}, {2.0, 2.0}}};
    double distance = DistanceToPoint(line, point);
    EXPECT_DOUBLE_EQ(distance, 1.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToLineEndpoint) {
    Shape line{Line{{3.0, 3.0}, {5.0, 5.0}}};
    double distance = DistanceToPoint(line, point);
    EXPECT_NEAR(distance, std::sqrt(8.0), 1e-10);
}

TEST_F(PointToShapeDistanceTest, DistanceToTriangle) {
    Shape triangle{Triangle{{2.0, 0.0}, {4.0, 0.0}, {3.0, 2.0}}};
    double distance = DistanceToPoint(triangle, origin);
    EXPECT_DOUBLE_EQ(distance, 2.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToRectangle) {
    Shape rect{Rectangle{{2.0, 1.0}, 3.0, 2.0}};
    double distance = DistanceToPoint(rect, origin);
    EXPECT_DOUBLE_EQ(distance, std::sqrt(5.0));
}

TEST_F(PointToShapeDistanceTest, DistanceToCircle) {
    Shape circle{Circle{{5.0, 0.0}, 2.0}};
    double distance = DistanceToPoint(circle, origin);
    EXPECT_DOUBLE_EQ(distance, 3.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToCircleInside) {
    Shape circle{Circle{{1.0, 1.0}, 3.0}};
    double distance = DistanceToPoint(circle, origin);
    EXPECT_DOUBLE_EQ(distance, 0.0);  // Точка внутри окружности
}

TEST_F(PointToShapeDistanceTest, DistanceToRegularPolygon) {
    Shape poly{RegularPolygon{{3.0, 0.0}, 1.0, 6}};
    double distance = DistanceToPoint(poly, origin);
    EXPECT_NEAR(distance, 2.0, 1e-10);
}

TEST_F(PointToShapeDistanceTest, DistanceToPolygon) {
    std::vector<Point2D> vertices{{2.0, 0.0}, {4.0, 0.0}, {3.0, 2.0}};
    Shape polygon{Polygon{vertices}};
    double distance = DistanceToPoint(polygon, origin);
    EXPECT_DOUBLE_EQ(distance, 2.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToComplexShape) {
    Shape triangle{Triangle{{-1.0, -1.0}, {1.0, -1.0}, {0.0, 1.0}}};
    double distance = DistanceToPoint(triangle, Point2D{0.0, 2.0});
    EXPECT_DOUBLE_EQ(distance, 1.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToHorizontalLine) {
    Shape line{Line{{-2.0, 3.0}, {2.0, 3.0}}};
    double distance = DistanceToPoint(line, origin);
    EXPECT_DOUBLE_EQ(distance, 3.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToVerticalLine) {
    Shape line{Line{{3.0, -2.0}, {3.0, 2.0}}};
    double distance = DistanceToPoint(line, origin);
    EXPECT_DOUBLE_EQ(distance, 3.0);
}

TEST_F(PointToShapeDistanceTest, DistanceToLargeCircle) {
    Shape circle{Circle{{0.0, 0.0}, 10.0}};
    double distance = DistanceToPoint(circle, Point2D{15.0, 0.0});
    EXPECT_DOUBLE_EQ(distance, 5.0);
}

class ShapeToShapeDistanceTest : public ::testing::Test {
protected:
    Shape circle{Circle{{5.0, 0.0}, 1.0}};
    Shape line{Line{{2.0, 1.0}, {2.0, 3.0}}};
};

TEST_F(ShapeToShapeDistanceTest, LineToLineDistance) {
    Shape line1{Line{{0.0, 0.0}, {1.0, 0.0}}};
    Shape line2{Line{{3.0, 1.0}, {4.0, 1.0}}};
    auto distance = DistanceBetweenShapes(line1, line2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_NEAR(*distance, std::sqrt(5.0), 1e-10);  // √((3-1)² + (1-0)²) = √5
}
TEST_F(ShapeToShapeDistanceTest, LineToLineParallel) {
    Shape line1{Line{{0.0, 0.0}, {2.0, 0.0}}};
    Shape line2{Line{{0.0, 3.0}, {2.0, 3.0}}};
    auto distance = DistanceBetweenShapes(line1, line2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_DOUBLE_EQ(*distance, 3.0);
}

TEST_F(ShapeToShapeDistanceTest, LineToLineIntersecting) {
    Shape line1{Line{{0.0, 0.0}, {2.0, 2.0}}};
    Shape line2{Line{{0.0, 2.0}, {2.0, 0.0}}};
    auto distance = DistanceBetweenShapes(line1, line2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_DOUBLE_EQ(*distance, 0.0);  // Пересекаются
}

TEST_F(ShapeToShapeDistanceTest, CircleToCircleDistance) {
    Shape circle1{Circle{{0.0, 0.0}, 2.0}};
    Shape circle2{Circle{{6.0, 0.0}, 2.0}};
    auto distance = DistanceBetweenShapes(circle1, circle2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_DOUBLE_EQ(*distance, 2.0);
}

TEST_F(ShapeToShapeDistanceTest, CircleToCircleOverlap) {
    Shape circle1{Circle{{0.0, 0.0}, 3.0}};
    Shape circle2{Circle{{4.0, 0.0}, 2.0}};
    auto distance = DistanceBetweenShapes(circle1, circle2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_DOUBLE_EQ(*distance, 0.0);  // Пересекаются
}

TEST_F(ShapeToShapeDistanceTest, CircleToCircleTangent) {
    Shape circle1{Circle{{0.0, 0.0}, 2.0}};
    Shape circle2{Circle{{4.0, 0.0}, 2.0}};
    auto distance = DistanceBetweenShapes(circle1, circle2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_DOUBLE_EQ(*distance, 0.0);  // Касаются
}

TEST_F(ShapeToShapeDistanceTest, LineToCircleDistance) {
    Shape line{Line{{0.0, 3.0}, {3.0, 3.0}}};
    Shape circle{Circle{{1.0, 1.0}, 1.0}};
    auto distance = DistanceBetweenShapes(line, circle);
    ASSERT_FALSE(distance.has_value());
}

TEST_F(ShapeToShapeDistanceTest, LineToCircleIntersecting) {
    Shape line{Line{{0.0, 1.0}, {3.0, 1.0}}};
    Shape circle{Circle{{1.0, 1.0}, 1.0}};
    auto distance = DistanceBetweenShapes(line, circle);
    ASSERT_FALSE(distance.has_value());
}

TEST_F(ShapeToShapeDistanceTest, UnsupportedCombinationTriangle) {
    Shape triangle{Triangle{{0.0, 0.0}, {2.0, 0.0}, {1.0, 2.0}}};
    Shape rect{Rectangle{{3.0, 0.0}, 2.0, 2.0}};
    auto distance = DistanceBetweenShapes(triangle, rect);
    EXPECT_FALSE(distance.has_value());
}

TEST_F(ShapeToShapeDistanceTest, UnsupportedCombinationPolygon) {
    std::vector<Point2D> vertices{{0.0, 0.0}, {2.0, 0.0}, {1.0, 2.0}};
    Shape polygon{Polygon{vertices}};
    auto distance = DistanceBetweenShapes(polygon, circle);
    EXPECT_FALSE(distance.has_value());
}

TEST_F(ShapeToShapeDistanceTest, UnsupportedCombinationRegularPolygon) {
    Shape poly{RegularPolygon{{0.0, 0.0}, 2.0, 6}};
    Shape triangle{Triangle{{3.0, 0.0}, {5.0, 0.0}, {4.0, 2.0}}};
    auto distance = DistanceBetweenShapes(poly, triangle);
    EXPECT_FALSE(distance.has_value());
}

TEST_F(ShapeToShapeDistanceTest, LineToLineDiagonal) {
    Shape line1{Line{{0.0, 0.0}, {1.0, 1.0}}};
    Shape line2{Line{{2.0, 0.0}, {3.0, 1.0}}};
    auto distance = DistanceBetweenShapes(line1, line2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_NEAR(*distance, std::sqrt(2.0), 1e-10);
}

TEST_F(ShapeToShapeDistanceTest, CircleToCircleDifferentSizes) {
    Shape circle1{Circle{{0.0, 0.0}, 1.0}};
    Shape circle2{Circle{{5.0, 0.0}, 3.0}};
    auto distance = DistanceBetweenShapes(circle1, circle2);
    ASSERT_TRUE(distance.has_value());
    EXPECT_DOUBLE_EQ(*distance, 1.0);
}

class BoundingBoxTest : public ::testing::Test {
protected:
    Shape triangle{Triangle{{0.0, 0.0}, {3.0, 0.0}, {1.5, 2.0}}};
    Shape rect{Rectangle{{1.0, 1.0}, 4.0, 3.0}};
    Shape circle{Circle{{2.0, 2.0}, 1.5}};
};

TEST_F(BoundingBoxTest, TriangleBoundingBox) {
    auto bbox = GetBoundBox(triangle);
    EXPECT_DOUBLE_EQ(bbox.min_x, 0.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 3.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 0.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 2.0);
}

TEST_F(BoundingBoxTest, RectangleBoundingBox) {
    auto bbox = GetBoundBox(rect);
    EXPECT_DOUBLE_EQ(bbox.min_x, 1.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 5.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 1.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 4.0);
}

TEST_F(BoundingBoxTest, CircleBoundingBox) {
    auto bbox = GetBoundBox(circle);
    EXPECT_DOUBLE_EQ(bbox.min_x, 0.5);
    EXPECT_DOUBLE_EQ(bbox.max_x, 3.5);
    EXPECT_DOUBLE_EQ(bbox.min_y, 0.5);
    EXPECT_DOUBLE_EQ(bbox.max_y, 3.5);
}

TEST_F(BoundingBoxTest, LineBoundingBox) {
    Shape line{Line{{1.0, 2.0}, {4.0, 5.0}}};
    auto bbox = GetBoundBox(line);
    EXPECT_DOUBLE_EQ(bbox.min_x, 1.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 2.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 5.0);
}

TEST_F(BoundingBoxTest, RegularPolygonBoundingBox) {
    Shape poly{RegularPolygon{{2.0, 2.0}, 1.0, 6}};
    auto bbox = GetBoundBox(poly);
    EXPECT_NEAR(bbox.min_x, 1.0, 1e-10);
    EXPECT_NEAR(bbox.max_x, 3.0, 1e-10);
    EXPECT_NEAR(bbox.min_y, 1.0, 1e-10);
    EXPECT_NEAR(bbox.max_y, 3.0, 1e-10);
}

TEST_F(BoundingBoxTest, PolygonBoundingBox) {
    std::vector<Point2D> vertices{{1.0, 1.0}, {4.0, 1.0}, {3.0, 3.0}, {2.0, 4.0}};
    Shape polygon{Polygon{vertices}};
    auto bbox = GetBoundBox(polygon);
    EXPECT_DOUBLE_EQ(bbox.min_x, 1.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 1.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 4.0);
}

TEST_F(BoundingBoxTest, SinglePointLineBoundingBox) {
    Shape line{Line{{2.0, 3.0}, {2.0, 3.0}}};
    auto bbox = GetBoundBox(line);
    EXPECT_DOUBLE_EQ(bbox.min_x, 2.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 2.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 3.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 3.0);
}

class BoundingBoxesOverlapTest : public ::testing::Test {
protected:
    Shape triangle1{Triangle{{0.0, 0.0}, {2.0, 0.0}, {1.0, 2.0}}};
    Shape triangle2{Triangle{{1.0, 1.0}, {3.0, 1.0}, {2.0, 3.0}}};
    Shape triangle3{Triangle{{10.0, 10.0}, {12.0, 10.0}, {11.0, 12.0}}};
};

TEST_F(BoundingBoxesOverlapTest, OverlappingTriangles) { EXPECT_TRUE(BoundingBoxesOverlap(triangle1, triangle2)); }

TEST_F(BoundingBoxesOverlapTest, NonOverlappingTriangles) { EXPECT_FALSE(BoundingBoxesOverlap(triangle1, triangle3)); }

TEST_F(BoundingBoxesOverlapTest, SameShapeOverlap) { EXPECT_TRUE(BoundingBoxesOverlap(triangle1, triangle1)); }

TEST_F(BoundingBoxesOverlapTest, RectangleAndCircleOverlap) {
    Shape rect{Rectangle{{1.0, 1.0}, 2.0, 2.0}};
    Shape circle{Circle{{2.0, 2.0}, 1.5}};
    EXPECT_TRUE(BoundingBoxesOverlap(rect, circle));
}

TEST_F(BoundingBoxesOverlapTest, LineAndTriangleOverlap) {
    Shape line{Line{{0.5, 0.5}, {1.5, 1.5}}};
    EXPECT_TRUE(BoundingBoxesOverlap(line, triangle1));
}

TEST_F(BoundingBoxesOverlapTest, TouchButNotOverlap) {
    Shape rect1{Rectangle{{0.0, 0.0}, 2.0, 2.0}};
    Shape rect2{Rectangle{{2.0, 0.0}, 2.0, 2.0}};
    EXPECT_FALSE(BoundingBoxesOverlap(rect1, rect2));
}

TEST_F(BoundingBoxesOverlapTest, ComplexShapesOverlap) {
    Shape poly1{Polygon{std::vector<Point2D>{{0.0, 0.0}, {3.0, 0.0}, {1.5, 2.0}}}};
    Shape poly2{Polygon{std::vector<Point2D>{{2.0, 1.0}, {4.0, 1.0}, {3.0, 3.0}}}};
    EXPECT_TRUE(BoundingBoxesOverlap(poly1, poly2));
}

TEST_F(BoundingBoxesOverlapTest, RegularPolygonAndCircleOverlap) {
    Shape poly{RegularPolygon{{2.0, 2.0}, 1.0, 6}};
    Shape circle{Circle{{3.0, 2.0}, 1.0}};
    EXPECT_TRUE(BoundingBoxesOverlap(poly, circle));
}

TEST_F(BoundingBoxesOverlapTest, FarApartShapes) {
    Shape rect1{Rectangle{{0.0, 0.0}, 1.0, 1.0}};
    Shape rect2{Rectangle{{10.0, 10.0}, 1.0, 1.0}};
    EXPECT_FALSE(BoundingBoxesOverlap(rect1, rect2));
}