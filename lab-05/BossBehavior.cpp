#include <iostream>
#include <utility>

#include "BossBehavior.hpp"

int BossBehavior::DamageDealt() const {
	return ENEMY_DAMAGE;
}

std::unique_ptr<IEnemyBehavior> BossBehavior::Clone() const {
	return std::make_unique<BossBehavior>(*this);
}