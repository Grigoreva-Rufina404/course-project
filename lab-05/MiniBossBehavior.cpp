#include <iostream>
#include <utility>

#include "MiniBossBehavior.hpp"

int MiniBossBehavior::DamageDealt() const {
	return ENEMY_DAMAGE;
}

std::unique_ptr<IEnemyBehavior> MiniBossBehavior::Clone() const {
	return std::make_unique<MiniBossBehavior>(*this);
}