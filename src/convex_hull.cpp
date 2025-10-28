#include "convex_hull.hpp"
#include <algorithm>

namespace geometry::convex_hull {

double CrossProduct(Point2D p1, Point2D middle, Point2D p2) {
    auto new_p1 = p1 - middle;
    auto new_p2 = p2 - middle;
    return new_p1.Cross(new_p2);
}

GeometryResult<std::vector<Point2D>> GrahamScan(const std::vector<Point2D> &points) {
    if (points.size() < 3) {
        return std::unexpected{GeometryError::Unsupported};
    }

    // Шаг 1: Найти самую нижнюю-левую точку
    auto p0_it = std::ranges::min_element(
        points, [](const Point2D &a, const Point2D &b) { return std::tie(a.y, a.x) < std::tie(b.y, b.x); });
    Point2D p0 = *p0_it;

    // Шаг 2: Сортировка по полярному углу
    auto sorted = points | std::views::filter([&](const Point2D &p) { return !(p.x == p0.x && p.y == p0.y); }) |
                  std::ranges::to<std::vector>();

    std::ranges::sort(sorted, [&p0](const Point2D &a, const Point2D &b) {
        double cross = CrossProduct(a, p0, b);
        return std::abs(cross) < 1e-12 ? p0.DistanceTo(a) < p0.DistanceTo(b) : cross > 0;
    });

    // Шаг 3: Удалить дубликаты коллинеарных точек
    auto unique = sorted | std::views::chunk_by([&p0](const Point2D &a, const Point2D &b) {
                      return std::abs(CrossProduct(a, p0, b)) < 1e-12;
                  }) |
                  std::views::transform([&p0](auto chunk) {
                      return *std::ranges::max_element(chunk, [&p0](const Point2D &a, const Point2D &b) {
                          return p0.DistanceTo(a) < p0.DistanceTo(b);
                      });
                  }) |
                  std::ranges::to<std::vector>();

    // Шаг 4: Добавить начальную точку
    unique.insert(unique.begin(), p0);

    // Шаг 5: Построить оболочку через встроенный стек
    StackForGrahamScan stack;
    stack.Push(unique[0]);
    stack.Push(unique[1]);

    for (size_t i = 2; i < unique.size(); ++i) {
        while (stack.Size() >= 2) {
            Point2D top = stack.Top();
            Point2D next_top = stack.NextToTop();

            double cross = CrossProduct(next_top, top, unique[i]);
            if (cross >= 0) {
                stack.Pop();
            } else {
                break;
            }
        }
        stack.Push(unique[i]);
    }

    auto result = std::move(stack).Extract();

    // Шаг 6: Проверка минимального размера на случай когда все точки лежат на одной прямой
    if (result.size() < 3) {
        return std::unexpected{GeometryError::Unsupported};
    }

    return result;
}

}  // namespace geometry::convex_hull