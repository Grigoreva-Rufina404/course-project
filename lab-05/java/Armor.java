public final class Armor extends BaseItem implements Equippable {
    private final int defense;
    private boolean equipped = false;

    public Armor(String name, int defense) {
        super(name);

        if (defense < 0) {
            throw new InvalidGameDataException("Защита брони не может быть отрицательной");
        }
        this.defense = defense;

        System.out.println("Создана броня: " + name);
    }

    public Armor() {
        super();
        this.defense = 5;

        System.out.println("Создана броня: " + name);
    }

    // Конструктор копирования
    public Armor(Armor other) {
        super(other);
        this.defense = other.defense;
        this.equipped = other.equipped;
    }

    @Override
    public BaseItem copy() {
        return new Armor(this);
    }
    
    public static String getKind() {
        return "Броня";
    }

    @Override
    public void use() {
        System.out.println("Вы использовали броню: " + name);
        System.out.println("Броня даёт защиту: " + defense);
    }

    @Override
    public String describe() {
        return super.describe() + ", защита: " + defense;
    }

    @Override
    public void equip(String player) {
        equipped = true;
        System.out.println(player + " надел броню: " + name);
    }

    @Override
    public void takeOff() {
        equipped = false;
        System.out.println("Броня снята: " + name);
    }

    @Override
    public boolean isEquipped() {
        return equipped;
    }
}
