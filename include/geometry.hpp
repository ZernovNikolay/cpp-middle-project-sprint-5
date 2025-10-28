#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <expected>
#include <format>
#include <numbers>
#include <optional>
#include <print>
#include <ranges>
#include <variant>
#include <vector>

namespace geometry {

/*
 * Добавьте к методам класса Point2D и Lines2DDyn все необходимые аттрибуты и спецификаторы
 * Важно: Возвращаемый тип и принимаемые аргументы менять не нужно
 */
struct Point2D {
    double x, y;

    constexpr Point2D() : x(0), y(0) {}
    constexpr Point2D(double x, double y) : x(x), y(y) {}

    // Comparison
    [[nodiscard]] bool operator<(const Point2D &other) const { return x < other.x && y < other.y; }
    [[nodiscard]] bool operator==(const Point2D &other) const { return x == other.x && y == other.y; }

    // Binary math operators
    [[nodiscard]] Point2D operator+(const Point2D &other) const { return {x + other.x, y + other.y}; }
    [[nodiscard]] Point2D operator-(const Point2D &other) const { return {x - other.x, y - other.y}; }
    [[nodiscard]] Point2D operator*(double value) const { return {x * value, y * value}; }
    [[nodiscard]] Point2D operator/(double value) const { return {x / value, y / value}; }

    // Binary geometry operations
    [[nodiscard]] double Dot(const Point2D &other) const { return x * other.x + y * other.y; }
    [[nodiscard]] double Cross(const Point2D &other) const { return x * other.y - y * other.x; }
    [[nodiscard]] double Length() const { return std::sqrt(x * x + y * y); }
    [[nodiscard]] double DistanceTo(const Point2D &other) const { return (*this - other).Length(); }

    [[nodiscard]] Point2D Normalize() const {
        const double len = Length();
        return len > 0 ? Point2D{x / len, y / len} : Point2D{0, 0};
    }
};

template <size_t N>
struct Lines2D {
    std::array<double, N> x;
    std::array<double, N> y;
};

struct Lines2DDyn {
    std::vector<double> x;
    std::vector<double> y;

    void Reserve(size_t n) {
        x.reserve(n);
        y.reserve(n);
    }
    void PushBack(Point2D p) {
        x.push_back(p.x);
        y.push_back(p.y);
    }
    void PushBack(double px, double py) {
        x.push_back(px);
        y.push_back(py);
    }
    [[nodiscard]] Point2D Front() const { return {x.front(), y.front()}; }
};

struct BoundingBox {
    double min_x, min_y, max_x, max_y;

    /* ваш код здесь */

    [[nodiscard]] double Overlaps(const BoundingBox &other) const {
        // Площадь пересечения двух bounding box
        double overlap_x = std::max(0.0, std::min(max_x, other.max_x) - std::max(min_x, other.min_x));
        double overlap_y = std::max(0.0, std::min(max_y, other.max_y) - std::max(min_y, other.min_y));
        return overlap_x * overlap_y;
    }

    [[nodiscard]] double Width() const { return max_x - min_x; }

    [[nodiscard]] double Height() const { return max_y - min_y; }

    [[nodiscard]] double Center() const { return (min_x + max_x + min_y + max_y) / 4.0; }
};

struct Line {
    Point2D start, end;

    /* ваш код здесь */

    [[nodiscard]] double Length() const { return start.DistanceTo(end); }

    [[nodiscard]] Point2D Direction() const { return (end - start).Normalize(); }

    [[nodiscard]] BoundingBox BoundBox() const {
        return {std::min(start.x, end.x), std::min(start.y, end.y), std::max(start.x, end.x), std::max(start.y, end.y)};
    }

    [[nodiscard]] double Height() const { return BoundBox().Height(); }

    [[nodiscard]] Point2D Center() const { return (start + end) / 2.0; }

    [[nodiscard]] std::array<Point2D, 2> Vertices() const { return {Point2D{start.x, start.y}, {end.x, end.y}}; }

    [[nodiscard]] Lines2D<2> Lines() const { return {{start.x, end.x}, {start.y, end.y}}; }
};

struct Triangle {
    Point2D a, b, c;

    //
    // Обратите внимание! В методе Lines(), в отличие от Vertices(), координаты точек замыкаются на начало:
    // a.x, b.x, c.x а затем идёт снова первая вершина a.x
    //
    // Это необходимо для правильного рисования фигур через gnuplot, который формирует линии используя пары точек.
    // В случае с  Triangle будут составлены такие пары точек:
    //      - { a, b }
    //      - { b, c }
    //      - { c, a }
    //
    [[nodiscard]] std::array<Point2D, 3> Vertices() const { return {a, b, c}; }
    [[nodiscard]] Lines2D<4> Lines() const { return {{a.x, b.x, c.x, a.x}, {a.y, b.y, c.y, a.y}}; }

