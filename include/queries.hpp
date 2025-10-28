#pragma once
#include "intersections.hpp"
#include <algorithm>
#include <optional>
#include <variant>

namespace geometry::queries {

template <class... Ts>
struct Multilambda : Ts... {
    using Ts::operator()...;
};

/*
 * Класс для поиска расстояния от точки до фигуры
 *
 * Требуется организовать возможность нахождения расстояния для всех возможных фигур типа-суммы Shape
 */
struct PointToShapeDistanceVisitor {
    Point2D point;

    explicit PointToShapeDistanceVisitor(const Point2D &p) : point(p) {}

    double operator()(const Point2D &other) const { return point.DistanceTo(other); }

    double operator()(const Line &line) const {
        // Расстояние от точки до отрезка
        Point2D v = line.end - line.start;
        Point2D w = point - line.start;

        double c1 = w.Dot(v);
        if (c1 <= 0)
            return point.DistanceTo(line.start);

        double c2 = v.Dot(v);
        if (c2 <= c1)
            return point.DistanceTo(line.end);

        double b = c1 / c2;
        Point2D pb = line.start + v * b;
        return point.DistanceTo(pb);
    }

    double operator()(const Triangle &triangle) const {
        // Минимальное расстояние до любой стороны треугольника
        Line sides[3] = {{triangle.a, triangle.b}, {triangle.b, triangle.c}, {triangle.c, triangle.a}};

        double min_dist = std::numeric_limits<double>::max();
        for (const auto &side : sides) {
            min_dist = std::min(min_dist, (*this)(side));
        }
        return min_dist;
    }

    double operator()(const Rectangle &rect) const {
        // Расстояние до прямоугольника
        double dx = std::max(rect.bottom_left.x - point.x, std::max(0.0, point.x - (rect.bottom_left.x + rect.width)));
        double dy = std::max(rect.bottom_left.y - point.y, std::max(0.0, point.y - (rect.bottom_left.y + rect.height)));
        return std::sqrt(dx * dx + dy * dy);
    }

    double operator()(const RegularPolygon &poly) const {
        // Расстояние до правильного многоугольника
        Point2D center_to_point = point - poly.center_p;
        double dist_to_center = center_to_point.Length();
        return std::abs(dist_to_center - poly.radius);
    }

    double operator()(const Circle &circle) const {
        // Расстояние до окружности
        double dist_to_center = point.DistanceTo(circle.center_p);
        if (dist_to_center <= circle.radius) {
            return 0.0;  // Точка внутри или на окружности
        }
        return dist_to_center - circle.radius;  // Точка снаружи
    }

    double operator()(const Polygon &poly) const {
        // Минимальное расстояние до любой вершины многоугольника
        auto vertices = poly.Vertices();
        if (vertices.empty())
            return 0.0;

        double min_dist = point.DistanceTo(vertices[0]);
        for (size_t i = 1; i < vertices.size(); ++i) {
            min_dist = std::min(min_dist, point.DistanceTo(vertices[i]));
        }
        return min_dist;
    }
};

/*
 * Класс для поиска расстояния между двумя фигурами
 *
 * Требуется организовать возможность нахождения расстояния только для следующих комбинаций фигур:
 *    - Any    & Point
 *    - Line   & Line
 *    - Circle & Circle
 *
 * Важно: вы можете выбрать любой метод нахождения расстояния, даже если он даёт не точный результат
 *
 * Для всех остальных требуется вернуть пустое значение
 */
struct ShapeToShapeDistanceVisitor {
    std::optional<double> operator()(const Point2D &point, const auto &shape) const {
        return PointToShapeDistanceVisitor{point}(shape);
    }

    std::optional<double> operator()(const auto &shape, const Point2D &point) const {
        return PointToShapeDistanceVisitor{point}(shape);
    }

    std::optional<double> operator()(const Line &a, const Line &b) const {
        // Сначала проверяем пересечение отрезков
        auto intersection = geometry::intersections::GetIntersectPoint(a, b);
        if (intersection.has_value()) {
            return 0.0;  // Отрезки пересекаются
        }

        // Если не пересекаются, вычисляем минимальное расстояние между конечными точками
        double dist1 = PointToShapeDistanceVisitor{a.start}(b);
        double dist2 = PointToShapeDistanceVisitor{a.end}(b);
        double dist3 = PointToShapeDistanceVisitor{b.start}(a);
        double dist4 = PointToShapeDistanceVisitor{b.end}(a);

        return std::min({dist1, dist2, dist3, dist4});
    }

    std::optional<double> operator()(const Circle &a, const Circle &b) const {
        double center_dist = a.center_p.DistanceTo(b.center_p);
        return std::max(0.0, center_dist - a.radius - b.radius);
    }

    template <typename T1, typename T2>
    std::optional<double> operator()(const T1 &, const T2 &) const {
        return std::nullopt;
    }
};

/*
 * Функции-помощники
 */
inline double DistanceToPoint(const Shape &shape, const Point2D &point) {
    return std::visit(PointToShapeDistanceVisitor{point}, shape);
}

inline BoundingBox GetBoundBox(const Shape &shape) {
    return std::visit([](const auto &s) { return s.BoundBox(); }, shape);
}

inline double GetHeight(const Shape &shape) {
    return std::visit([](const auto &s) { return s.Height(); }, shape);
}

inline bool BoundingBoxesOverlap(const Shape &shape1, const Shape &shape2) {
    BoundingBox box1 = GetBoundBox(shape1);
    BoundingBox box2 = GetBoundBox(shape2);
    return box1.Overlaps(box2) > 0;
}

inline std::optional<double> DistanceBetweenShapes(const Shape &shape1, const Shape &shape2) {
    return std::visit(ShapeToShapeDistanceVisitor{}, shape1, shape2);
}

}  // namespace geometry::queries