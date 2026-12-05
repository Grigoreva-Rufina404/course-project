public class HardEnemyBehavior implements EnemyBehavior {
    private static final int ENEMY_DAMAGE = 64;

    @Override
    public int damageDealt() {
        return ENEMY_DAMAGE;
    }

    @Override
    public EnemyBehavior copy() {
        return new HardEnemyBehavior();
    }
}
