public class EnemyStats {
    private int defense = 0;
    private final String description;

    public EnemyStats() {
        this.description = "Противник по умолчанию";
    }

    public EnemyStats(EnemyStats other) {
        this.defense = other.defense;
        this.description = other.description;
    }

    public int getDefense() {
        return defense;
    }

    public void setDefense(int defense) {
        this.defense = defense;
    }

    public String getDescription() {
        return description;
    }
}
