#pragma once
#include "geometry.hpp"
#include <cmath>
#include <exception>
#include <optional>
#include <stdexcept>

namespace geometry::intersections {

constexpr double EPS = 1e-9;

/*
* Класс для поиска пересечений между двумя фигурами
*
* Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
*    - Line   & Line
*    - Line   & Circle
*    - Circle & Circle
*
* Для всех остальных требуется выбросить исключение std::logic_error
*/
class IntersectionVisitor {
public:
    /* ваш код здесь */
    std::optional<Point2D> operator()(const Line &lhs, const Line &rhs) {
        const Point2D r = lhs.end - lhs.start;
        const Point2D s = rhs.end - rhs.start;
        const double rxs = r.Cross(s);

        // Если косое произведение близко к нулю, линии параллельны или совпадают
        if (std::abs(rxs) < EPS) {
            return std::nullopt;
        }

        const Point2D c_a = rhs.start - lhs.start;
        const double t = c_a.Cross(s) / rxs;
        const double u = c_a.Cross(r) / rxs;

        // Проверяем, лежит ли точка пересечения внутри обоих отрезков
        if (t >= 0.0 && t <= 1.0 && u >= 0.0 && u <= 1.0) {
            return lhs.start + r * t;
        }

        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Line &line, const Circle &circle) {
        const Point2D d = line.end - line.start;
        const Point2D v = line.start - circle.center_p;

        const double a = d.Dot(d);
        const double b = 2.0 * v.Dot(d);
        const double c = v.Dot(v) - circle.radius * circle.radius;

        const double discriminant = b * b - 4.0 * a * c;

        // Пересечений нет
        if (discriminant < -EPS) {
            return std::nullopt;
        }

        if (std::abs(discriminant) < EPS) {
            // Одна точка касания
            const double t = -b / (2.0 * a);
            if (t >= 0.0 && t <= 1.0) {
                return line.start + d * t;
            }
        } else {
            // Две потенциальные точки, проверяем первую (ближайшую по направлению от start)
            const double sqrt_disc = std::sqrt(discriminant);
            const double t1 = (-b - sqrt_disc) / (2.0 * a);
            if (t1 >= 0.0 && t1 <= 1.0) {
                return line.start + d * t1;
            }

            // Если первая не подошла, проверяем вторую
            const double t2 = (-b + sqrt_disc) / (2.0 * a);
            if (t2 >= 0.0 && t2 <= 1.0) {
                return line.start + d * t2;
            }
        }

        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Circle &lhs, const Circle &rhs) {
        const double d = lhs.center_p.DistanceTo(rhs.center_p);

        // Центры совпадают, либо окружности слишком далеко, либо одна внутри другой
        if (d > lhs.radius + rhs.radius + EPS || d < std::abs(lhs.radius - rhs.radius) - EPS || d < EPS) {
            return std::nullopt;
        }

        if (std::abs(d - (lhs.radius + rhs.radius)) < EPS || std::abs(d - std::abs(lhs.radius - rhs.radius)) < EPS) {
            // Касание в одной точке
            const Point2D dir = (rhs.center_p - lhs.center_p).Normalize();
            return lhs.center_p + dir * lhs.radius;
        } else {
            // Две точки пересечения — возвращаем первую из них
            const double a = (lhs.radius * lhs.radius - rhs.radius * rhs.radius + d * d) / (2.0 * d);
            const double h = std::sqrt(lhs.radius * lhs.radius - a * a);

            // Точка P2 — основание перпендикуляра на линию центров
            const Point2D p2 = lhs.center_p + (rhs.center_p - lhs.center_p) * (a / d);

            const Point2D dir = rhs.center_p - lhs.center_p;
            const Point2D perp{-dir.y / d, dir.x / d};

            return p2 + perp * h;
        }
    }

    std::optional<Point2D> operator()(const auto &lhs, const auto &rhs) {
        throw std::logic_error("Not allowed intersection");
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    try {
        return std::visit(IntersectionVisitor{}, shape1, shape2);
    } catch (const std::exception &) {
    }
    return std::nullopt;
}

}  // namespace geometry::intersections