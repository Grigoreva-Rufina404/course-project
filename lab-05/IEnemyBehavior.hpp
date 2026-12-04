#pragma once

#include<memory>

// Интерфейс поведения врага
class IEnemyBehavior {
public:
	virtual ~IEnemyBehavior() noexcept = default;

	virtual int DamageDealt() const = 0;
	virtual std::unique_ptr<IEnemyBehavior> Clone() const = 0;
};