import java.util.Objects;

public final class QuestItem extends BaseItem {

    public QuestItem(String name) {
        super(name);

        System.out.println("Создан квестовый предмет: " + name);
    }

    public QuestItem() {
        super();

        System.out.println("Создан квестовый предмет: " + name);
    }

    public QuestItem(QuestItem other) {
        super(other);
    }

    @Override
    public BaseItem copy() {
        return new QuestItem(this);
    }

    @Override
    public void use() {
        System.out.println("Вы использовали квестовый предмет: " + name);
    }

    @Override
    public boolean equals(Object obj) {
        if(this == obj) {
            return true;
        }

        if(obj == null || getClass() != obj.getClass()) {
            return false;
        }

        QuestItem other = (QuestItem) obj;
        return Objects.equals(name, other.name);
    }

    @Override
    public int hashCode() {
        return Objects.hash(name);
    }
}