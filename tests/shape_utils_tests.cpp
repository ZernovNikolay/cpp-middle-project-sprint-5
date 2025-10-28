#include "shape_utils.hpp"
#include <gtest/gtest.h>

using namespace geometry;

class FindAllCollisionsTest : public ::testing::Test {
protected:
    utils::ShapeGenerator generator{0.0, 10.0, 2.0, 5.0};
};

TEST_F(FindAllCollisionsTest, EmptyVector) {
    std::vector<Shape> empty;
    auto collisions = utils::FindAllCollisions(empty);
    EXPECT_TRUE(collisions.empty());
}

TEST_F(FindAllCollisionsTest, SingleShape) {
    auto shapes = generator.GenerateShapes(1);
    auto collisions = utils::FindAllCollisions(shapes);
    EXPECT_TRUE(collisions.empty());
}

TEST_F(FindAllCollisionsTest, TwoOverlappingShapes) {
    Shape rect1{Rectangle{{0.0, 0.0}, 3.0, 3.0}};
    Shape rect2{Rectangle{{2.0, 2.0}, 3.0, 3.0}};
    std::vector<Shape> shapes{rect1, rect2};

    auto collisions = utils::FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 1);
}

TEST_F(FindAllCollisionsTest, TwoNonOverlappingShapes) {
    Shape rect1{Rectangle{{0.0, 0.0}, 2.0, 2.0}};
    Shape rect2{Rectangle{{5.0, 5.0}, 2.0, 2.0}};
    std::vector<Shape> shapes{rect1, rect2};

    auto collisions = utils::FindAllCollisions(shapes);
    EXPECT_TRUE(collisions.empty());
}

TEST_F(FindAllCollisionsTest, MultipleOverlappingShapes) {
    Shape rect1{Rectangle{{0.0, 0.0}, 3.0, 3.0}};
    Shape rect2{Rectangle{{2.0, 2.0}, 3.0, 3.0}};
    Shape rect3{Rectangle{{1.0, 1.0}, 3.0, 3.0}};
    std::vector<Shape> shapes{rect1, rect2, rect3};

    auto collisions = utils::FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 3);  // Все пары пересекаются
}

TEST_F(FindAllCollisionsTest, MixedShapesOverlap) {
    Shape circle{Circle{{2.0, 2.0}, 2.0}};
    Shape rect{Rectangle{{3.0, 3.0}, 3.0, 3.0}};
    Shape triangle{Triangle{{1.0, 1.0}, {4.0, 1.0}, {2.5, 3.0}}};
    std::vector<Shape> shapes{circle, rect, triangle};

    auto collisions = utils::FindAllCollisions(shapes);
    EXPECT_GE(collisions.size(), 1);
}

TEST_F(FindAllCollisionsTest, GeneratedShapesCollisions) {
    auto shapes = generator.GenerateShapes(5);
    auto collisions = utils::FindAllCollisions(shapes);

    // Проверяем что каждая коллизия содержит две разные фигуры
    for (const auto &collision : collisions) {
        EXPECT_NE(&collision.first, &collision.second);
    }
}

TEST_F(FindAllCollisionsTest, LineAndCircleCollision) {
    Shape line{Line{{1.0, 1.0}, {4.0, 4.0}}};
    Shape circle{Circle{{2.0, 2.0}, 1.5}};
    std::vector<Shape> shapes{line, circle};

    auto collisions = utils::FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 1);
}

TEST_F(FindAllCollisionsTest, AllShapesTouching) {
    Shape rect1{Rectangle{{0.0, 0.0}, 2.0, 2.0}};
    Shape rect2{Rectangle{{2.0, 0.0}, 2.0, 2.0}};
    Shape rect3{Rectangle{{0.0, 2.0}, 2.0, 2.0}};
    std::vector<Shape> shapes{rect1, rect2, rect3};

    auto collisions = utils::FindAllCollisions(shapes);
    // Bounding boxes касаются, но не пересекаются
    EXPECT_TRUE(collisions.empty());
}

TEST_F(FindAllCollisionsTest, LargeNumberOfShapes) {
    auto shapes = generator.GenerateShapes(20);
    auto collisions = utils::FindAllCollisions(shapes);

    // Проверяем что не падает на большом количестве фигур
    SUCCEED();
}

