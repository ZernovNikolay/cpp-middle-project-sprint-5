#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <print>
#include <ranges>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const Shape &shape, const std::vector<Shape> &others) {
    std::println("\n=== Intersections ===");

    /*
     * Используйте ranges чтобы оставить только фигуры,
     * поддерживающие возможность находить пересечения между собой
     *
     * Затем примените монадический интерфейс для обработки результатов:
     *     - Пересечение найдено в точке A между фигурами B и C
     *     - Фигуры B и C не пересекаются
     */

    auto supported_shapes = others | views::filter([&shape](const Shape &other) {
                                try {
                                    geometry::intersections::GetIntersectPoint(shape, other);
                                    return true;
                                } catch (const std::logic_error &) {
                                    return false;
                                }
                            });

    for (const auto &other : supported_shapes) {
        geometry::intersections::GetIntersectPoint(shape, other)
            .and_then([&](const Point2D &point) {
                std::println("Пересечение найдено в точке {} между фигурами", point);
                return std::optional<Point2D>{};
            })
            .or_else([&] {
                std::println("Фигуры не пересекаются");
                return std::optional<Point2D>{};
            });
    }
}

void PrintDistancesFromPointToShapes(Point2D p, const std::vector<Shape> &shapes) {
    std::println("\n=== Distance from Point Test ===");
    std::println("Testing point: {} ", p);

    /*
     * Используйте ranges чтобы выбрать любые 5 фигур из списка.
     * Затем найдите расстояния от заданной точки до всех выбранных фигур.
     * Выведите результат в формате "Расстояние от точки P до фигуры S равно D"
     */

    auto selected_shapes = shapes | views::take(5) | views::transform([&p](const Shape &shape) {
                               double distance = geometry::queries::DistanceToPoint(shape, p);
                               return std::make_pair(shape, distance);
                           });

    for (const auto &[shape, distance] : selected_shapes) {
        std::println("Расстояние от точки {} до фигуры равно {:.2f}", p, distance);
    }
}

void PerformShapeAnalysis(const std::vector<Shape> &shapes) {
    std::println("\n=== Shape Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Найти все пересечения между фигурами используя метод Bounding Box
     *     - Найти самую высокую фигуру (чья высота наибольшая)
     *     - Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
     */

    // Найти все пересечения между фигурами используя метод Bounding Box
    auto collisions = utils::FindAllCollisions(shapes);
    std::println("Найдено пересечений (Bounding Box): {}", collisions.size());

    // Найти самую высокую фигуру
    auto highest_index = utils::FindHighestShape(shapes);
    if (highest_index) {
        std::println("Самая высокая фигура имеет индекс: {}", *highest_index);
    }

    // Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
    if (shapes.size() >= 2) {
        auto distances_view = shapes | views::take(2) | views::transform([](const Shape &shape) { return shape; });

        std::vector<Shape> first_two(shapes.begin(), shapes.begin() + 2);
        auto distance = queries::DistanceBetweenShapes(first_two[0], first_two[1]);

        distance
            .and_then([](double dist) {
                std::println("Расстояние между двумя фигурами: {:.2f}", dist);
                return std::optional<double>{};
            })
            .or_else([] {
                std::println("Расстояние между данными фигурами не поддерживается");
                return std::optional<double>{};
            });
    }
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Вывести 3 любые фигуры, которые находятся выше 50.0
     *     - Вывести фигуры с наименьшей и с наибольшей высотами
     */

    auto high_shapes =
        shapes | views::filter([](const Shape &shape) { return queries::GetHeight(shape) > 50.0; }) | views::take(3);

    std::println("3 фигуры выше 50.0:");
    std::ranges::for_each(high_shapes,
                          [](const Shape &shape) { std::println("  Высота: {:.2f}", queries::GetHeight(shape)); });

    // Вывести фигуры с наименьшей и с наибольшей высотами
    if (!shapes.empty()) {
        auto min_shape =
            std::ranges::min_element(shapes, {}, [](const Shape &shape) { return queries::GetHeight(shape); });
        auto max_shape =
            std::ranges::max_element(shapes, {}, [](const Shape &shape) { return queries::GetHeight(shape); });

        std::println("Фигура с наименьшей высотой: {:.2f}", queries::GetHeight(*min_shape));
        std::println("Фигура с наибольшей высотой: {:.2f}", queries::GetHeight(*max_shape));
    }
}

int main() {
    utils::ShapeGenerator generator(-50.0, 50.0, 5.0, 25.0);

    //
    // После реализации всех фигур, замените GenerateTriangles на GenerateShapes
    //
    std::vector<Shape> shapes = generator.GenerateTriangles(15);

    std::println("Generated {} random shapes", shapes.size());

    // Выведите индекс каждой фигуры и её высоту

    for (size_t i = 0; i < shapes.size(); ++i) {
        std::println("Фигура {}: высота = {:.2f}", i, queries::GetHeight(shapes[i]));
    }

    //
    // Вызываем разработанные функции
    //
    PrintAllIntersections(shapes[0], shapes);

    PrintDistancesFromPointToShapes(Point2D{10.0, 10.0}, shapes);

    PerformShapeAnalysis(shapes);

    PerformExtraShapeAnalysis(shapes);

    //
    // Рисуем все фигуры
    //
    // Важно: после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 2ой график
    //
    geometry::visualization::Draw(shapes);

    //
    // Формируем список из вершин всех фигур
    //
    std::vector<Point2D> points;
    for (const auto &shape : shapes) {
        std::visit(
            [&points](const auto &s) {
                auto vertices = s.Vertices();
                points.insert(points.end(), vertices.begin(), vertices.end());
            },
            shape);
    }

    //
    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    //

    auto convex_hull_result = convex_hull::GrahamScan(points);
    if (convex_hull_result) {
        Polygon convex_hull_poly(*convex_hull_result);
        shapes.push_back(convex_hull_poly);

        // Рисуем все фигуры
        geometry::visualization::Draw(shapes);
    }

    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        //
        // Используйте список точек points или свой, чтобы
        // выполнить алгоритм триангуляции Делоне алгоритмом Боуэра-Ватсона

        auto triangulation_result = triangulation::DelaunayTriangulation(points);

        // После успешного завершения алгоритма - выведите результат для проверки
        // используя geometry::visualization::Draw
        //

        if (triangulation_result) {
            std::println("Триангуляция Делоне успешна, создано {} треугольников", triangulation_result->size());

            // Конвертируем треугольники в фигуры для отрисовки
            std::vector<Shape> triangle_shapes;
            for (const auto &triangle : *triangulation_result) {
                triangle_shapes.push_back(Triangle{triangle.a, triangle.b, triangle.c});
            }
            geometry::visualization::Draw(triangle_shapes);
        } else {
            std::println("Триангуляция Делоне не удалась");
        }
    }
    return 0;
}