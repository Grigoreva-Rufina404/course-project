public class MiniBossBehavior implements EnemyBehavior {
    private static final int ENEMY_DAMAGE = 98;

    @Override
    public int damageDealt() {
        return ENEMY_DAMAGE;
    }

    @Override
    public EnemyBehavior copy() {
        return new MiniBossBehavior();
    }
}
