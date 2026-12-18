#include <iostream>
#include <utility>

#include "EasyEnemyBehavior.hpp"
#include "InvalidGameData.hpp"
#include "Enemy.hpp"

int Enemy::m_createdCount = 0;

// Конструктор с параметрами
Enemy::Enemy(std::string name, int health,
	const std::shared_ptr<EnemyStats>& stats,
	std::unique_ptr<IEnemyBehavior> behavior)
	: m_name{ std::move(name) }
	, m_health{ health }
	, m_stats{ stats }
	, m_behavior{ std::move(behavior) } {
	if (m_name.empty()) {
		throw InvalidGameData{ "Enemy name cannot be empty" };
	}

	if (m_health < 0) {
		throw InvalidGameData{ "Enemy health cannot be negative" };
	}

	if (!m_stats) {
		throw InvalidGameData{ "Enemy stats cannot be null" };
	}

	if (!m_behavior) {
		throw InvalidGameData{ "Enemy behavior cannot be null" };
	}

	m_createdCount++;

	std::cout << "The enemy created: " << m_name << "\n";
}

// Конструктор по умолчанию
Enemy::Enemy()
	: m_name{ "Default enemy" }
	, m_health{ 100 }
	, m_stats{ std::make_shared<EnemyStats>() }
	, m_behavior{ std::make_unique<EasyEnemyBehavior>()} {
	m_createdCount++;

	std::cout << "The enemy created: " << m_name << "\n";
}

// Конструктор копирования
Enemy::Enemy(const Enemy& other)
	: m_name{ other.m_name }
	, m_health{ other.m_health }
	, m_stats{ other.m_stats ? std::make_shared<EnemyStats>(*other.m_stats) : nullptr } 
	, m_behavior{ other.m_behavior ? other.m_behavior->Clone() : nullptr } {
	m_createdCount++;

	std::cout << "The enemy copied: " << m_name << "\n";
}

// Конструктор перемещения
Enemy::Enemy(Enemy&& other) noexcept
	: m_name{ std::move(other.m_name) }
	, m_health{ other.m_health }
	, m_stats{ std::move(other.m_stats) }
	, m_behavior{ std::move(other.m_behavior) } {
	m_createdCount++;

	std::cout << "The enemy moved: " << m_name << "\n";
}

// Оператор копирующего присваивания
Enemy& Enemy::operator=(const Enemy& other) {
	if (this == &other) {
		return *this;
	}

	std::string name{ other.m_name };
	int health{ other.m_health };

	auto stats = other.m_stats ? std::make_shared<EnemyStats>(*other.m_stats) : nullptr;

	auto behavior = other.m_behavior ? other.m_behavior->Clone() : nullptr;

	m_name = std::move(name);
	m_health = health;
	m_stats = std::move(stats);
	m_behavior = std::move(behavior);

	std::cout << "The enemy assigned: " << m_name << "\n";

	return *this;
}

// Передаёт указатель на текущий объект инспектору
void Enemy::SendTo(const EnemyInspector& inspector) const {
	inspector.Inspect(this);
}

// Получает информацию о переданном противнике
void EnemyInspector::Inspect(const Enemy* enemy) const {
	std::cout << "Enemy received. Damage: " << enemy->CalculateDamage() << "\n";
}

// Возвращает значение статического счётчика
int Enemy::GetCreatedCount() {
	return m_createdCount;
}

void Enemy::SetDefense(int defense) {
	if (!m_stats) {
		throw std::logic_error{ "Enemy stats are not set" };
	}

	if (defense < 0) {
		throw InvalidGameData{ "Enemy defense cannot be negative" };
	}

	m_stats->defense = defense;
}

int Enemy::GetDefense() const {
	if (!m_stats) {
		throw std::logic_error{ "Enemy stats are not set" };
	}

	return m_stats->defense;
}

void Enemy::SetBehavior(std::unique_ptr<IEnemyBehavior> behavior) {
    if (!behavior) {
        throw InvalidGameData{ "Enemy behavior cannot be null" };
    }

    m_behavior = std::move(behavior);
}

int Enemy::CalculateDamage() const {
    if (!m_behavior) {
        throw std::logic_error{ "Enemy behavior is not set" };
    }

    return m_behavior->DamageDealt();
}

// Деструктор
Enemy::~Enemy() noexcept {
		std::cout << "The enemy is destroyed: " << m_name << "\n";
}