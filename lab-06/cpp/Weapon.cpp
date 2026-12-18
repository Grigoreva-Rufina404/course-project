#include <iostream>
#include <utility>
#include <string>
#include <stdexcept>

#include "InvalidGameData.hpp"
#include "Weapon.hpp"

// Конструктор с параметрами
Weapon::Weapon(std::string name, int damage) : BaseItem(std::move(name)), m_damage{ damage } {
	if (m_damage < 0) {
		throw InvalidGameData{ "Weapon damage cannot be negative" };
	}

	std::cout << "The weapon created: " << m_name << "\n";
}

// Конструктор по умолчанию
Weapon::Weapon() : BaseItem(), m_damage{ 5 } {
	std::cout << "The weapon created: " << m_name << "\n";
}

// Деструктор
Weapon::~Weapon() noexcept {
	std::cout << "The weapon is destroyed: " << m_name << "\n";
}

// Выводит информацию об использовании оружия и наносимом уроне
void Weapon::Use() const {
	std::cout << "You used the weapon: " << m_name << "\n";
	std::cout << "Damage has been caused: " << m_damage << "\n";
}

// Формирует описание оружия
std::string Weapon::Describe() const {
	return BaseItem::Describe() +
		", damage: " + std::to_string(m_damage);
}

// Создаёт полную копию текущего объекта Weapon
std::unique_ptr<BaseItem> Weapon::Clone() const {
	return std::make_unique<Weapon>(*this);
}

std::string Weapon::GetKind() const {
	return "Weapon";
}

void Weapon::Equip(std::string_view player) {
	m_equipped = true;
	std::cout << player << " equipped weapon: " << m_name << "\n";
}

void Weapon::TakeOff() {
	m_equipped = false;
	std::cout << "Weapon is removed: " << m_name << "\n";
}