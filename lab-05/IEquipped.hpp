#pragma once

#include <string>
#include <string_view>

// Èםעונפויס
class IEquipped
{
public:
	virtual ~IEquipped() = default;

	virtual void Equip(std::string_view player) = 0;
	virtual void TakeOff() = 0;
	virtual bool IsEquipped() const = 0;
};