#pragma once

#include "IEnemyBehavior.hpp"

// Поведение мини-босса
class MiniBossBehavior : public IEnemyBehavior {
private:
	static constexpr int ENEMY_DAMAGE = 98;

public:
	int DamageDealt() const override;
	std::unique_ptr<IEnemyBehavior> Clone() const override;
};