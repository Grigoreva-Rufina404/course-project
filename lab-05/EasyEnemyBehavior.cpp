#include <iostream>
#include <utility>

#include "EasyEnemyBehavior.hpp"

int EasyEnemyBehavior::DamageDealt() const {
	return ENEMY_DAMAGE;
}

std::unique_ptr<IEnemyBehavior> EasyEnemyBehavior::Clone() const {
	return std::make_unique<EasyEnemyBehavior>(*this);
}