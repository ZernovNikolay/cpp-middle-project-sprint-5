#include "geometry.hpp"
#include <gtest/gtest.h>

using namespace geometry;

class Point2DTest : public ::testing::Test {
protected:
    Point2D p1{1.0, 2.0};
    Point2D p2{1.0, 2.0};
    Point2D p3{3.0, 4.0};
    Point2D p4{0.0, 0.0};
};

TEST_F(Point2DTest, EqualityOperator) {
    EXPECT_EQ(p1, p2);
    EXPECT_NE(p1, p3);
}

TEST_F(Point2DTest, LessThanOperator) {
    EXPECT_TRUE(p1 < p3);
    EXPECT_FALSE(p3 < p1);
}

TEST_F(Point2DTest, ArithmeticOperations) {
    Point2D sum = p1 + p3;
    EXPECT_DOUBLE_EQ(sum.x, 4.0);
    EXPECT_DOUBLE_EQ(sum.y, 6.0);

    Point2D diff = p3 - p1;
    EXPECT_DOUBLE_EQ(diff.x, 2.0);
    EXPECT_DOUBLE_EQ(diff.y, 2.0);

    Point2D scaled = p1 * 2.0;
    EXPECT_DOUBLE_EQ(scaled.x, 2.0);
    EXPECT_DOUBLE_EQ(scaled.y, 4.0);

    Point2D divided = p3 / 2.0;
    EXPECT_DOUBLE_EQ(divided.x, 1.5);
    EXPECT_DOUBLE_EQ(divided.y, 2.0);
}

TEST_F(Point2DTest, GeometricOperations) {
    EXPECT_DOUBLE_EQ(p1.Dot(p3), 11.0);
    EXPECT_DOUBLE_EQ(p1.Cross(p3), -2.0);
    EXPECT_DOUBLE_EQ(p1.Length(), std::sqrt(5.0));
    EXPECT_DOUBLE_EQ(p4.DistanceTo(p3), 5.0);
}

TEST_F(Point2DTest, Normalization) {
    Point2D normalized = p1.Normalize();
    double length = normalized.Length();
    EXPECT_NEAR(length, 1.0, 1e-10);

    Point2D zero{0.0, 0.0};
    Point2D zero_normalized = zero.Normalize();
    EXPECT_DOUBLE_EQ(zero_normalized.x, 0.0);
    EXPECT_DOUBLE_EQ(zero_normalized.y, 0.0);
}

class LineTest : public ::testing::Test {
protected:
    Line line{{0.0, 0.0}, {3.0, 4.0}};
    Line horizontal{{0.0, 0.0}, {5.0, 0.0}};
    Line vertical{{0.0, 0.0}, {0.0, 5.0}};
};

TEST_F(LineTest, LengthCalculation) {
    EXPECT_DOUBLE_EQ(line.Length(), 5.0);
    EXPECT_DOUBLE_EQ(horizontal.Length(), 5.0);
    EXPECT_DOUBLE_EQ(vertical.Length(), 5.0);
}

TEST_F(LineTest, CenterCalculation) {
    Point2D center = line.Center();
    EXPECT_DOUBLE_EQ(center.x, 1.5);
    EXPECT_DOUBLE_EQ(center.y, 2.0);

    Point2D h_center = horizontal.Center();
    EXPECT_DOUBLE_EQ(h_center.x, 2.5);
    EXPECT_DOUBLE_EQ(h_center.y, 0.0);
}

TEST_F(LineTest, DirectionVector) {
    Point2D direction = line.Direction();
    EXPECT_NEAR(direction.x, 0.6, 1e-10);
    EXPECT_NEAR(direction.y, 0.8, 1e-10);
    EXPECT_NEAR(direction.Length(), 1.0, 1e-10);
}

TEST_F(LineTest, BoundingBox) {
    geometry::BoundingBox bbox = line.BoundBox();
    EXPECT_DOUBLE_EQ(bbox.min_x, 0.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 3.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 0.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 4.0);
}

TEST_F(LineTest, VerticesAndLines) {
    auto vertices = line.Vertices();
    EXPECT_EQ(vertices.size(), 2);
    EXPECT_EQ(vertices[0], Point2D(0.0, 0.0));
    EXPECT_EQ(vertices[1], Point2D(3.0, 4.0));

    auto lines = line.Lines();
    EXPECT_EQ(lines.x[0], 0.0);
    EXPECT_EQ(lines.x[1], 3.0);
    EXPECT_EQ(lines.y[0], 0.0);
    EXPECT_EQ(lines.y[1], 4.0);
}

class TriangleTest : public ::testing::Test {
protected:
    Triangle triangle{{0.0, 0.0}, {4.0, 0.0}, {2.0, 3.0}};
    Triangle right_triangle{{0.0, 0.0}, {3.0, 0.0}, {0.0, 4.0}};
};

TEST_F(TriangleTest, AreaCalculation) {
    EXPECT_DOUBLE_EQ(triangle.Area(), 6.0);
    EXPECT_DOUBLE_EQ(right_triangle.Area(), 6.0);
}

TEST_F(TriangleTest, HeightCalculation) {
    EXPECT_DOUBLE_EQ(triangle.Height(), 3.0);
    EXPECT_DOUBLE_EQ(right_triangle.Height(), 4.0);
}

