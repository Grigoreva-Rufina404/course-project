#include "Gold.hpp"

#include <iostream>

// Конструктор
Gold::Gold(int amount)
    : m_amount(amount) {
}

// Получение количества монет
int Gold::GetAmount() const {
    return m_amount;
}

// Сложение двух сумм
Gold Gold::operator+(const Gold& other) const {
    return Gold(m_amount + other.m_amount);
}

// Добавление суммы к текущему объекту
Gold& Gold::operator+=(const Gold& other) {
    m_amount += other.m_amount;
    return *this;
}

// Проверка равенства сумм
bool Gold::operator==(const Gold& other) const {
    return m_amount == other.m_amount;
}

// Трёхстороннее сравнение сумм
std::strong_ordering Gold::operator<=>(const Gold& other) const {
    return m_amount <=> other.m_amount;
}

// Вывод количества монет
std::ostream& operator<<(std::ostream& out, const Gold& gold) {
    out << gold.m_amount << " gold";
    return out;
}