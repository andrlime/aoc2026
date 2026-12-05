#pragma once

#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace advent {

enum class OpCode : uint8_t {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE,
    NOP,
};

class Operation {
    OpCode code;
    std::optional<int> payload1;
    std::optional<int> payload2;

    Operation(
        OpCode op, std::optional<int> n1 = std::nullopt, std::optional<int> n2 = std::nullopt
    ) : code(op), payload1(n1), payload2(n2) {}

public:
    std::string to_string() const {
        static constexpr auto code_name = [](const OpCode c) -> std::string_view {
            switch (c) {
                case OpCode::APPEND: return "APPEND";
                case OpCode::MULTIPLY: return "MULTIPLY";
                case OpCode::DIVIDE: return "DIVIDE";
                case OpCode::REPLACE: return "REPLACE";
                case OpCode::OCTAL: return "OCTAL";
                case OpCode::BACKSPACE: return "BACKSPACE";
                case OpCode::NOP: return "NOP";
            }
            return "UNKNOWN";
        };
        static constexpr auto payload_str = [](const std::optional<int>& p) {
            return p ? std::to_string(*p) : std::string("None");
        };
        return std::format(
            "Operation({}, {}, {})", code_name(code), payload_str(payload1), payload_str(payload2)
        );
    }

    static Operation nop() {
        return Operation(OpCode::NOP);
    }

    static Operation of_button(std::string_view button) {
        static constexpr auto int_of_char = [](const char input) -> int { return input - '0'; };
        static constexpr std::size_t PADDING = 1;
        std::string_view stripped = button.substr(PADDING, button.length() - 2 * PADDING);
        if (stripped == "oct") {
            return Operation(OpCode::OCTAL);
        }
        if (stripped == "bksp") {
            return Operation(OpCode::BACKSPACE);
        }
        if (stripped.length() == 1) {
            static constexpr std::size_t APPEND_NUMBER_INDEX = 0;
            return Operation(OpCode::APPEND, int_of_char(stripped[APPEND_NUMBER_INDEX]));
        }
        if (stripped.length() == 4) {
            static constexpr std::size_t REPLACE_FROM = 0;
            static constexpr std::size_t REPLACE_TO = 3;
            return Operation(
                OpCode::REPLACE, int_of_char(stripped[REPLACE_FROM]),
                int_of_char(stripped[REPLACE_TO])
            );
        }
        if (stripped[0] == '*') {
            static constexpr std::size_t MULTIPLY_NUMBER = 1;
            return Operation(OpCode::MULTIPLY, int_of_char(stripped[MULTIPLY_NUMBER]));
        }
        if (stripped[0] == '/') {
            static constexpr std::size_t DIVIDE_NUMBER = 1;
            return Operation(OpCode::DIVIDE, int_of_char(stripped[DIVIDE_NUMBER]));
        }
        return nop();
    }

    static constexpr std::array<uint32_t, 6> POWERS_OF_EIGHT = {
        {32768, 4096, 512, 64, 8, 1}
    };

    uint32_t apply(uint32_t to_value) const {
        auto replace = [](uint32_t val, uint32_t from, uint32_t to) -> uint32_t {
            if (from >= 10 || to >= 10) {
                throw std::runtime_error("Invalid replace");
            }

            uint32_t newval = 0;
            uint32_t multiplier = 1;
            do {
                uint32_t next = val % 10;
                val /= 10;
                newval += (next == from ? to : next) * multiplier;
                multiplier *= 10;
            } while (val);
            return newval;
        };

        auto octal = [&](uint32_t val) -> uint32_t {
            uint32_t newval = 0;
            for (uint32_t power : POWERS_OF_EIGHT) {
                newval = 10 * newval + (val / power);
                val %= power;
            }
            return newval;
        };

        switch (code) {
            case OpCode::APPEND: {
                return to_value * 10 + (*payload1);
            }
            case OpCode::MULTIPLY: {
                return to_value * (*payload1);
            }
            case OpCode::DIVIDE: {
                return to_value / (*payload1);
            }
            case OpCode::BACKSPACE: {
                return to_value / 10;
            }
            case OpCode::NOP: {
                return to_value;
            }
            case OpCode::REPLACE: {
                return replace(to_value, *payload1, *payload2);
            }
            case OpCode::OCTAL: {
                return octal(to_value);
            }
        }
    }
};

} // namespace advent
