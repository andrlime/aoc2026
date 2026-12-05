#include "StringUtil.hpp"

#include <functional>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace june::strings {

std::vector<std::string> split(const std::string& string, char delimiter) {
    std::vector<std::string> tokens;
    std::istringstream ss(string);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        tokens.emplace_back(token);
    }

    return tokens;
}

std::string strip(std::string string) {
    string.erase(0, string.find_first_not_of(" \t\n\r\f\v"));
    string.erase(string.find_last_not_of(" \t\n\r\f\v") + 1);
    return string;
}

std::vector<std::string> remove_blank(std::span<const std::string> strings) {
    const auto predicate = std::not_fn(&std::string::empty);
    using NonBlankView =
        std::ranges::filter_view<std::span<const std::string>, decltype(predicate)>;

    NonBlankView view(strings, predicate);
    return {view.begin(), view.end()};
}

std::string join(std::span<const std::string> strings, std::string_view separator) {
    std::string result;
    for (std::size_t i = 0; i < strings.size(); ++i) {
        if (i > 0) {
            result += separator;
        }
        result += strings[i];
    }
    return result;
}

} // namespace june::strings
