#include <iostream>
#include <memory>
#include <utility>
#include <string>
#include <stdexcept>

#include "InventoryFullError.hpp"
#include "InvalidGameData.hpp"
#include "Inventory.hpp"
#include "BaseItem.hpp"
#include "Weapon.hpp"
#include "Consumable.hpp"
#include "QuestItem.hpp"
#include "Enemy.hpp"
#include "Armor.hpp"
#include "IEquipped.hpp"
#include "IEnemyBehavior.hpp"
#include "BossBehavior.hpp"
#include "MiniBossBehavior.hpp"
#include "EasyEnemyBehavior.hpp"
#include "HardEnemyBehavior.hpp"
#include "Gold.hpp"
#include "Numeric.hpp"
#include "LootContainer.hpp"

// Структура для демонстрации поверхностного копирования
struct ShallowCopyDemo {
    std::shared_ptr<EnemyStats> stats;
};

// Функция для демонстрации интерфейса
void EquipAndTakeOff(IEquipped& item, std::string_view player) {
    item.Equip(player);

    if (item.IsEquipped()) {
        std::cout << "Item is equipped. \n";
    }

    item.TakeOff();
}

// Функция для проверки типа
void TryEquip(BaseItem& item, std::string_view player) {
    if (auto* equipped = dynamic_cast<IEquipped*>(&item)) {
        equipped->Equip(player);
    }
    else {
        std::cout << item.Describe() << ": cannot be equipped.\n";
    }
}

