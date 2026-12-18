#include <iostream>
#include <utility>
#include <ostream>

#include "InvalidGameData.hpp"
#include "BaseItem.hpp"

// Конструктор с параметрами
BaseItem::BaseItem(std::string name)
	: m_name{ std::move(name) } {
	if (m_name.empty()) {
		throw InvalidGameData{ "Item name cannot be empty" };
	}

	std::cout << "The object created: " << m_name << "\n";
}

// Конструктор по умолчанию
BaseItem::BaseItem()
    : m_name{ "Default object" } {
    std::cout << "The object created: " << m_name << "\n";
}

// Возвращает текстовое описание предмета
std::string BaseItem::Describe() const {
	return "Item: " + m_name;
}

// Виртуальный деструктор базового класса
BaseItem::~BaseItem() noexcept {
	std::cout << "The object is destroyed: " << m_name << "\n";
}

std::string BaseItem::GetKind() const {
	return "Base Item";
}

const std::string& BaseItem::GetName() const {
	return m_name;
}

std::ostream& operator<<(std::ostream& out, const BaseItem& item) {
	out << item.Describe();
	return out;
}