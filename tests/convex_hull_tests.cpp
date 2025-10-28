#include "convex_hull.hpp"
#include <gtest/gtest.h>

using namespace geometry;

class GrahamScanTest : public ::testing::Test {
protected:
    std::vector<Point2D> points;
};

TEST_F(GrahamScanTest, EmptyPoints) {
    auto result = convex_hull::GrahamScan(points);
    EXPECT_FALSE(result.has_value());
}

TEST_F(GrahamScanTest, SinglePoint) {
    points = {{1.0, 1.0}};
    auto result = convex_hull::GrahamScan(points);
    EXPECT_FALSE(result.has_value());
}

TEST_F(GrahamScanTest, TwoPoints) {
    points = {{0.0, 0.0}, {1.0, 1.0}};
    auto result = convex_hull::GrahamScan(points);
    EXPECT_FALSE(result.has_value());
}

TEST_F(GrahamScanTest, ThreePointsTriangle) {
    points = {{0.0, 0.0}, {3.0, 0.0}, {1.5, 2.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 3);
}

TEST_F(GrahamScanTest, FourPointsSquare) {
    points = {{0.0, 0.0}, {2.0, 0.0}, {2.0, 2.0}, {0.0, 2.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 4);
}

TEST_F(GrahamScanTest, PointsWithDuplicates) {
    points = {{0.0, 0.0}, {1.0, 1.0}, {1.0, 1.0}, {2.0, 0.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    // Дубликаты должны быть удалены
    EXPECT_LE(result->size(), 3);
}

TEST_F(GrahamScanTest, CollinearPoints) {
    points = {{0.0, 0.0}, {1.0, 1.0}, {2.0, 2.0}, {3.0, 3.0}};
    auto result = convex_hull::GrahamScan(points);
    // Все точки коллинеарны - выпуклая оболочка не может быть построена
    EXPECT_FALSE(result.has_value());
}

TEST_F(GrahamScanTest, PointsInLineWithOneOutlier) {
    points = {{0.0, 0.0}, {1.0, 0.0}, {2.0, 0.0}, {1.0, 1.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    // Выпуклая оболочка должна содержать крайние точки и выброс
    EXPECT_EQ(result->size(), 3);
}

TEST_F(GrahamScanTest, ComplexPolygon) {
    points = {{0.0, 0.0}, {2.0, 0.0}, {3.0, 1.0}, {2.0, 2.0}, {0.0, 2.0}, {-1.0, 1.0}, {1.0, 1.0}};  // Внутренняя точка
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    // Внутренние точки должны быть исключены
    EXPECT_EQ(result->size(), 6);
}

TEST_F(GrahamScanTest, AllPointsOnHull) {
    points = {{0.0, 0.0}, {3.0, 0.0}, {3.0, 3.0}, {0.0, 3.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 4);
}

TEST_F(GrahamScanTest, PointsWithNegativeCoordinates) {
    points = {{-2.0, -1.0}, {1.0, -2.0}, {3.0, 0.0}, {2.0, 2.0}, {-1.0, 1.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_GE(result->size(), 3);
}

TEST_F(GrahamScanTest, ManyPointsRandomOrder) {
    points = {{3.0, 2.0}, {0.0, 0.0}, {1.0, 4.0}, {2.0, 1.0}, {4.0, 3.0}, {1.0, 1.0}, {3.0, 0.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    // Проверяем что результат - выпуклая оболочка
    EXPECT_GE(result->size(), 3);
}

TEST_F(GrahamScanTest, VerticalLinePoints) {
    points = {{1.0, 0.0}, {1.0, 1.0}, {1.0, 2.0}, {1.0, 3.0}};
    auto result = convex_hull::GrahamScan(points);
    EXPECT_FALSE(result.has_value());  // Все точки коллинеарны
}

TEST_F(GrahamScanTest, TwentyPointsStarShape) {
    points = {{0.0, 5.0},                                                           // верх
              {1.0, 1.0},   {2.0, 2.0},   {3.0, 1.0},   {4.0, 1.0},   {5.0, 0.0},   // право
              {4.0, -1.0},  {3.0, -1.0},  {2.0, -2.0},  {1.0, -1.0},  {0.0, -5.0},  // низ
              {-1.0, -1.0}, {-2.0, -2.0}, {-3.0, -1.0}, {-4.0, -1.0}, {-5.0, 0.0},  // лево
              {-4.0, 1.0},  {-3.0, 1.0},  {-2.0, 2.0},  {-1.0, 1.0}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());

    // Звездообразная форма - выпуклая оболочка должна содержать только крайние точки
    EXPECT_EQ(result->size(), 4);  // 5 вершин звезды

    // Проверяем что все точки выпуклой оболочки - это крайние точки звезды
    std::vector<Point2D> expected_hull = {{-5.0, 0.0}, {0.0, -5.0}, {5.0, 0.0}, {0.0, 5.0}};
    for (const auto &point : expected_hull) {
        EXPECT_NE(std::find(result->begin(), result->end(), point), result->end());
    }
}

TEST_F(GrahamScanTest, TwentyPointsGridWithInternal) {
    points = {// Внешний квадрат (выпуклая оболочка)
              {0.0, 0.0},
              {5.0, 0.0},
              {5.0, 5.0},
              {0.0, 5.0},

              // Внутренние точки сетки (должны быть исключены из выпуклой оболочки)
              {1.0, 1.0},
              {2.0, 1.0},
              {3.0, 1.0},
              {4.0, 1.0},
              {1.0, 2.0},
              {2.0, 2.0},
              {3.0, 2.0},
              {4.0, 2.0},
              {1.0, 3.0},
              {2.0, 3.0},
              {3.0, 3.0},
              {4.0, 3.0},
              {1.0, 4.0},
              {2.0, 4.0},
              {3.0, 4.0},
              {4.0, 4.0},

              // Добавляем еще две угловые точки для полноты
              {2.5, 2.5},
              {3.5, 3.5}};
    auto result = convex_hull::GrahamScan(points);
    ASSERT_TRUE(result.has_value());

    // Выпуклая оболочка должна содержать только 4 угловые точки квадрата
    EXPECT_EQ(result->size(), 4);

    // Проверяем что в выпуклой оболочке только угловые точки
    std::vector<Point2D> expected_corners = {{0.0, 0.0}, {5.0, 0.0}, {5.0, 5.0}, {0.0, 5.0}};
    for (const auto &corner : expected_corners) {
        EXPECT_NE(std::find(result->begin(), result->end(), corner), result->end());
    }

    // Проверяем что внутренние точки не попали в выпуклую оболочку
    std::vector<Point2D> internal_points = {{1.0, 1.0}, {2.5, 2.5}, {4.0, 4.0}};
    for (const auto &internal : internal_points) {
        EXPECT_EQ(std::find(result->begin(), result->end(), internal), result->end());
    }
}