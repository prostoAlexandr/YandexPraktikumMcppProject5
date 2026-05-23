#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>
#include <stdexcept>

namespace geometry::intersections {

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

// TODO: дописать логику пересечения п.5?

    /* ваш код здесь */
    std::optional<Point2D> operator()(const Line &lhs, const Line &rhs) { return std::nullopt; }
    std::optional<Point2D> operator()(const Line &lhs, const Circle &rhs) { return std::nullopt; }
    std::optional<Point2D> operator()(const Circle &lhs, const Circle &rhs) { return std::nullopt; }
    std::optional<Point2D> operator()(const auto &lhs, const auto &rhs) {
        throw std::logic_error("Not allowed intersection");
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}

}  // namespace geometry::intersections