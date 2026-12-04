#pragma once

#include <string>
#include <memory>
#include <string_view>

#include "BaseItem.hpp"
#include "IEquipped.hpp"

// Класс оружия
class Weapon : public BaseItem, public IEquipped {
private:
	bool m_equipped{ false };
	int m_damage;

public:
	Weapon(std::string name, int damage);
	Weapon();

	Weapon(const Weapon& other) = default;
	Weapon(Weapon&& other) noexcept = default;
	Weapon& operator=(const Weapon& other) = default;
	Weapon& operator=(Weapon&& other) noexcept = default;

	~Weapon() noexcept override;

	// Реализация использования и описания оружия
	void Use() const override;
	std::string Describe() const override;

	// Невиртуальный метод
	std::string GetKind() const;

	// Создаёт копию объекта Weapon и возвращает её через указатель на базовый класс BaseItem
	std::unique_ptr<BaseItem> Clone() const override;

	void Equip(std::string_view player) override;
	void TakeOff() override;

	bool IsEquipped() const override {
		return m_equipped;
	}
};