    [[nodiscard]] double Area() const { return std::abs((b - a).Cross(c - a)) / 2.0; }

    [[nodiscard]] double Height() const { return BoundBox().Height(); }

    [[nodiscard]] Point2D Center() const { return (a + b + c) / 3.0; }

    [[nodiscard]] BoundingBox BoundBox() const {
        return {std::min({a.x, b.x, c.x}), std::min({a.y, b.y, c.y}), std::max({a.x, b.x, c.x}),
                std::max({a.y, b.y, c.y})};
    }
};

struct Rectangle {
    Point2D bottom_left;
    double width, height;

    [[nodiscard]] double Area() const { return width * height; }

    [[nodiscard]] double Height() const { return height; }

    [[nodiscard]] Point2D Center() const { return {bottom_left.x + width / 2.0, bottom_left.y + height / 2.0}; }

    [[nodiscard]] BoundingBox BoundBox() const {
        return {bottom_left.x, bottom_left.y, bottom_left.x + width, bottom_left.y + height};
    }

    [[nodiscard]] std::array<Point2D, 4> Vertices() const {
        return {bottom_left,
                {bottom_left.x + width, bottom_left.y},
                {bottom_left.x + width, bottom_left.y + height},
                {bottom_left.x, bottom_left.y + height}};
    }

    [[nodiscard]] Lines2D<5> Lines() const {
        auto vertices = Vertices();
        return {{vertices[0].x, vertices[1].x, vertices[2].x, vertices[3].x, vertices[0].x},
                {vertices[0].y, vertices[1].y, vertices[2].y, vertices[3].y, vertices[0].y}};
    }
};

struct RegularPolygon {
    Point2D center_p;
    double radius;
    int sides;

    constexpr RegularPolygon(Point2D center, double radius, int sides)
        : center_p(center), radius(radius), sides(sides) {}

    [[nodiscard]] double Height() const { return radius * 2.0; }

    [[nodiscard]] Point2D Center() const { return center_p; }

    [[nodiscard]] BoundingBox BoundBox() const {
        return {center_p.x - radius, center_p.y - radius, center_p.x + radius, center_p.y + radius};
    }

    [[nodiscard]] std::vector<Point2D> Vertices() const {
        std::vector<Point2D> points;
        points.reserve(sides);

        for (int i = 0; i < sides; ++i) {
            const double angle = 2 * std::numbers::pi * i / sides;
            points.emplace_back(center_p.x + radius * std::cos(angle), center_p.y + radius * std::sin(angle));
        }
        return points;
    }

    [[nodiscard]] Lines2DDyn Lines() const {
        auto vertices = Vertices();
        Lines2DDyn lines;
        lines.Reserve(sides + 1);

        for (const auto &vertex : vertices) {
            lines.PushBack(vertex);
        }
        lines.PushBack(vertices.front());  // Замыкаем на первую вершину

        return lines;
    }
};

struct Circle {
    Point2D center_p;
    double radius;

    constexpr Circle(Point2D center, double radius) : center_p(center), radius(radius) {}

    [[nodiscard]] double Height() const { return radius * 2.0; }

    [[nodiscard]] Point2D Center() const { return center_p; }

    [[nodiscard]] BoundingBox BoundBox() const {
        return {center_p.x - radius, center_p.y - radius, center_p.x + radius, center_p.y + radius};
    }

    [[nodiscard]] std::vector<Point2D> Vertices(size_t N = 30) const {
        std::vector<Point2D> points;
        points.reserve(N);

        for (size_t i = 0; i < N; ++i) {
            const double angle = 2 * std::numbers::pi * i / N;
            points.emplace_back(center_p.x + radius * std::cos(angle), center_p.y + radius * std::sin(angle));
        }
        return points;
    }

    [[nodiscard]] Lines2DDyn Lines(size_t N = 100) const {
        auto vertices = Vertices(N);
        Lines2DDyn lines;
        lines.Reserve(N + 1);

        for (const auto &vertex : vertices) {
            lines.PushBack(vertex);
        }
        lines.PushBack(vertices.front());  // Замыкаем на первую вершину

        return lines;
    }
};

class Polygon {
public:
    Polygon(const std::vector<Point2D> &points) : points_(points) {
        // Расчет bounding box при создании
        if (!points_.empty()) {
            double min_x = points_[0].x;
            double min_y = points_[0].y;
            double max_x = points_[0].x;
            double max_y = points_[0].y;

            for (const auto &point : points_) {
                min_x = std::min(min_x, point.x);
                min_y = std::min(min_y, point.y);
                max_x = std::max(max_x, point.x);
                max_y = std::max(max_y, point.y);
            }
            bounding_box_ = {min_x, min_y, max_x, max_y};
        }
    }

