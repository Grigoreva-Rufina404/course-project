public class Enemy {
    private final String name;
    private final int health;
    private final EnemyStats stats;
    private EnemyBehavior behavior;

    private static int createdCount = 0;

    public Enemy(String name, int health, EnemyStats stats, EnemyBehavior behavior) {
        if (name == null || name.isEmpty()) {
            throw new InvalidGameDataException("Имя противника не может быть пустым");
        }
        if (health < 0) {
            throw new InvalidGameDataException("Здоровье противника не может быть отрицательным");
        }
        if (stats == null) {
            throw new InvalidGameDataException("Характеристики противника не могут быть null");
        }
        if (behavior == null) {
            throw new InvalidGameDataException("Поведение противника не может быть null");
        }

        this.name = name;
        this.health = health;
        this.stats = stats;
        this.behavior = behavior;

        createdCount++;

        System.out.println("Создан противник: " + name);
    }

    public Enemy() {
        this.name = "Противник по умолчанию";
        this.health = 100;
        this.stats = new EnemyStats();
        this.behavior = new EasyEnemyBehavior();

        createdCount++;

        System.out.println("Создан противник: " + name);
    }

    public Enemy(Enemy other) {
        this.name = other.name;
        this.health = other.health;
        this.stats = new EnemyStats(other.stats);
        this.behavior = other.behavior.copy();

        createdCount++;

        System.out.println("Противник скопирован: " + name);
    }

    public void sendTo(EnemyInspector inspector) {
        inspector.inspect(this);
    }

    public static int getCreatedCount() {
        return createdCount;
    }

    public void setBehavior(EnemyBehavior behavior) {
        if (behavior == null) {
            throw new InvalidGameDataException("Поведение противника не может быть null");
        }
        this.behavior = behavior;
    }

    public int calculateDamage() {
        return behavior.damageDealt();
    }

    public void setDefense(int defense) {
        if (defense < 0) {
            throw new InvalidGameDataException("Защита противника не может быть отрицательной");
        }
        stats.setDefense(defense);
    }

    public int getDefense() {
        return stats.getDefense();
    }
}
