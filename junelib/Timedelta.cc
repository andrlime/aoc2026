#include "Timedelta.hpp"

#include <chrono>
#include <format>
#include <ratio>
#include <string>

namespace june {

Timedelta::Timedelta(std::chrono::nanoseconds ns) noexcept : ns_(ns) {}

Timedelta Timedelta::of_ns(std::chrono::nanoseconds ns) noexcept {
    return Timedelta{ns};
}

template <typename Ratio> double Timedelta::to() const noexcept {
    return std::chrono::duration<double, Ratio>(ns_).count();
}

double Timedelta::to_ns() const noexcept {
    return to<std::nano>();
}

double Timedelta::to_us() const noexcept {
    return to<std::micro>();
}

double Timedelta::to_ms() const noexcept {
    return to<std::milli>();
}

double Timedelta::to_s() const noexcept {
    return to<std::ratio<1>>();
}

double Timedelta::to_min() const noexcept {
    return to<std::ratio<60>>();
}

double Timedelta::to_hours() const noexcept {
    return to<std::chrono::hours::period>();
}

double Timedelta::to_days() const noexcept {
    return to<std::chrono::days::period>();
}

std::string Timedelta::to_string() const {
    if (to_ms() < 1.0) {
        return std::format("{} ms ({} μs)", to_ms(), to_us());
    }
    if (to_s() < 1.0) {
        return std::format("{} ms", to_ms());
    }
    return std::format("{} s", to_s());
}

Timedelta Timedelta::operator+(const Timedelta& other) const noexcept {
    return Timedelta::of_ns(ns_ + other.ns_);
}

Timedelta Timedelta::operator-(const Timedelta& other) const noexcept {
    return Timedelta::of_ns(ns_ - other.ns_);
}

} // namespace june