    [[nodiscard]] double Height() const { return bounding_box_.Height(); }

    [[nodiscard]] Point2D Center() const {
        if (points_.empty())
            return {};

        Point2D sum;
        for (const auto &point : points_) {
            sum = sum + point;
        }
        return sum / static_cast<double>(points_.size());
    }

    [[nodiscard]] BoundingBox BoundBox() const { return bounding_box_; }

    [[nodiscard]] std::vector<Point2D> Vertices(size_t N = 30) const {
        return points_;  // Игнорируем N, возвращаем исходные вершины
    }

    [[nodiscard]] Lines2DDyn Lines(size_t N = 100) const {
        Lines2DDyn lines;
        if (points_.empty())
            return lines;

        lines.Reserve(points_.size() + 1);

        for (const auto &vertex : points_) {
            lines.PushBack(vertex);
        }
        lines.PushBack(points_.front());  // Замыкаем на первую вершину

        return lines;
    }

private:
    std::vector<Point2D> points_;
    BoundingBox bounding_box_;
};

using Shape = std::variant<Line, Triangle, Rectangle, RegularPolygon, Circle, Polygon>;

enum class GeometryError { Unsupported, NoIntersection, InvalidInput, DegenrateCase, InsufficientPoints };

template <typename T>
using GeometryResult = std::expected<T, GeometryError>;

/*
 * В коде везде используется ReplaceMe. Ваша задача - удалить ReplaceMe и везде вместо него
 использовать наиболее подходящий тип для решения задачи
 */
struct ReplaceMe {
    ReplaceMe(std::vector<Shape>) {}
};

}  // namespace geometry

template <>
struct std::formatter<geometry::Point2D> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Point2D &p, FormatContext &ctx) const {
        return format_to(ctx.out(), "({:.2f}, {:.2f})", p.x, p.y);
    }
};

template <>
struct std::formatter<std::vector<geometry::Point2D>> {
    bool use_new_line = false;

    constexpr auto parse(std::format_parse_context &ctx) {
        auto it = ctx.begin();
        const auto end = ctx.end();

        if (it != end && std::string_view(it, end - it).starts_with("new_line")) {
            use_new_line = true;
            it += 8;  // длина "new_line"
        }

        return it;
    }

    template <typename FormatContext>
    auto format(const std::vector<geometry::Point2D> &v, FormatContext &ctx) const {
        if (use_new_line) {
            for (size_t i = 0; i < v.size(); ++i) {
                format_to(ctx.out(), "\t{}", v[i]);
                if (i != v.size() - 1) {
                    format_to(ctx.out(), "\n");
                }
            }
        } else {
            format_to(ctx.out(), "[");
            for (size_t i = 0; i < v.size(); ++i) {
                format_to(ctx.out(), "{}", v[i]);
                if (i != v.size() - 1) {
                    format_to(ctx.out(), ", ");
                }
            }
            format_to(ctx.out(), "]");
        }
        return ctx.out();
    }
};

template <>
struct std::formatter<geometry::Line> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Line &l, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Line({}, {})", l.start, l.end);
    }
};

template <>
struct std::formatter<geometry::Circle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Circle &c, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Circle(center={}, r={:.2f})", c.center_p, c.radius);
    }
};

template <>
struct std::formatter<geometry::Rectangle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Rectangle &r, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Rectangle(bottom_left={}, w={:.2f}, h={:.2f})", r.bottom_left, r.width,
                              r.height);
    }
};

template <>
struct std::formatter<geometry::RegularPolygon> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::RegularPolygon &p, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "RegularPolygon(center={}, r={:.2f}, sides={})", p.center_p, p.radius,
                              p.sides);
    }
};
template <>
struct std::formatter<geometry::Triangle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Triangle &t, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Triangle({}, {}, {})", t.a, t.b, t.c);
    }
};
template <>
struct std::formatter<geometry::Polygon> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Polygon &poly, FormatContext &ctx) const {
        auto out = ctx.out();
        out = std::format_to(out, "Polygon[{} points]: [", poly.Vertices().size());

        for (const auto &p : poly.Vertices()) {
            out = std::format_to(out, "{} ", p);
        }

        return std::format_to(out, "]");
    }
};