TEST_F(TriangleTest, CenterCalculation) {
    Point2D center = triangle.Center();
    EXPECT_DOUBLE_EQ(center.x, 2.0);
    EXPECT_DOUBLE_EQ(center.y, 1.0);
}

TEST_F(TriangleTest, BoundingBox) {
    BoundingBox bbox = triangle.BoundBox();
    EXPECT_DOUBLE_EQ(bbox.min_x, 0.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 0.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 3.0);
}

TEST_F(TriangleTest, VerticesAndLines) {
    auto vertices = triangle.Vertices();
    EXPECT_EQ(vertices.size(), 3);
    EXPECT_EQ(vertices[0], Point2D(0.0, 0.0));
    EXPECT_EQ(vertices[1], Point2D(4.0, 0.0));
    EXPECT_EQ(vertices[2], Point2D(2.0, 3.0));

    auto lines = triangle.Lines();
    EXPECT_EQ(lines.x.size(), 4);
    EXPECT_EQ(lines.y.size(), 4);
    EXPECT_DOUBLE_EQ(lines.x[3], lines.x[0]);  // Замыкание на первую точку
}

class RectangleTest : public ::testing::Test {
protected:
    Rectangle rect{{1.0, 2.0}, 3.0, 4.0};
    Rectangle square{{0.0, 0.0}, 5.0, 5.0};
};

TEST_F(RectangleTest, AreaCalculation) {
    EXPECT_DOUBLE_EQ(rect.Area(), 12.0);
    EXPECT_DOUBLE_EQ(square.Area(), 25.0);
}

TEST_F(RectangleTest, HeightCalculation) {
    EXPECT_DOUBLE_EQ(rect.Height(), 4.0);
    EXPECT_DOUBLE_EQ(square.Height(), 5.0);
}

TEST_F(RectangleTest, CenterCalculation) {
    Point2D center = rect.Center();
    EXPECT_DOUBLE_EQ(center.x, 2.5);
    EXPECT_DOUBLE_EQ(center.y, 4.0);
}

TEST_F(RectangleTest, BoundingBox) {
    BoundingBox bbox = rect.BoundBox();
    EXPECT_DOUBLE_EQ(bbox.min_x, 1.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 4.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, 2.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 6.0);
}

TEST_F(RectangleTest, VerticesAndLines) {
    auto vertices = rect.Vertices();
    EXPECT_EQ(vertices.size(), 4);
    EXPECT_EQ(vertices[0], Point2D(1.0, 2.0));
    EXPECT_EQ(vertices[1], Point2D(4.0, 2.0));
    EXPECT_EQ(vertices[2], Point2D(4.0, 6.0));
    EXPECT_EQ(vertices[3], Point2D(1.0, 6.0));

    auto lines = rect.Lines();
    EXPECT_EQ(lines.x.size(), 5);
    EXPECT_EQ(lines.y.size(), 5);
    EXPECT_DOUBLE_EQ(lines.x[4], lines.x[0]);  // Замыкание на первую точку
}

class CircleTest : public ::testing::Test {
protected:
    Circle circle{{0.0, 0.0}, 5.0};
    Circle offset_circle{{2.0, 3.0}, 2.0};
};

TEST_F(CircleTest, HeightCalculation) {
    EXPECT_DOUBLE_EQ(circle.Height(), 10.0);
    EXPECT_DOUBLE_EQ(offset_circle.Height(), 4.0);
}

TEST_F(CircleTest, CenterCalculation) {
    Point2D center = circle.Center();
    EXPECT_DOUBLE_EQ(center.x, 0.0);
    EXPECT_DOUBLE_EQ(center.y, 0.0);

    Point2D offset_center = offset_circle.Center();
    EXPECT_DOUBLE_EQ(offset_center.x, 2.0);
    EXPECT_DOUBLE_EQ(offset_center.y, 3.0);
}

TEST_F(CircleTest, BoundingBox) {
    BoundingBox bbox = circle.BoundBox();
    EXPECT_DOUBLE_EQ(bbox.min_x, -5.0);
    EXPECT_DOUBLE_EQ(bbox.max_x, 5.0);
    EXPECT_DOUBLE_EQ(bbox.min_y, -5.0);
    EXPECT_DOUBLE_EQ(bbox.max_y, 5.0);
}

TEST_F(CircleTest, VerticesGeneration) {
    auto vertices = circle.Vertices(4);
    EXPECT_EQ(vertices.size(), 4);

    // Проверяем что вершины лежат на окружности
    for (const auto &vertex : vertices) {
        double distance = circle.center_p.DistanceTo(vertex);
        EXPECT_NEAR(distance, 5.0, 1e-10);
    }
}

TEST_F(CircleTest, LinesGeneration) {
    auto lines = circle.Lines(8);
    EXPECT_GE(lines.x.size(), 8);
    EXPECT_GE(lines.y.size(), 8);

    // Проверяем что первая и последняя точки совпадают (замкнутость)
    EXPECT_NEAR(lines.x.front(), lines.x.back(), 1e-10);
    EXPECT_NEAR(lines.y.front(), lines.y.back(), 1e-10);
}