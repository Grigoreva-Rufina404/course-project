public class EnemyInspector {
    public void inspect(Enemy enemy) {
        System.out.println("Противник получен. Урон: " + enemy.calculateDamage());
    }
}
