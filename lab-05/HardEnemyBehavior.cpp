#include <iostream>
#include <utility>

#include "HardEnemyBehavior.hpp"

int HardEnemyBehavior::DamageDealt() const {
	return ENEMY_DAMAGE;
}

std::unique_ptr<IEnemyBehavior> HardEnemyBehavior::Clone() const {
	return std::make_unique<HardEnemyBehavior>(*this);
}