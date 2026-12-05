public class Player implements AutoCloseable {
    private final String name;
    private int health;
    private final Inventory inventory;

    public Player(String name, int health, int inventoryCapacity) {
        if (name == null || name.isEmpty()) {
            throw new InvalidGameDataException("Имя игрока не может быть пустым");
        }

        if (health < 0 || health > 100) {
            throw new InvalidGameDataException("Здоровье должно быть в диапазоне от 0 до 100");
        }

        this.name = name;
        this.health = health;
      
        this.inventory = new Inventory(inventoryCapacity);

        System.out.println("Игрок создан: " + name);
    }

    public String getName() {
        return name;
    }

    public int getHealth() {
        return health;
    }

    public void takeDamage(int damage) {
        if (damage < 0) {
            throw new InvalidGameDataException("Урон не может быть отрицательным");
        }

        health = health - damage;

        System.out.println(name + " получил урон: " + damage);

        if (health < 0) {
            health = 0;
        }

        System.out.println("Здоровье игрока: " + health);
    }

    public void heal(int amount) {
        if (amount < 0) {
            throw new InvalidGameDataException("Значение лечения не может быть отрицательным");
        }

        health = health + amount;

        System.out.println(name + " получил лечение: " + amount);

        if (health > 100) {
            health = 100;
        }

        System.out.println("Здоровье игрока: " + health);
    }

    public void addItem(BaseItem item) {
        inventory.addItem(item);
    }

    public void showInventory() {
        inventory.showInventory();
    }

    @Override
    public String toString() {
        return name + ", здоровье " + health + ", " + inventory;
    }

    @Override
    public void close() {
        inventory.close();
        System.out.println("Ресурсы игрока " + name + " закрыты");
    }
}
