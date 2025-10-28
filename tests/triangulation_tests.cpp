#include "triangulation.hpp"
#include <gtest/gtest.h>
#include <random>

using namespace geometry;

class DelaunayTriangulationTest : public ::testing::Test {
protected:
    std::vector<Point2D> points;
};

TEST_F(DelaunayTriangulationTest, EmptyPoints) {
    auto result = triangulation::DelaunayTriangulation(points);
    EXPECT_FALSE(result.has_value());
}

TEST_F(DelaunayTriangulationTest, SinglePoint) {
    points = {{1.0, 1.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    EXPECT_FALSE(result.has_value());
}

TEST_F(DelaunayTriangulationTest, TwoPoints) {
    points = {{0.0, 0.0}, {1.0, 1.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    EXPECT_FALSE(result.has_value());
}

TEST_F(DelaunayTriangulationTest, ThreePointsTriangle) {
    points = {{0.0, 0.0}, {3.0, 0.0}, {1.5, 2.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 1);  // Один треугольник
}

TEST_F(DelaunayTriangulationTest, FourPointsSquare) {
    points = {{0.0, 0.0}, {2.0, 0.0}, {2.0, 2.0}, {0.0, 2.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    // Квадрат может быть разбит на 2 треугольника
    EXPECT_EQ(result->size(), 2);
}

TEST_F(DelaunayTriangulationTest, FivePointsPentagon) {
    points = {{0.0, 0.0}, {2.0, 0.0}, {3.0, 1.0}, {1.5, 2.0}, {-1.0, 1.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    // Для 5 точек должно быть 3 треугольника (n-2 для выпуклой оболочки)
    EXPECT_EQ(result->size(), 3);
}

TEST_F(DelaunayTriangulationTest, CollinearPoints) {
    points = {{0.0, 0.0}, {1.0, 1.0}, {2.0, 2.0}, {3.0, 3.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    // Коллинеарные точки не могут образовать треугольники
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 0);
}

TEST_F(DelaunayTriangulationTest, PointsWithDuplicates) {
    points = {{0.0, 0.0}, {1.0, 1.0}, {1.0, 1.0}, {2.0, 0.0}, {0.0, 2.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    // Дубликаты должны быть обработаны
    ASSERT_TRUE(result.has_value());
    EXPECT_LE(result->size(), 3);  // Максимум 3 треугольника для 4 уникальных точек
}

TEST_F(DelaunayTriangulationTest, RegularGridPoints) {
    // Создаем регулярную сетку 3x3
    for (double x = 0.0; x <= 2.0; x += 1.0) {
        for (double y = 0.0; y <= 2.0; y += 1.0) {
            points.emplace_back(x, y);
        }
    }
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    // Для 9 точек в сетке должно быть несколько треугольников
    EXPECT_GE(result->size(), 8);
}

TEST_F(DelaunayTriangulationTest, LargeNumberOfPoints) {
    // Генерируем 50 случайных точек
    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(0.0, 10.0);

    for (int i = 0; i < 50; ++i) {
        points.emplace_back(dist(gen), dist(gen));
    }

    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());

    // Проверяем базовые свойства триангуляции Делоне
    EXPECT_GE(result->size(), 10);

    // Проверяем что все треугольники корректны
    for (const auto &triangle : *result) {
        // Площадь треугольника должна быть положительной
        double area = std::abs((triangle.b - triangle.a).Cross(triangle.c - triangle.a)) / 2.0;
        EXPECT_GT(area, 1e-10);

        // Все вершины должны быть различны
        EXPECT_NE(triangle.a, triangle.b);
        EXPECT_NE(triangle.b, triangle.c);
        EXPECT_NE(triangle.c, triangle.a);
    }
}

TEST_F(DelaunayTriangulationTest, CirclePoints) {
    // Точки на окружности
    const int n = 12;
    const double radius = 5.0;
    for (int i = 0; i < n; ++i) {
        double angle = 2 * M_PI * i / n;
        points.emplace_back(radius * std::cos(angle), radius * std::sin(angle));
    }

    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());

    // Для точек на окружности триангуляция должна покрыть весь круг
    EXPECT_EQ(result->size(), n - 2);  // Для выпуклого n-угольника n-2 треугольника
}

TEST_F(DelaunayTriangulationTest, PointsWithNegativeCoordinates) {
    points = {{-2.0, -1.0}, {1.0, -2.0}, {3.0, 0.0}, {2.0, 2.0}, {-1.0, 1.0}, {-3.0, 0.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_GE(result->size(), 4);
}

TEST_F(DelaunayTriangulationTest, DegenerateCaseThreeCollinearOneOutlier) {
    points = {{0.0, 0.0}, {1.0, 0.0}, {2.0, 0.0}, {1.0, 1.0}};
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    // Должно быть 2 треугольника, образующих четырехугольник
    EXPECT_EQ(result->size(), 2);
}

TEST_F(DelaunayTriangulationTest, AllPointsOnConvexHull) {
    points = {{0.0, 0.0}, {3.0, 0.0}, {3.0, 3.0}, {0.0, 3.0}, {1.5, 1.5}};
    auto result = triangulation::DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    // Все точки на выпуклой оболочке или внутри
    EXPECT_GE(result->size(), 3);
}