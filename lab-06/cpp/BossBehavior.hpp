#pragma once

#include "IEnemyBehavior.hpp"

// Поведение босса
class BossBehavior : public IEnemyBehavior {
private:
	static constexpr int ENEMY_DAMAGE = 145;

public:
	int DamageDealt() const override;
	std::unique_ptr<IEnemyBehavior> Clone() const override;
};