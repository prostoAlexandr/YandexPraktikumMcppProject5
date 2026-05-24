#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <iterator>
#include <optional>
#include <print>
#include <random>
#include <ranges>
#include <variant>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const Shape &shape, std::span<const Shape> others) {
    std::println("\n=== Intersections ===");

    /*
     * Используйте ranges чтобы оставить только фигуры,
     * поддерживающие возможность находить пересечения между собой
     *
     * Затем примените монадический интерфейс для обработки результатов:
     *     - Пересечение найдено в точке A между фигурами B и C
     *     - Фигуры B и C не пересекаются
     */

    auto intersection_print_visitor = [](const auto &point) {
        return [&point](const auto &lhs, const auto &rhs) {
            std::println("Пересечение найдено в точке {} между фигурами {} и {}", point, lhs, rhs);
        };
    };

    auto no_intersection_print_visitor = [](const auto &lhs, const auto &rhs) {
        std::println("Фигуры {} и {} не пересекаются", lhs, rhs);
    };

    auto filtered = views::filter(
        others, [&shape](const auto &other) { return intersections::GetIntersectPoint(shape, other).has_value(); });

    rng::for_each(filtered, [&shape, &intersection_print_visitor, &no_intersection_print_visitor](const auto &other) {
        intersections::GetIntersectPoint(shape, other)
            .and_then([&shape, &other, &intersection_print_visitor](const auto &point) {
                std::visit(intersection_print_visitor(point), shape, other);
                return std::optional(point);
            })
            .or_else([&shape, &other, &no_intersection_print_visitor]() -> std::optional<Point2D> {
                std::visit(no_intersection_print_visitor, shape, other);
                return std::nullopt;
            });
    });
}

void PrintDistancesFromPointToShapes(Point2D point, std::span<const Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    /*
     * Используйте ranges чтобы выбрать любые 5 фигур из списка.
     * Затем найдите расстояния от заданной точки до всех выбранных фигур.
     * Выведите результат в формате "Расстояние от точки P до фигуры S равно D"
     */
    auto distance_print_visitor = [](const Point2D &point, double distance) {
        return [&point, &distance](const auto &shape) {
            std::println("Расстояние от точки {} до фигуры {} равно {}", point, shape, distance);
        };
    };

    constexpr size_t samples_count = 5;
    std::vector<Shape> samples;
    samples.reserve(samples_count);
    rng::sample(shapes, std::back_inserter(samples), samples_count, std::mt19937{std::random_device{}()});

    rng::for_each(samples, [&point, &distance_print_visitor](const auto &sample) {
        auto distance = std::visit(queries::DistanceVisitor(point), sample);
        std::visit(distance_print_visitor(point, distance), sample);
    });
}

void PerformShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Найти все пересечения между фигурами используя метод Bounding Box
     *     - Найти самую высокую фигуру (чья высота наибольшая)expected
     *     - Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
     */

    auto collisions = utils::FindAllCollisions(shapes);
    auto highest = utils::FindHighestShape(shapes);

    auto distance_print_visitor = [](double distance) {
        return [distance](const auto &rhs, const auto &lhs) {
            std::println("Расстояние между фигурами {} и {} составляет {}", lhs, rhs, distance);
        };
    };
    for (auto out_it = shapes.begin(); out_it != std::prev(shapes.end()); ++out_it) {
        for (auto int_it = std::next(out_it); int_it != shapes.end(); ++int_it) {
            auto distance = std::visit(queries::ShapeToShapeDistanceVisitor{}, *out_it, *int_it);
            if (distance.has_value()) {
                std::visit(distance_print_visitor(distance.value()), *out_it, *int_it);
            }
        };
    }
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Вывести 3 любые фигуры, которые находятся выше 50.0
     *     - Вывести фигуры с наименьшей и с наибольшей высотами
     */

    auto coord_getter = [](const auto &shape) { return shape.BoundBox().min_x; };
    auto shape_printer_visitor = [](const auto &shape) { std::println("{}", shape); };
    auto higher_fifty =
        shapes | views::filter([&coord_getter](const auto &shape) { return std::visit(coord_getter, shape) > 50; }) |
        views::take(3);
    std::println("3 figures higher than 50:");
    rng::for_each(higher_fifty,
                  [&shape_printer_visitor](const auto &shape) { std::visit(shape_printer_visitor, shape); });
    
    std::println("Highest shape:");
    auto highest_shape = utils::FindHighestShape(shapes);
    if (highest_shape.has_value())
    {
        std::visit(shape_printer_visitor, shapes[highest_shape.value()]);
    }
    else {
        std::println("None");
    }

    std::println("Lowest shape:");
    auto lowest_shape = utils::FindLowestShape(shapes);
    if (lowest_shape.has_value())
    {
        std::visit(shape_printer_visitor, shapes[lowest_shape.value()]);
    }
    else {
        std::println("None");
    }
}

int main() {
    std::vector<Shape> shapes = utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1");
    std::println("Parsed {} shapes", shapes.size());

    // Выведите индекс каждой фигуры и её высоту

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

    /* ваш код здесь */

    //
    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема 
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    //

    /* ваш код здесь */

    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        //
        // Используйте список точек points или свой, чтобы
        // выполнить алгоритм триангуляции Делоне алгоритмом Боуэра-Ватсона
        //
        // После успешного завершения алгоритма - выведите результат для проверки
        // используя geometry::visualization::Draw
        //
    }
    return 0;
}