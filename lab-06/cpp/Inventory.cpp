#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "InventoryFullError.hpp"
#include "InvalidGameData.hpp"
#include "Inventory.hpp"

// Конструктор инвентаря
Inventory::Inventory(int capacity)
    : m_capacity{ capacity } {
    if (capacity <= 0) {
        throw InvalidGameData{ "Inventory capacity must be positive" };
    }

    m_items = std::make_unique<std::weak_ptr<BaseItem>[]>(static_cast<std::size_t>(capacity));

    std::cout << "Inventory created\n";
}

// Деструктор
Inventory::~Inventory() noexcept {
    std::cout << "The inventory is destroyed\n";
}

// Добавляет предмет в инвентарь
void Inventory::AddItem(const std::shared_ptr<BaseItem>& item) {
    if (!item) {
        throw InvalidGameData{ "Cannot add an empty item reference" };
    }

    if (m_count >= m_capacity) {
        throw InventoryFullError{ "The inventory is full" };
    }

    m_items[m_count] = item;
    m_count++;

    std::cout << "The item has been added to the inventory.\n";
}

// Удаляет последний предмет из инвентаря
void Inventory::RemoveItem() {
    if (m_count > 0) {
        m_items[m_count - 1].reset();
        m_count--;

        std::cout << "The item has been removed from the inventory.\n";
    }
    else {
        throw InvalidGameData{ "Cannot remove an item from an empty inventory" };
    }
}

// Выводит описание каждого предмета
void Inventory::ShowInventory() const {
    for (int i = 0; i < m_count; i++) {
        if (const auto item = m_items[i].lock()) {
            std::cout << item->Describe() << "\n";
        }
        else {
            std::cout << "Item is no longer available.\n";
        }
    }
}

// Поиск предмета по названию
std::shared_ptr<BaseItem> Inventory::FindItem(std::string_view name) {
    for (int i = 0; i < m_count; i++) {
        if (const auto item = m_items[i].lock()) {
            if (item->GetName() == name) {
                return item;
            }
        }
    }

    return nullptr;
}

// Поиск предмета по индексу
std::shared_ptr<BaseItem> Inventory::FindItem(int index) {
    if (index < 0 || index >= m_count) {
        return nullptr;
    }

    return m_items[index].lock();
}