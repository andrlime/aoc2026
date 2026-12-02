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

    uint32_t get_simple_distance() const {
        uint32_t total = 0;
        for (size_t i = 1; i < waypoints.size(); ++i) {
            total += Color::difference(waypoints[i - 1], waypoints[i]);
        }
        return total;
    }

    uint32_t get_maximal_distance() const {
        using ColorPair = std::pair<Color, size_t>;
        std::vector<ColorPair> colors;
        int index = 0;
        do {
            if (counter.counts.at(index) > 0) {
                colors.push_back(
                    {Color(static_cast<Color::Value>(index)),
                     counter.counts.at(index)}
                );
            }

            --index;
            if (index < 0) {
                index += Color::COLOR_COUNT;
            }
        } while (index != 0);

        uint32_t total = 0;
        Color current = Color(Color::STARTING_COLOR);
        for (auto [color, size] : colors) {
            uint32_t difference = Color::difference(current, color);
            total += difference;
            total += (size - 1) * Color::COLOR_COUNT;
            current = color;
        }
        return total;
    }
};

} // namespace advent
