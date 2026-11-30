#pragma once
#include <numbers>

namespace electronics
{
    inline constexpr double frequency = 50.0;
    inline constexpr double omega = 2.0 * std::numbers::pi * frequency;
}