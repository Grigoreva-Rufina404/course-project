public class Consumable extends BaseItem {
    private final int effect;
    private final EffectType type;

    public Consumable(String name, int effect, EffectType type) {
        super(name);

        if (effect < 0) {
            throw new InvalidGameDataException("Эффект расходного предмета не может быть отрицательным");
        }
        this.effect = effect;

        this.type = type;

        System.out.println("Создан расходный предмет: " + name);
    }

    public Consumable() {
        super();
        this.effect = 0;
        this.type = EffectType.HEALTH_RESTORATION;

        System.out.println("Создан расходный предмет: " + name);
    }

    public Consumable(Consumable other) {
        super(other);
        this.effect = other.effect;
        this.type = other.type;
    }

    @Override
    public BaseItem copy() {
        return new Consumable(this);
    }

    private static String effectTypeToString(EffectType type) {
        switch (type) {
            case HEALTH_RESTORATION:
                return "Восстановление здоровья";
            case DEAL_DAMAGE:
                return "Нанесение урона";
            case INCREASE_ATTACK:
                return "Увеличение атаки";
            case DECREASE_ATTACK:
                return "Уменьшение атаки";
            default:
                return "Неизвестный эффект";
        }
    }

    @Override
    public void use() {
        System.out.println("Вы использовали расходный предмет: " + name);
        System.out.println("Эффект: " + effectTypeToString(type) + " " + effect);
    }

    @Override
    public String describe(){
        return "Расходный предмет: " + name + ", эффект: " + effectTypeToString(type) + ", значение: " + effect;
    }
}