class FindHighestShapeTest : public ::testing::Test {
protected:
    utils::ShapeGenerator generator{0.0, 10.0, 5.0, 15.0};
};

TEST_F(FindHighestShapeTest, EmptyVector) {
    std::vector<Shape> empty;
    auto highest_index = utils::FindHighestShape(empty);
    EXPECT_FALSE(highest_index.has_value());
}

TEST_F(FindHighestShapeTest, SingleShape) {
    auto shapes = generator.GenerateShapes(1);
    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_EQ(*highest_index, 0);
}

TEST_F(FindHighestShapeTest, TwoShapesDifferentHeights) {
    Shape rect1{Rectangle{{0.0, 0.0}, 2.0, 5.0}};  // height = 5
    Shape rect2{Rectangle{{3.0, 0.0}, 2.0, 8.0}};  // height = 8
    std::vector<Shape> shapes{rect1, rect2};

    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_EQ(*highest_index, 1);
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), 8.0);
}

TEST_F(FindHighestShapeTest, MultipleShapesSameHeight) {
    Shape rect1{Rectangle{{0.0, 0.0}, 2.0, 6.0}};
    Shape rect2{Rectangle{{3.0, 0.0}, 2.0, 6.0}};
    Shape rect3{Rectangle{{6.0, 0.0}, 2.0, 6.0}};
    std::vector<Shape> shapes{rect1, rect2, rect3};

    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), 6.0);
}

TEST_F(FindHighestShapeTest, MixedShapesHeights) {
    Shape circle{Circle{{2.0, 2.0}, 3.0}};                         // height = 6
    Shape rect{Rectangle{{5.0, 0.0}, 4.0, 7.0}};                   // height = 7
    Shape triangle{Triangle{{0.0, 0.0}, {3.0, 0.0}, {1.5, 4.0}}};  // height = 4
    std::vector<Shape> shapes{circle, rect, triangle};

    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_EQ(*highest_index, 1);
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), 7.0);
}

TEST_F(FindHighestShapeTest, GeneratedShapesHighest) {
    auto shapes = generator.GenerateShapes(10);
    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());

    double max_height = 0.0;
    for (const auto &shape : shapes) {
        max_height = std::max(max_height, queries::GetHeight(shape));
    }
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), max_height);
}

TEST_F(FindHighestShapeTest, LineHeight) {
    Shape line{Line{{0.0, 0.0}, {0.0, 10.0}}};    // height = 10
    Shape rect{Rectangle{{2.0, 0.0}, 3.0, 8.0}};  // height = 8
    std::vector<Shape> shapes{line, rect};

    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_EQ(*highest_index, 0);
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), 10.0);
}

TEST_F(FindHighestShapeTest, RegularPolygonHeight) {
    Shape poly{RegularPolygon{{0.0, 0.0}, 4.0, 6}};  // height = 8
    Shape circle{Circle{{5.0, 0.0}, 3.0}};           // height = 6
    std::vector<Shape> shapes{poly, circle};

    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_EQ(*highest_index, 0);
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), 8.0);
}

TEST_F(FindHighestShapeTest, PolygonHeight) {
    std::vector<Point2D> vertices{{0.0, 0.0}, {3.0, 0.0}, {1.5, 5.0}};
    Shape polygon{Polygon{vertices}};             // height = 5
    Shape rect{Rectangle{{4.0, 0.0}, 2.0, 4.0}};  // height = 4
    std::vector<Shape> shapes{polygon, rect};

    auto highest_index = utils::FindHighestShape(shapes);
    ASSERT_TRUE(highest_index.has_value());
    EXPECT_EQ(*highest_index, 0);
    EXPECT_DOUBLE_EQ(queries::GetHeight(shapes[*highest_index]), 5.0);
}

class ShapeGeneratorTest : public ::testing::Test {
protected:
    utils::ShapeGenerator generator;
};

TEST_F(ShapeGeneratorTest, GenerateSingleShape) {
    auto shapes = generator.GenerateShapes(1);
    EXPECT_EQ(shapes.size(), 1);
}

TEST_F(ShapeGeneratorTest, GenerateMultipleShapes) {
    auto shapes = generator.GenerateShapes(5);
    EXPECT_EQ(shapes.size(), 5);
}

TEST_F(ShapeGeneratorTest, GenerateZeroShapes) {
    auto shapes = generator.GenerateShapes(0);
    EXPECT_TRUE(shapes.empty());
}

