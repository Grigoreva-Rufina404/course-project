public class Weapon extends BaseItem implements Equippable {
    private final int damage;
    private boolean equipped = false;

    public Weapon(String name, int damage) {
        super(name);

        if (damage < 0) {
            throw new InvalidGameDataException("Урон оружия не может быть отрицательным");
        }
        this.damage = damage;

        System.out.println("Создано оружие: " + name);
    }

    public Weapon() {
        super();
        this.damage = 5;

        System.out.println("Создано оружие: " + name);
    }

    @Override
    public void use() {
        System.out.println("Вы использовали оружие: " + name);
        System.out.println("Нанесён урон: " + damage);
    }

    @Override
    public String describe() {
        return super.describe() + ", урон: " + damage;
    }

    public Weapon(Weapon other) {
        super(other);
        this.damage = other.damage;
        this.equipped = other.equipped;
    }

    @Override
    public BaseItem copy() {
        return new Weapon(this);
    }

    public static String getKind() {
        return "Оружие";
    }

    @Override
    public void equip(String player) {
        equipped = true;
        System.out.println(player + " взял в руки оружие: " + name);
    }

    @Override
    public void takeOff() {
        equipped = false;
        System.out.println("Оружие убрано: " + name);
    }

    @Override
    public boolean isEquipped() {
        return equipped;
    }

    public int getDamage() {
        return damage;
    }
}