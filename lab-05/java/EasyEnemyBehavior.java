public class EasyEnemyBehavior implements EnemyBehavior {
    private static final int ENEMY_DAMAGE = 25;

    @Override
    public int damageDealt() {
        return ENEMY_DAMAGE;
    }

    @Override
    public EnemyBehavior copy() {
        return new EasyEnemyBehavior();
    }
}
