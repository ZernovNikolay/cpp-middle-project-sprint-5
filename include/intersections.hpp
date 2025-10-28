#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>

namespace geometry::intersections {

/*
 * Класс для поиска пересечений между двумя фигурами
 *
 * Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
 *    - Line   & Line
 *    - Circle & Circle
 *
 * Для всех остальных требуется вернуть std::nullopt
 */
class IntersectionVisitor {
public:
    std::optional<Point2D> operator()(const Line &a, const Line &b) {
        // Проверка пересечения двух отрезков
        Point2D p1 = a.start, p2 = a.end;
        Point2D p3 = b.start, p4 = b.end;

        double denom = (p4.y - p3.y) * (p2.x - p1.x) - (p4.x - p3.x) * (p2.y - p1.y);
        if (std::abs(denom) < 1e-12)
            return std::nullopt;  // Параллельны или совпадают

        double ua = ((p4.x - p3.x) * (p1.y - p3.y) - (p4.y - p3.y) * (p1.x - p3.x)) / denom;
        double ub = ((p2.x - p1.x) * (p1.y - p3.y) - (p2.y - p1.y) * (p1.x - p3.x)) / denom;

        if (ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1) {
            return p1 + (p2 - p1) * ua;
        }
        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Circle &a, const Circle &b) {
        // Проверка пересечения двух окружностей
        Point2D d = b.center_p - a.center_p;
        double dist = d.Length();

        if (dist > a.radius + b.radius || dist < std::abs(a.radius - b.radius)) {
            return std::nullopt;  // Не пересекаются
        }

        if (dist < 1e-12 && std::abs(a.radius - b.radius) < 1e-12) {
            return std::nullopt;  // Совпадают
        }

        double a_val = (a.radius * a.radius - b.radius * b.radius + dist * dist) / (2 * dist);
        Point2D p = a.center_p + d.Normalize() * a_val;

        return p;  // Возвращаем одну точку пересечения (для касания)
    }

    template <typename T1, typename T2>
    std::optional<Point2D> operator()(const T1 &, const T2 &) {
        throw std::logic_error("Intersection not supported for these shapes");
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}

}  // namespace geometry::intersections