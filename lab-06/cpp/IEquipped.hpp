#pragma once

#include<string_view>

// Интерфейс
class IEquipped
{
public:
	virtual ~IEquipped() noexcept = default;

	virtual void Equip(std::string_view player) = 0;
	virtual void TakeOff() = 0;
	virtual bool IsEquipped() const = 0;
};