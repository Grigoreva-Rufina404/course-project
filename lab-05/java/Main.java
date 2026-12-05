import java.lang.ref.WeakReference;
import java.util.Arrays;

public class Main {

    private static class ShallowCopyDemo {
        private final EnemyStats stats;

        ShallowCopyDemo(EnemyStats stats) {
            this.stats = stats;
        }
    }

    static void equipAndTakeOff(Equippable item, String player) {
        item.equip(player);

        if (item.isEquipped()) {
            System.out.println("Предмет надет.");
        }

        item.takeOff();
    }

    static void tryEquip(BaseItem item, String player) {
        if (item instanceof Equippable equippable) {
            equippable.equip(player);
        } else {
            System.out.println(item.describe() + ": нельзя надеть.");
        }
    }

    static void tryAddItem(Inventory inventory, BaseItem item) {
        try {
            inventory.addItem(item);
        } catch (InventoryFullException e) {
            System.out.println("Перехвачено: " + e.getMessage() + " — предмет не добавлен");
        } catch (RuntimeException e) {
            System.out.println("Ошибка времени выполнения: " + e.getMessage());
        } finally {
            System.out.println("Попытка добавить «" + item.getName() + "» завершена");
        }
    }

    public static void main(String[] args) {
        try {
            run();
        } catch (InvalidGameDataException e) {
            System.err.println("Некорректные данные: " + e.getMessage());
            System.exit(1);
        } catch (RuntimeException e) {
            System.err.println("Непредвиденная ошибка: " + e.getMessage());
            System.exit(1);
        }
    }

