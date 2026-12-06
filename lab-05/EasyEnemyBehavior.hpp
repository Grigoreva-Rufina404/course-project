#pragma once

#include "IEnemyBehavior.hpp"

// Поведение легкого врага
class EasyEnemyBehavior : public IEnemyBehavior {
private:
	static constexpr int ENEMY_DAMAGE = 25;

public:
	int DamageDealt() const override;
	std::unique_ptr<IEnemyBehavior> Clone() const override;
};
