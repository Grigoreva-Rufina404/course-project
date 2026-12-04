#include <iostream>
#include <utility>
#include <string>

#include "InvalidGameData.hpp"
#include "Armor.hpp"

// Конструктор с параметрами
Armor::Armor(std::string name, int defense) : BaseItem(std::move(name)), m_defense{ defense } {
	if (m_defense < 0) {
		throw InvalidGameData{ "Armor defense cannot be negative" };
	}
	
	std::cout << "The Armor created: " << m_name << "\n";
}

// Конструктор по умолчанию
Armor::Armor() : BaseItem(), m_defense{ 5 } {
	std::cout << "The Armor created: " << m_name << "\n";
}

// Деструктор
Armor::~Armor() noexcept {
	std::cout << "The Armor is destroyed: " << m_name << "\n";
}

// Выводит информацию об использовании брони и ее защите
void Armor::Use() const {
	std::cout << "You used the armor: " << m_name << "\n";
	std::cout << "Armor provided protection: " << m_defense << "\n";
}

// Формирует описание брони
std::string Armor::Describe() const {
	return BaseItem::Describe() +
		", defense: " + std::to_string(m_defense);
}

std::string Armor::GetKind() const {
	return "Armor";
}

// Создаёт полную копию текущего объекта Armor
std::unique_ptr<BaseItem> Armor::Clone() const {
	return std::make_unique<Armor>(*this);
}

void Armor::Equip(std::string_view player) {
	m_equipped = true;
	std::cout << player << " equipped armor: " << m_name << "\n";
}

void Armor::TakeOff() {
	m_equipped = false;
	std::cout << "Armor is removed: " << m_name << "\n";
}