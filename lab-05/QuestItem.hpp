#pragma once

#include <string>
#include <memory>
#include <string_view>

#include "BaseItem.hpp"

// Класс сюжетного предмета
class QuestItem final: public BaseItem {
public:
	explicit QuestItem(std::string name);
	QuestItem();

	QuestItem(const QuestItem& other) = default;
	QuestItem(QuestItem&& other) noexcept = default;
	QuestItem& operator=(const QuestItem& other) = default;
	QuestItem& operator=(QuestItem&& other) noexcept = default;

	~QuestItem() noexcept override;

	// Реализация использования сюжетного предмета
	void Use() const override;

	// Создаёт копию текущего объекта QuestItem
	std::unique_ptr<BaseItem> Clone() const override;
};
