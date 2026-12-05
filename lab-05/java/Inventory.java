public class Inventory implements AutoCloseable {
    private final BaseItem[] items;
    private int count = 0;
    private boolean closed = false;

    public Inventory(int capacity) {
        if (capacity <= 0) {
            throw new InvalidGameDataException("Вместимость должна быть положительной");
        }
        items = new BaseItem[capacity];

        System.out.println("Инвентарь создан");
    }

    public void addItem(BaseItem item) {
        checkOpen();

        if (item == null) {
            throw new InvalidGameDataException("Предмет не может быть null");
        }

        if (count >= items.length) {
            throw new InventoryFullException("Инвентарь заполнен");
        }

        items[count] = item;
        count++;
        System.out.println("Предмет добавлен в инвентарь: " + item.getName());
    }

    public void removeItem() {
        checkOpen();

        if (count == 0) {
            throw new InvalidGameDataException("Нельзя убрать предмет из пустого инвентаря");
        }

        count--;
        items[count] = null;
        System.out.println("Предмет убран из инвентаря.");
    }

    public void showInventory() {
        checkOpen();

        for (int i = 0; i < count; i++) {
            items[i].inspect();
        }
    }

    @Override
    public String toString() {
        if (closed) {
            return "Инвентарь (закрыт)";
        }
        StringBuilder sb = new StringBuilder("Инвентарь (" + count + "/" + items.length + ")");
        for (int i = 0; i < count; i++) {
            sb.append(i == 0 ? ": " : ", ").append(items[i]);
        }
        return sb.toString();
    }

    private void checkOpen() {
        if (closed) {
            throw new IllegalStateException("Инвентарь уже закрыт");
        }
    }

    @Override
    public void close() {
        if (!closed) {
            for (int i = 0; i < count; i++) {
                items[i] = null;
            }
            count = 0;
            closed = true;
            System.out.println("Ресурс Inventory закрыт");
        }
    }
}
