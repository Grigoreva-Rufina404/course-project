#include <iostream>
#include <utility>

#include "InvalidGameData.hpp"
#include "Player.hpp"

// Конструктор персонажа
Player::Player(std::string name, int health, int inventoryCapacity)
    : m_name{ std::move(name) }
    , m_health{ health }
    , m_inventory{ inventoryCapacity } {
    if (m_name.empty()) {
        throw InvalidGameData{ "Player name cannot be empty" };
    }

    if (m_health < 0 || m_health > 100) {
        throw InvalidGameData{ "Player health must be between 0 and 100" };
    }

    std::cout << "The player has been created: " << m_name << "\n";
}

// Деструктор
Player::~Player() noexcept {
    std::cout << "The player has been removed: " << m_name << "\n";
}

// Уменьшает здоровье персонажа
void Player::TakeDamage(int damage) {
    if (damage < 0) {
        throw InvalidGameData{ "Damage cannot be negative" };
    }

    m_health = m_health - damage;

    std::cout << "The player has taken damage: " << damage << "\n";

    if (m_health < 0) {
        m_health = 0;
    }

    std::cout << "Player health: " << m_health << "\n";
}

// Восстанавливает здоровье персонажа
void Player::Heal(int heal){
    if (heal < 0) {
        throw InvalidGameData{ "Healing value cannot be negative" };
    }

    m_health = m_health + heal;

    std::cout << "The player has taken heal: " << heal << "\n";

    if (m_health > 100){
        m_health = 100;
    }

    std::cout << "Player health: " << m_health << "\n";
}

// Передаёт предмет инвентарю для добавления
void Player::AddItem(const std::shared_ptr<BaseItem>& item){
    m_inventory.AddItem(item);
}

// Передаёт инвентарю команду вывести его содержимое
void Player::ShowInventory() const{
    m_inventory.ShowInventory();
}
