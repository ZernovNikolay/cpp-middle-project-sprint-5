#include "intersections.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::intersections;

class IntersectionsTest : public ::testing::Test {
protected:
    Line line1{{0.0, 0.0}, {2.0, 2.0}};
    Line line2{{0.0, 2.0}, {2.0, 0.0}};
    Line line3{{0.0, 0.0}, {1.0, 1.0}};
    Line line4{{0.0, 1.0}, {1.0, 2.0}};
    Line line5{{0.0, 0.0}, {0.0, 2.0}};
    Line line6{{1.0, 0.0}, {1.0, 2.0}};
};

TEST_F(IntersectionsTest, LineLineIntersectionBasic) {
    auto intersection = GetIntersectPoint(line1, line2);
    ASSERT_TRUE(intersection.has_value());
    EXPECT_NEAR(intersection->x, 1.0, 1e-10);
    EXPECT_NEAR(intersection->y, 1.0, 1e-10);
}

TEST_F(IntersectionsTest, LineLineNoIntersectionParallel) {
    auto intersection = GetIntersectPoint(line3, line4);
    EXPECT_FALSE(intersection.has_value());
}

TEST_F(IntersectionsTest, LineLineNoIntersectionVerticalParallel) {
    auto intersection = GetIntersectPoint(line5, line6);
    EXPECT_FALSE(intersection.has_value());
}

TEST_F(IntersectionsTest, LineLineIntersectionAtEndpoint) {
    Line line7{{0.0, 0.0}, {1.0, 1.0}};
    Line line8{{1.0, 1.0}, {2.0, 0.0}};

    auto intersection = GetIntersectPoint(line7, line8);
    ASSERT_TRUE(intersection.has_value());
    EXPECT_NEAR(intersection->x, 1.0, 1e-10);
    EXPECT_NEAR(intersection->y, 1.0, 1e-10);
}

TEST_F(IntersectionsTest, LineLineIntersectionHorizontalVertical) {
    Line horizontal{{0.0, 1.0}, {2.0, 1.0}};
    Line vertical{{1.0, 0.0}, {1.0, 2.0}};

    auto intersection = GetIntersectPoint(horizontal, vertical);
    ASSERT_TRUE(intersection.has_value());
    EXPECT_NEAR(intersection->x, 1.0, 1e-10);
    EXPECT_NEAR(intersection->y, 1.0, 1e-10);
}

TEST_F(IntersectionsTest, LineLineCollinearNoIntersection) {
    Line line7{{0.0, 0.0}, {1.0, 1.0}};
    Line line8{{2.0, 2.0}, {3.0, 3.0}};

    auto intersection = GetIntersectPoint(line7, line8);
    EXPECT_FALSE(intersection.has_value());
}

TEST_F(IntersectionsTest, LineLineOverlappingSegments) {
    Line line7{{0.0, 0.0}, {2.0, 2.0}};
    Line line8{{1.0, 1.0}, {3.0, 3.0}};

    auto intersection = GetIntersectPoint(line7, line8);
    // Может вернуть точку пересечения или не вернуть в зависимости от реализации
    // Проверяем что не падает
    SUCCEED();
}

class CircleIntersectionsTest : public ::testing::Test {
protected:
    Circle circle1{{0.0, 0.0}, 2.0};
    Circle circle2{{3.0, 0.0}, 2.0};
    Circle circle3{{0.0, 0.0}, 1.0};
    Circle circle4{{5.0, 0.0}, 1.0};
    Circle circle5{{0.0, 0.0}, 3.0};
    Circle circle6{{0.0, 0.0}, 3.0};  // идентичный
};

TEST_F(CircleIntersectionsTest, CircleCircleTwoIntersectionPoints) {
    auto intersection = GetIntersectPoint(circle1, circle2);
    ASSERT_TRUE(intersection.has_value());
    EXPECT_NEAR(intersection->x, 1.5, 1e-10);
    EXPECT_NEAR(intersection->y, 0.0, 1e-10);
}

TEST_F(CircleIntersectionsTest, CircleCircleNoIntersection) {
    auto intersection = GetIntersectPoint(circle3, circle4);
    EXPECT_FALSE(intersection.has_value());
}

TEST_F(CircleIntersectionsTest, CircleCircleTangent) {
    Circle circle7{{0.0, 0.0}, 2.0};
    Circle circle8{{4.0, 0.0}, 2.0};

    auto intersection = GetIntersectPoint(circle7, circle8);
    ASSERT_TRUE(intersection.has_value());
    EXPECT_NEAR(intersection->x, 2.0, 1e-10);
    EXPECT_NEAR(intersection->y, 0.0, 1e-10);
}

TEST_F(CircleIntersectionsTest, CircleCircleConcentric) {
    Circle circle7{{0.0, 0.0}, 2.0};
    Circle circle8{{0.0, 0.0}, 3.0};

    auto intersection = GetIntersectPoint(circle7, circle8);
    EXPECT_FALSE(intersection.has_value());
}

TEST_F(CircleIntersectionsTest, CircleCircleIdentical) {
    auto intersection = GetIntersectPoint(circle5, circle6);
    EXPECT_FALSE(intersection.has_value());
}

TEST_F(CircleIntersectionsTest, CircleCircleOneInsideAnother) {
    Circle circle7{{0.0, 0.0}, 5.0};
    Circle circle8{{0.0, 0.0}, 2.0};

    auto intersection = GetIntersectPoint(circle7, circle8);
    EXPECT_FALSE(intersection.has_value());
}

class UnsupportedIntersectionsTest : public ::testing::Test {
protected:
    Triangle triangle{{0.0, 0.0}, {1.0, 0.0}, {0.5, 1.0}};
    Rectangle rect{{0.0, 0.0}, 2.0, 2.0};
    Circle circle{{0.0, 0.0}, 1.0};
    RegularPolygon poly{{0.0, 0.0}, 2.0, 6};
};

TEST_F(UnsupportedIntersectionsTest, TriangleCircleThrowsException) {
    EXPECT_THROW(GetIntersectPoint(triangle, circle), std::logic_error);
}

TEST_F(UnsupportedIntersectionsTest, RectangleCircleThrowsException) {
    EXPECT_THROW(GetIntersectPoint(rect, circle), std::logic_error);
}

TEST_F(UnsupportedIntersectionsTest, TriangleRectangleThrowsException) {
    EXPECT_THROW(GetIntersectPoint(triangle, rect), std::logic_error);
}

TEST_F(UnsupportedIntersectionsTest, PolygonCircleThrowsException) {
    EXPECT_THROW(GetIntersectPoint(poly, circle), std::logic_error);
}

TEST_F(UnsupportedIntersectionsTest, LineTriangleThrowsException) {
    Line line{{0.0, 0.0}, {1.0, 1.0}};
    EXPECT_THROW(GetIntersectPoint(line, triangle), std::logic_error);
}

TEST_F(UnsupportedIntersectionsTest, LineRectangleThrowsException) {
    Line line{{0.0, 0.0}, {1.0, 1.0}};
    EXPECT_THROW(GetIntersectPoint(line, rect), std::logic_error);
}

TEST_F(IntersectionsTest, LineLineVeryCloseIntersection) {
    Line line7{{0.0, 0.0}, {1e-10, 1e-10}};
    Line line8{{0.0, 1e-10}, {1e-10, 0.0}};

    auto intersection = GetIntersectPoint(line7, line8);
    // Проверяем что не падает на очень маленьких числах
    SUCCEED();
}