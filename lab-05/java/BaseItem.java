
public abstract class BaseItem implements Comparable<BaseItem> {
    protected final String name;

    protected BaseItem(String name) {
        if (name == null || name.isEmpty()) {
            throw new InvalidGameDataException("Название предмета не может быть пустым");
        }

        this.name = name;

        System.out.println("Создан объект: " + name);
    }

    protected BaseItem() {
        this("Объект по умолчанию");
    }

    protected BaseItem(BaseItem other) {
        this.name = other.name;
    }

    public String getName() {
        return name;
    }
    
    public static String getKind() {
        return "Базовый предмет";
    }

    @Override
    public int compareTo(BaseItem other) {
        return name.compareTo(other.name);
    }

    public abstract void use();

    public abstract BaseItem copy();

    public String describe() {
        return "Предмет: " + name;
    }

    public void inspect() {
        System.out.println(describe());
    }

    @Override
    public String toString() {
        return describe();
    }
}

