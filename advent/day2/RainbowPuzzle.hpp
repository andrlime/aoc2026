#pragma once

#include <cstdint>
#include <deque>
#include <format>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace advent {

class RainbowPuzzle {
    struct Color {
        enum class Value : uint8_t {
            Red,
            Orange,
            Yellow,
            Green,
            Blue,
            Violet,
            ColorCount
        };

        static constexpr uint32_t COLOR_COUNT =
            std::to_underlying(Value::ColorCount);

        static constexpr Value STARTING_COLOR = Value::Red;

        Value v;

        static Color of_char(char c) {
            switch (c) {
                case 'r': return {Value::Red};
                case 'o': return {Value::Orange};
                case 'y': return {Value::Yellow};
                case 'g': return {Value::Green};
                case 'b': return {Value::Blue};
                case 'v': return {Value::Violet};
            }
            throw std::runtime_error(std::format("invalid color {}", c));
        }

        static uint32_t difference(Color c1, Color c2) {
            int32_t difference =
                std::to_underlying(c2.v) - std::to_underlying(c1.v);
            if (difference <= 0) {
                difference += COLOR_COUNT;
            }
            return static_cast<uint32_t>(difference);
        }

        std::string to_string() {
            switch (v) {
                case Value::Red: return "R";
                case Value::Orange: return "O";
                case Value::Yellow: return "Y";
                case Value::Green: return "G";
                case Value::Blue: return "B";
                case Value::Violet: return "V";
                case Value::ColorCount:
                default: throw std::runtime_error("invalid color in to_string");
            }
        }
    };

    struct ColorCounter {
        std::array<int32_t, Color::COLOR_COUNT> counts{};
        uint32_t size = 0;

        void add_color(Color color) {
            ++counts[std::to_underlying(color.v)];
            ++size;
        }

        void remove_color(Color color) {
            if (!counts[std::to_underlying(color.v)]) {
                throw std::runtime_error("out of colors to remove");
            }
            --counts[std::to_underlying(color.v)];
            --size;
        }

        Color take_next(Color current) {
            int32_t current_index = std::to_underlying(current.v);
            while (counts.at(current_index) == 0) {
                --current_index;
                if (current_index < 0) {
                    current_index += Color::COLOR_COUNT;
                }
            }
            --size;
            --counts.at(current_index);
            return Color(static_cast<Color::Value>(current_index));
        }
    };

    std::deque<Color> waypoints;
    ColorCounter counter;

public:
    explicit RainbowPuzzle(std::deque<Color> colors) :
        waypoints(std::move(colors)) {
        waypoints.push_front(Color(Color::STARTING_COLOR));

        std::ranges::for_each(waypoints, [this](Color w) {
            counter.add_color(w);
        });
        counter.remove_color(Color(Color::STARTING_COLOR));
    }

    static RainbowPuzzle of_line(const std::string& line) {
        return RainbowPuzzle(
            line | std::views::transform(Color::of_char)
            | std::ranges::to<std::deque>()
        );
    }

    uint32_t get_simple_distance() {
        uint32_t total = 0;
        for (size_t i = 1; i < waypoints.size(); ++i) {
            total += Color::difference(waypoints[i - 1], waypoints[i]);
        }
        return total;
    }

    uint32_t get_maximal_distance() {
        static constexpr uint32_t MAX_STEPS = 1 << 11;
        uint32_t steps = 0;

        uint32_t total = 0;
        Color current = Color(Color::STARTING_COLOR);
        while (counter.size > 0) {
            ++steps;
            if (steps > MAX_STEPS) {
                throw std::runtime_error(
                    "RainbowPuzzle: infinite loop detected"
                );
            }
            Color next = counter.take_next(current);
            total += Color::difference(current, next);
            current = next;
        }
        return total;
    }
};

} // namespace advent
