#pragma once

#include <memory>
#include <string_view>

#include "BaseItem.hpp"

// Класс инвентаря
class Inventory {
private:
    // Массив принадлежит Inventory (один владелец), а предметы в нём -
    // только наблюдаемые объекты: ими владеют те, кто их создал.
    std::unique_ptr<std::weak_ptr<BaseItem>[]> m_items;
    int m_count{ 0 };
    int m_capacity;

public:
    explicit Inventory(int capacity);
    ~Inventory() noexcept;

    // Запрещаем копирование инвентаря
    Inventory(const Inventory&)            = delete;
    Inventory& operator=(const Inventory&) = delete;

    void AddItem(const std::shared_ptr<BaseItem>& item);    // Добавляет ссылку на предмет в инвентарь
    void RemoveItem();          // Удаляет последний предмет из инвентаря
    void ShowInventory() const; // Выводит содержимое инвентаря

    std::shared_ptr<BaseItem> FindItem(std::string_view name);  // Поиск по названию
    std::shared_ptr<BaseItem> FindItem(int index);  // Поиск по индексу
};
