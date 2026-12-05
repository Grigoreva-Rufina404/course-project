public class BossBehavior implements EnemyBehavior {
    private static final int ENEMY_DAMAGE = 145;

    @Override
    public int damageDealt() {
        return ENEMY_DAMAGE;
    }

    @Override
    public EnemyBehavior copy() {
        return new BossBehavior();
    }
}