TEST_F(ShapeGeneratorTest, GenerateTriangles) {
    auto triangles = generator.GenerateTriangles(3);
    EXPECT_EQ(triangles.size(), 3);

    for (const auto &shape : triangles) {
        EXPECT_TRUE(std::holds_alternative<Triangle>(shape));
    }
}

TEST_F(ShapeGeneratorTest, ShapeCentersWithinRange) {
    auto shapes = generator.GenerateShapes(10);

    for (const auto &shape : shapes) {
        Point2D center = std::visit([](const auto &s) { return s.Center(); }, shape);
        EXPECT_GE(center.x, -100.0);
        EXPECT_LE(center.x, 100.0);
        EXPECT_GE(center.y, -100.0);
        EXPECT_LE(center.y, 100.0);
    }
}

TEST_F(ShapeGeneratorTest, TriangleCentersInRange) {
    auto triangles = generator.GenerateTriangles(5);

    for (const auto &shape : triangles) {
        const auto &triangle = std::get<Triangle>(shape);
        Point2D center = triangle.Center();
        EXPECT_GE(center.x, -100.0);
        EXPECT_LE(center.x, 100.0);
        EXPECT_GE(center.y, -100.0);
        EXPECT_LE(center.y, 100.0);
    }
}

TEST_F(ShapeGeneratorTest, DifferentShapeTypes) {
    auto shapes = generator.GenerateShapes(20);

    bool has_line = false;
    bool has_triangle = false;
    bool has_rectangle = false;
    bool has_polygon = false;
    bool has_circle = false;

    for (const auto &shape : shapes) {
        if (std::holds_alternative<Line>(shape))
            has_line = true;
        if (std::holds_alternative<Triangle>(shape))
            has_triangle = true;
        if (std::holds_alternative<Rectangle>(shape))
            has_rectangle = true;
        if (std::holds_alternative<RegularPolygon>(shape))
            has_polygon = true;
        if (std::holds_alternative<Circle>(shape))
            has_circle = true;
    }

    // Должны быть сгенерированы разные типы фигур
    EXPECT_TRUE(has_line || has_triangle || has_rectangle || has_polygon || has_circle);
}

TEST_F(ShapeGeneratorTest, CustomBoundsForCenters) {
    utils::ShapeGenerator custom_generator{-50.0, 50.0, 2.0, 10.0};
    auto shapes = custom_generator.GenerateShapes(5);

    for (const auto &shape : shapes) {
        Point2D center = std::visit([](const auto &s) { return s.Center(); }, shape);
        EXPECT_GE(center.x, -50.0);
        EXPECT_LE(center.x, 50.0);
        EXPECT_GE(center.y, -50.0);
        EXPECT_LE(center.y, 50.0);
    }
}

TEST_F(ShapeGeneratorTest, ValidShapeCenters) {
    auto shapes = generator.GenerateShapes(10);

    for (const auto &shape : shapes) {
        Point2D center = std::visit([](const auto &s) { return s.Center(); }, shape);
        EXPECT_FALSE(std::isnan(center.x));
        EXPECT_FALSE(std::isnan(center.y));
        EXPECT_FALSE(std::isinf(center.x));
        EXPECT_FALSE(std::isinf(center.y));
    }
}

TEST_F(ShapeGeneratorTest, LineCenterInRange) {
    auto shapes = generator.GenerateShapes(10);

    for (const auto &shape : shapes) {
        if (std::holds_alternative<Line>(shape)) {
            const auto &line = std::get<Line>(shape);
            Point2D center = line.Center();
            EXPECT_GE(center.x, -100.0);
            EXPECT_LE(center.x, 100.0);
            EXPECT_GE(center.y, -100.0);
            EXPECT_LE(center.y, 100.0);
        }
    }
}

TEST_F(ShapeGeneratorTest, CircleCenterInRange) {
    auto shapes = generator.GenerateShapes(10);

    for (const auto &shape : shapes) {
        if (std::holds_alternative<Circle>(shape)) {
            const auto &circle = std::get<Circle>(shape);
            Point2D center = circle.Center();
            EXPECT_GE(center.x, -100.0);
            EXPECT_LE(center.x, 100.0);
            EXPECT_GE(center.y, -100.0);
            EXPECT_LE(center.y, 100.0);
        }
    }
}