    private static void run() {
        BaseItem sword1 = new Weapon("Ржавый меч", 5);
        BaseItem sword2 = new Weapon("Острый клинок", 30);
        BaseItem potion = new Consumable("Зелье регенерации", 50, EffectType.HEALTH_RESTORATION);
        BaseItem book = new QuestItem("Сказания о Безголовом");

        System.out.println();
        System.out.println("=== Композиция, агрегация, проверка правил ===");

        try (Player player = new Player("Иван", 100, 3)) {
            player.addItem(sword1);
            player.addItem(sword2);
            player.addItem(potion);

            System.out.println(player);

            try {
                player.addItem(book);
            } catch (InventoryFullException e) {
                System.out.println("Перехвачено: " + e.getMessage() + " — предмет не добавлен");
            }
            player.showInventory();

            player.takeDamage(40);
            player.heal(20);
            player.takeDamage(120);
            player.heal(180);
        }

        System.out.println("Блок try-with-resources завершён, ресурсы освобождены.");

        book.inspect();
        sword2.use();

        System.out.println();
        System.out.println("=== Ссылки и копии ===");

        Player first = new Player("Рыцарь", 100, 1);
        Player second = first;
        second.takeDamage(30);
        System.out.println("Через first: " + first);
        System.out.println("first == second: " + (first == second));
        first.close();

        System.out.println();
        System.out.println("=== Демонстрация интерфейса ===");

        Weapon sword = new Weapon("Меч", 20);
        Armor armor = new Armor("Броня", 10);

        equipAndTakeOff(sword, "Игрок");
        equipAndTakeOff(armor, "Игрок");

        System.out.println();
        System.out.println("=== Раннее связывание ===");

        BaseItem baseSword = sword;
        BaseItem baseArmor = armor;

        System.out.println(Weapon.getKind());
        System.out.println(Armor.getKind());
        System.out.println(baseSword.getKind());
        System.out.println(baseArmor.getKind());

        System.out.println();
        System.out.println("=== Позднее связывание ===");

        System.out.println(baseSword.describe());
        System.out.println(baseArmor.describe());

        System.out.println();
        System.out.println("=== Проверка типа (instanceof) ===");

        BaseItem[] items = {
            new Weapon("Тупой меч", 20),
            new Armor("Лёгкий нагрудник", 30),
            new Consumable("Зелье", 50, EffectType.HEALTH_RESTORATION),
            new QuestItem("Древний ключ")
        };

        tryEquip(sword, "Игрок");
        tryEquip(armor, "Игрок");

        for (BaseItem item : items) {
            tryEquip(item, "Игрок");
        }

        System.out.println();
        System.out.println("=== Описания предметов ===");

        for (BaseItem item : items) {
            System.out.println(item.describe());
        }

        System.out.println();
        System.out.println("=== Использование предметов ===");

        for (BaseItem item : items) {
            item.use();
        }

        System.out.println();
        System.out.println("=== Копирование предметов ===");

        for (BaseItem item : items) {
            BaseItem copy = item.copy();

            System.out.println("Оригинал: " + item.describe());
            System.out.println("Копия: " + copy.describe());
        }

        System.out.println();
        System.out.println("=== Сортировка (Comparable) ===");

        Arrays.sort(items);
        for (BaseItem item : items) {
            System.out.println(item.getName());
        }

        System.out.println();
        System.out.println("=== Операции со строками ===");

        String itemName = "Ancient key";

        String description = "Quest item: " + itemName;
        System.out.println("Конкатенация: " + description);

        int position = itemName.indexOf("key");
        System.out.println("Поиск: " + position);

        String part = itemName.substring(0, 7);
        System.out.println("Подстрока: " + part);

        String anotherName = "Ancient key";

        if (itemName.equals(anotherName)) {
            System.out.println("Названия равны");
        } else {
            System.out.println("Названия разные");
        }

        System.out.println();
        System.out.println("=== Поверхностное копирование ===");

        EnemyStats stats = new EnemyStats();
        stats.setDefense(10);

        ShallowCopyDemo original = new ShallowCopyDemo(stats);
        ShallowCopyDemo copy = new ShallowCopyDemo(original.stats);

        copy.stats.setDefense(50);

        System.out.println("Защита оригинала: " + original.stats.getDefense());
        System.out.println("Защита копии: " + copy.stats.getDefense());

        System.out.println();
        System.out.println("=== Глубокое копирование ===");

        EnemyStats enemyStats = new EnemyStats();
        enemyStats.setDefense(10);

        Enemy enemyOriginal = new Enemy("Покойник", 100, enemyStats, new EasyEnemyBehavior());
        Enemy enemyCopy = new Enemy(enemyOriginal);

        System.out.println("Создано противников: " + Enemy.getCreatedCount());

        enemyCopy.setDefense(50);

        System.out.println("Защита оригинала: " + enemyOriginal.getDefense());
        System.out.println("Защита копии: " + enemyCopy.getDefense());

        System.out.println();
        System.out.println("=== Поведение противников ===");

        Enemy easyEnemy = new Enemy("Лёгкий противник", 100, enemyStats, new EasyEnemyBehavior());
        Enemy hardEnemy = new Enemy("Сложный противник", 100, enemyStats, new HardEnemyBehavior());
        Enemy miniBoss = new Enemy("Мини-босс", 100, enemyStats, new MiniBossBehavior());
        Enemy boss = new Enemy("Босс", 100, enemyStats, new BossBehavior());

        System.out.println("Урон лёгкого противника: " + easyEnemy.calculateDamage());
        System.out.println("Урон сложного противника: " + hardEnemy.calculateDamage());
        System.out.println("Урон мини-босса: " + miniBoss.calculateDamage());
        System.out.println("Урон босса: " + boss.calculateDamage());

        System.out.println();
        System.out.println("=== Смена поведения во время работы ===");

        easyEnemy.setBehavior(new BossBehavior());

        System.out.println("Новый урон лёгкого противника: " + easyEnemy.calculateDamage());
        
        EnemyInspector inspector = new EnemyInspector();
        enemyOriginal.sendTo(inspector);

        System.out.println();
        System.out.println("=== Конструктор по умолчанию ===");
        Enemy defaultEnemy = new Enemy();

        System.out.println("Создано противников: " + Enemy.getCreatedCount());

        System.out.println();
        System.out.println("=== Сравнение объектов ===");

        QuestItem key1 = new QuestItem("Древний ключ");
        QuestItem key2 = new QuestItem("Древний ключ");
        QuestItem key3 = new QuestItem("Волшебная книга");

        System.out.println("key1 == key2: " + (key1 == key2));
        System.out.println("key1.equals(key2): " + key1.equals(key2));
        System.out.println("key1.equals(key3): " + key1.equals(key3));

        System.out.println("Хеш key1: " + key1.hashCode());
        System.out.println("Хеш key2: " + key2.hashCode());

        System.out.println();
        System.out.println("=== Обработка исключений ===");

        try {
            new Weapon("Негодный меч", -20);
        } catch (InvalidGameDataException e) {
            System.out.println("Перехвачено: " + e.getMessage());
        }

        try {
            new Armor("Негодная броня", -10);
        } catch (InvalidGameDataException e) {
            System.out.println("Перехвачено: " + e.getMessage());
        }

        System.out.println();
        System.out.println("=== Переполнение инвентаря и finally ===");

        try (Inventory testInventory = new Inventory(1)) {
            tryAddItem(testInventory, new Weapon("Тестовый меч", 10));
            tryAddItem(testInventory, new Weapon("Лишний меч", 10));
        }

        System.out.println();
        System.out.println("=== Сборщик мусора ===");

        BaseItem temp = new Weapon("Временный предмет", 1);
        WeakReference<BaseItem> watcher = new WeakReference<>(temp);
        System.out.println("Объект жив: " + (watcher.get() != null));

        temp = null;
        System.out.println("Ссылок не осталось, но GC ещё не вызывали: "
                + (watcher.get() != null));

        System.gc();
        System.out.println("После System.gc(): " + (watcher.get() != null));
    }
}
