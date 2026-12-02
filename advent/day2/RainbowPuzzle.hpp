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

        friend uint32_t operator-(const Color& lhs, const Color& rhs) {
            int32_t difference =
                std::to_underlying(lhs.v) - std::to_underlying(rhs.v);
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

    std::deque<Color> waypoints;
    std::array<int32_t, Color::COLOR_COUNT> counter{};

public:
    explicit RainbowPuzzle(std::deque<Color> colors) :
        waypoints(std::move(colors)) {
        waypoints.push_front(Color(Color::STARTING_COLOR));

        std::ranges::for_each(waypoints, [this](Color w) {
            ++counter[std::to_underlying(w.v)];
        });
        --counter[std::to_underlying(Color::STARTING_COLOR)];
    }

    static RainbowPuzzle of_line(const std::string& line) {
        return RainbowPuzzle(
            line | std::views::transform(Color::of_char)
            | std::ranges::to<std::deque>()
        );
    }

    uint32_t get_simple_distance() const {
        uint32_t total = 0;
        for (size_t i = 1; i < waypoints.size(); ++i) {
            total += waypoints[i] - waypoints[i - 1];
        }
        return total;
    }

    uint32_t get_maximal_distance() const {
        int index = 0;
        uint32_t total = 0;
        Color current = Color(Color::STARTING_COLOR);
        do {
            if (counter.at(index) > 0) {
                const Color this_color =
                    Color(static_cast<Color::Value>(index));
                total += this_color - current;
                total += (counter.at(index) - 1) * Color::COLOR_COUNT;
                current = this_color;
            }

            --index;
            if (index < 0) {
                index += Color::COLOR_COUNT;
            }
        } while (index != 0);
        return total;
    }
};

} // namespace advent
