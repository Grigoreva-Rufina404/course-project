#pragma once

#include <concepts>
#include <functional>
#include <memory>
#include <vector>

#include "BaseItem.hpp"

// Шаблонное хранилище игровых предметов
template <typename T>
    requires std::derived_from<T, BaseItem>
class LootContainer {
private:
    std::vector<std::unique_ptr<T>> m_items;

public:
    // Добавление предмета
    void Add(std::unique_ptr<T> item) {
        m_items.push_back(std::move(item));
    }

    // Получение количества предметов
    std::size_t Size() const {
        return m_items.size();
    }

    // Шаблонный метод для обработки предметов
    template <typename Action>
        requires std::invocable<Action, const T&>
    void ForEach(Action action) const {
        for (const auto& item : m_items) {
            action(*item);
        }
    }
};