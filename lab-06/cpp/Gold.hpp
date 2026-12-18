#pragma once

#include <compare>
#include <iosfwd>

// Класс игровой валюты
class Gold {
private:
    int m_amount;

public:
    explicit Gold(int amount);

    int GetAmount() const;

    // Арифметические операторы
    Gold operator+(const Gold& other) const;
    Gold& operator+=(const Gold& other);

    // Операторы сравнения
    bool operator==(const Gold& other) const;
    std::strong_ordering operator<=>(const Gold& other) const;

    // Дружественный оператор вывода
    friend std::ostream& operator<<(std::ostream& out, const Gold& gold);
};