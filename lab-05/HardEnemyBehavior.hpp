#pragma once

#include "IEnemyBehavior.hpp"

// Поведение сложного врага
class HardEnemyBehavior : public IEnemyBehavior {
private:
	static constexpr int ENEMY_DAMAGE = 64;

public:
	int DamageDealt() const override;
	std::unique_ptr<IEnemyBehavior> Clone() const override;
};