int main() {
    try {
        // Массив предметов разных дочерних классов
        std::unique_ptr<BaseItem> items[] = {
            std::make_unique<Weapon>("Dull sword", 20),
            std::make_unique<Armor>("Lightweight breastplate", 30),
            std::make_unique<Consumable>("Potion", 50, EffectType::HealthRestoration),
            std::make_unique<QuestItem>("Ancient key")
        };

        // Демонстрация интерфейса
        Weapon sword("Sword", 20);
        Armor armor("Armor", 10);

        std::cout << "\n=== Interface demonstration ===\n";

        EquipAndTakeOff(sword, "Player");
        EquipAndTakeOff(armor, "Player");

        // Демонстрация раннего связывания
        std::cout << "\n=== Early binding ===\n";

        Weapon* weaponPtr = &sword;
        Armor* armorPtr = &armor;

        BaseItem* basePtr1 = weaponPtr;
        BaseItem* basePtr2 = armorPtr;

        std::cout << weaponPtr->GetKind() << "\n";
        std::cout << armorPtr->GetKind() << "\n";

        std::cout << basePtr1->GetKind() << "\n";
        std::cout << basePtr2->GetKind() << "\n";

        // Демонстрация позднего связывания
        std::cout << "\n=== Late binding ===\n";

        std::cout << basePtr1->Describe() << "\n";
        std::cout << basePtr2->Describe() << "\n";

        // Демонстрация проверки типа
        std::cout << "\n=== Dynamic cast ===\n";

        TryEquip(sword, "Player");
        TryEquip(armor, "Player");

        for (const auto& item : items) {
            TryEquip(*item, "Player");
        }

        // Демонстрация полиморфизма
        std::cout << "\n=== Item descriptions ===\n";

        for (const auto& item : items) {
            std::cout << item->Describe() << "\n";
        }

        // Демонстрация чисто виртуального метода Use()
        std::cout << "\n=== Using items ===\n";

        for (const auto& item : items) {
            item->Use();
        }

        // Демонстрация виртуального метода Clone()
        std::cout << "\n=== Cloning ===\n";

        for (const auto& item : items) {
            std::unique_ptr<BaseItem> copy = item->Clone();

            std::cout << "Original: " << item->Describe() << "\n";
            std::cout << "Copy: " << copy->Describe() << "\n";
        }

        // Демонстрация основных операций со строками.
        std::cout << "\n=== String operations ===\n";

        std::string itemName = "Ancient key";

        // Конкатенация
        std::string description = "Quest item: " + itemName;
        std::cout << "Concatenation: " << description << "\n";

        // Поиск
        std::size_t position = itemName.find("key");
        std::cout << "Find: " << position << "\n";

        // Выделение подстроки
        std::string part = itemName.substr(0, 7);
        std::cout << "Substring: " << part << "\n";

        // Сравнение
        std::string anotherName = "Ancient key";

        if (itemName == anotherName) {
            std::cout << "Names are equal\n";
        }
        else {
            std::cout << "Names are different\n";
        }

        // Демонстрация поверхностного копирования
        std::cout << "\n=== Shallow copy ===\n";

        auto stats = std::make_shared<EnemyStats>();
        stats->defense = 10;

        ShallowCopyDemo original{ stats };
        ShallowCopyDemo copy = original;

        copy.stats->defense = 50;

        std::cout << "Original defense: " << original.stats->defense << "\n";

        std::cout << "Copy defense: " << copy.stats->defense << "\n";

        // Демонстрация глубокого копирования
        std::cout << "\n=== Deep copy ===\n";

        auto enemyStats = std::make_shared<EnemyStats>();
        enemyStats->defense = 10;

        Enemy enemyOriginal("Deceased", 100, enemyStats, std::make_unique<EasyEnemyBehavior>());
        Enemy enemyCopy = enemyOriginal;

        std::cout << "Created enemies: " << Enemy::GetCreatedCount() << "\n";

        enemyCopy.SetDefense(50);

        std::cout << "Original defense: " << enemyOriginal.GetDefense() << "\n";

        std::cout << "Copy defense: " << enemyCopy.GetDefense() << "\n";

        // Демонстрация конфигурирования поведения
        std::cout << "\n===  Enemy behavior ===\n";

        Enemy easyEnemy("Easy enemy", 100, enemyStats, std::make_unique<EasyEnemyBehavior>());
        Enemy hardEnemy("Hard enemy", 100, enemyStats, std::make_unique<HardEnemyBehavior>());
        Enemy miniBoss("Mini-boss", 100, enemyStats, std::make_unique<MiniBossBehavior>());
        Enemy boss("Boss", 100, enemyStats, std::make_unique<BossBehavior>());

        std::cout << "Easy enemy damage: " << easyEnemy.CalculateDamage() << "\n";
        std::cout << "Hard enemy damage: " << hardEnemy.CalculateDamage() << "\n";
        std::cout << "Mini-boss damage: " << miniBoss.CalculateDamage() << "\n";
        std::cout << "Boss damage: " << boss.CalculateDamage() << "\n";

        // Изменение поведения во время работы программы
        std::cout << "\n=== Change enemy behavior ===\n";

        easyEnemy.SetBehavior(std::make_unique<BossBehavior>());

        std::cout << "Easy enemy new damage: " << easyEnemy.CalculateDamage() << "\n";

        // Демонстрация передачи текущего объекта инспектору
        EnemyInspector inspector;
        enemyOriginal.SendTo(inspector);

        // Демонстрация конструктора по умолчанию
        std::cout << "\n=== Default constructor ===\n";
        Enemy defaultEnemy;

        // Демонстрация конструктора перемещения
        std::cout << "\n=== Move constructor ===\n";
        Enemy movedEnemy = std::move(enemyCopy);

        // Демонстрация оператора копирующего присваивания.
        std::cout << "\n=== Copy assignment ===\n";

        Enemy assignedEnemy;
        assignedEnemy = enemyOriginal;

        std::cout << "Created enemies: " << Enemy::GetCreatedCount() << "\n";

        // Демонстрация перегрузки функций
        std::cout << "\n=== Function overloading ===\n";

        Inventory searchInventory(3);

        auto swordItem = std::make_shared<Weapon>("Sword", 20);
        auto armorItem = std::make_shared<Armor>("Armor", 10);

        searchInventory.AddItem(swordItem);
        searchInventory.AddItem(armorItem);

        // Поиск предмета по названию
        if (auto item = searchInventory.FindItem("Sword")) {
            std::cout << "Found by name: " << item->Describe() << "\n";
        }
        else {
            std::cout << "Item not found by name\n";
        }

        // Поиск предмета по индексу
        if (auto item = searchInventory.FindItem(1)) {
            std::cout << "Found by index: " << item->Describe() << "\n";
        }
        else {
            std::cout << "Item not found by index\n";
        }

        // Демонстрация перегрузки операторов
        std::cout << "\n=== Operator overloading ===\n";

        Gold reward(100);
        Gold treasure(50);

        // Сложение
        Gold total = reward + treasure;
        std::cout << "Total gold: " << total << "\n";

        // Составной оператор сложения
        total += Gold(25);
        std::cout << "After adding 25 gold: " << total << "\n";

        // Сравнение на равенство
        if (reward == treasure) {
            std::cout << "Rewards are equal\n";
        }
        else {
            std::cout << "Rewards are different\n";
        }

        // Трёхстороннее сравнение
        if (reward > treasure) {
            std::cout << "Reward is greater than treasure\n";
        }

        // Демонстрация дружественного оператора вывода
        std::cout << "\n=== Friend function ===\n";

        std::cout << "Weapon: " << sword << "\n";
        std::cout << "Armor: " << armor << "\n";

        // Демонстрация шаблонной функции
        std::cout << "\n=== Template function ===\n";

        int usedSlots = 3;
        int totalSlots = 10;

        std::cout << "Inventory capacity: " << Percent(usedSlots, totalSlots) << "%\n";

        double currentHealth = 75.0;
        double maxHealth = 100.0;

        std::cout << "Player health: " << Percent(currentHealth, maxHealth) << "%\n";

        // Демонстрация шаблонного класса
        std::cout << "\n=== Template class ===\n";

        // Хранилище оружия
        LootContainer<Weapon> weapons;

        weapons.Add(std::make_unique<Weapon>("Iron sword", 30));
        weapons.Add(std::make_unique<Weapon>("Steel axe", 45));

        std::cout << "Weapons count: " << weapons.Size() << "\n";

        weapons.ForEach([](const Weapon& weapon) {
            std::cout << weapon.Describe() << "\n";
            });

        // Хранилище брони
        LootContainer<Armor> armors;

        armors.Add(std::make_unique<Armor>("Leather armor", 15));
        armors.Add(std::make_unique<Armor>("Steel armor", 35));

        std::cout << "Armors count: " << armors.Size() << "\n";

        armors.ForEach([](const Armor& armor) {
            std::cout << armor.Describe() << "\n";
            });

        // Демонстрация обработки исключений
        std::cout << "\n=== Exception handling ===\n";

        try {
            Weapon invalidWeapon("Invalid sword", -20);
        }
        catch (const InvalidGameData& e) {
            std::cout << "Caught invalid game data: " << e.what() << "\n";
        }

        try {
            Armor invalidArmor("Invalid armor", -10);
        }
        catch (const InvalidGameData& e) {
            std::cout << "Caught invalid game data: " << e.what() << "\n";
        }

        // Демонстрация переполнения инвентаря
        std::cout << "\n=== Inventory exception ===\n";

        Inventory testInventory(1);
        auto testItem = std::make_shared<Weapon>("Test sword", 10);

        testInventory.AddItem(testItem);

        try {
            testInventory.AddItem(testItem);
        }
        catch (const InventoryFullError& e) {
            std::cout << "Caught inventory full error: " << e.what() << "\n";
        }
        catch (const std::runtime_error& e) {
            std::cout << "Caught runtime error: " << e.what() << "\n";
        }
    }

    catch (const InvalidGameData& e) {
        std::cerr << "Invalid game data: " << e.what() << "\n";
        return 1;
    }

    return 0;

}