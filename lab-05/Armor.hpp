#pragma once

#include <string>
#include <memory>
#include <string_view>

#include "BaseItem.hpp"
#include "IEquipped.hpp"

// Класс брони
class Armor final : public BaseItem, public IEquipped {
private:
	bool m_equipped{ false };
	int m_defense;
public:
	Armor(std::string name, int defense);
	Armor();

	Armor(const Armor& other) = default;
	Armor(Armor&& other) noexcept = default;
	Armor& operator=(const Armor& other) = default;
	Armor& operator=(Armor&& other) noexcept = default;

	~Armor() noexcept override;

	// Реализация использования и описания брони
	void Use() const override;
	std::string Describe() const override;

	// Невиртуальный метод
	std::string GetKind() const;

	// Создаёт копию объекта Armor и возвращает её через указатель на базовый класс BaseItem
	std::unique_ptr<BaseItem> Clone() const override;

	void Equip(std::string_view player) override;
	void TakeOff() override;
	
	bool IsEquipped() const override {
		return m_equipped;
	}
};
