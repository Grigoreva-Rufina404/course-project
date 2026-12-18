#pragma once

#include <string>
#include <memory>
#include <string_view>

#include "IEnemyBehavior.hpp"

// Предварительные объявления классов
class EnemyInspector;

// Структура с характеристиками противника
struct EnemyStats {
	int defense{ 0 };
	const std::string description{ "Default enemy" };
};

// Класс противника
class Enemy {
private:
	std::string m_name;
	int m_health;
	std::shared_ptr<EnemyStats> m_stats;

	static int m_createdCount;
	std::unique_ptr<IEnemyBehavior> m_behavior{};

public:
	Enemy(std::string name, int health, const std::shared_ptr<EnemyStats> &stats, std::unique_ptr<IEnemyBehavior> behavior);
	Enemy();

	// Конструктор копирования и оператор копирующего присваивания
	Enemy(const Enemy& other);
	Enemy& operator = (const Enemy& other);

	// Конструктор перемещения и оператор перемещающего присваивания
	Enemy(Enemy&& other) noexcept;
	Enemy& operator=(Enemy&& other) noexcept = default;

	void SendTo(const EnemyInspector& inspector) const;

	static int GetCreatedCount();

	void SetBehavior(std::unique_ptr<IEnemyBehavior> behavior);
	int CalculateDamage() const;

	void SetDefense(int defense);
	int GetDefense() const;

	~Enemy() noexcept;
};

// Класс для получения информации о противнике
class EnemyInspector {
public:
	void Inspect(const Enemy* enemy) const;
};