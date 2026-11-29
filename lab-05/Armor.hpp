#pragma once

#include <string>

#include "BaseItem.hpp"

// Класс брони
class Armor final : public BaseItem {
private:
	int m_defense;
public:
	Armor(std::string name, int defense);
	Armor();

	Armor(const Armor& other) = default;
	Armor(Armor&& other) noexcept = default;
	Armor& operator=(const Armor& other) = default;
	Armor& operator=(Armor&& other) noexcept = default;

	~Armor() override;

	// Реализация использования и описания оружия
	void Use() const override;
	std::string Describe() const override;

	// Создаёт копию объекта Armor и возвращает её через указатель на базовый класс BaseItem
	std::unique_ptr<BaseItem> Clone() const override;
};
