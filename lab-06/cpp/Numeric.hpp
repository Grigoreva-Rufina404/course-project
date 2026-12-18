#pragma once

#include <concepts>

// Концепт для числовых типов
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Шаблонная функция расчёта процента
template <Numeric T>
double Percent(T part, T total) {
    if (total == 0) {
        return 0.0;
    }

    return static_cast<double>(part) / total * 100.0;
}
