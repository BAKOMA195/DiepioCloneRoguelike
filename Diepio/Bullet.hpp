#pragma once
#include <SFML/Graphics.hpp>
#include <vector> 

class Enemy;
class YellowSquareEnemy;
class GreenRhombusEnemy;
class BlueTriangleEnemy;    // Предварительное объявление
class PurpleHexagonSpawner; // Предварительное объявление
class BluePentagonMinion;   // Предварительное объявление

class Bullet {
public:
    Bullet(sf::Vector2f pos, sf::Vector2f dir,
        float initialDamageVal, float speedVal, float radiusVal,
        bool homing, float homingStrFactor,
        bool slowing, float slowDur, float slowFact,
        bool ricocheting, int maxRicochetCount, float ricochetDmgFalloff,
        bool chaining, float chainChance, float chainDmgFactor, float chainRange,
        bool ghosting, float ghostChance, float ghostDmgFalloff,
        bool explosive, float exploAoERadius, float exploAoEDmgFactor,
        bool shrapnel, int shrapnelNum, float shrapnelDmgFact,
        const std::vector<Enemy>* regularEnemies,
        const std::vector<YellowSquareEnemy>* squareEnemies,
        const std::vector<GreenRhombusEnemy>* rhombusEnemies,
        const std::vector<BlueTriangleEnemy>* triangleEnemies,    // НОВЫЙ ПАРАМЕТР
        const std::vector<PurpleHexagonSpawner>* spawnerEnemies,  // НОВЫЙ ПАРАМЕТР
        const std::vector<BluePentagonMinion>* minionEnemies      // НОВЫЙ ПАРАМЕТР
    );

    void update(float dt, const sf::RenderWindow& window,
        // Эти параметры больше не нужны, если Bullet не модифицирует врагов напрямую
        std::vector<Enemy>& gameEnemies_unused,
        std::vector<YellowSquareEnemy>& gameYellowSquares_unused,
        std::vector<GreenRhombusEnemy>& gameGreenRhombuses_unused,
        std::vector<BlueTriangleEnemy>& gameBlueTriangles_unused,    // НОВЫЙ ПАРАМЕТР (пока unused)
        std::vector<PurpleHexagonSpawner>& gamePurpleSpawners_unused, // НОВЫЙ ПАРАМЕТР (пока unused)
        std::vector<BluePentagonMinion>& gameBlueMinions_unused       // НОВЫЙ ПАРАМЕТР (пока unused)
    );
    void draw(sf::RenderWindow& window);
    bool isOffscreen(const sf::RenderWindow& window);
    bool shouldBeRemoved() const;

    sf::Vector2f getPosition() const { return shape.getPosition(); }
    float getRadius() const { return shape.getRadius(); }
    float getDamage() const { return currentDamage; }

    bool causesSlow() const { return canSlow; }
    float getSlowDuration() const { return slowDuration; }
    float getSlowFactor() const { return slowFactor; }

    bool canChainLightning() const { return canChain; }
    float getChainChance() const { return chainLightningChance; }
    float getChainDamageFactor() const { return chainLightningDmgFactor; }
    float getChainRange() const { return chainLightningScanRange; }
    bool hasChainedAlready() const { return hasChained; }
    void setChained() { hasChained = true; }

    bool canRicochetBullet() const { return canRicochet; }
    int getRicochetCount() const { return ricochetCount; }
    int getMaxRicochetsAllowed() const { return maxRicochetsAllowed; }

    bool canPierce() const { return isGhostBullet; }
    float getPierceChance() const { return ghostPierceChance; }
    bool hasPiercedOnce() const { return piercedOnce; }
    void setPierced();

    bool isExplosive() const { return isExplosiveBullet; }
    float getExplosiveAoERadius() const { return explosiveAoERadius_bullet; }
    float getExplosiveAoEDamageFactor() const { return explosiveAoEDamageFactor_bullet; }

    bool createsShrapnel() const { return spawnsShrapnel; }
    int getShrapnelCount() const { return shrapnelNumber_bullet; }
    float getShrapnelDamageFactor() const { return shrapnelDamageFactor_bullet; }

private:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float initialDamage;
    float currentDamage;
    float currentBulletSpeed;
    bool toBeRemoved;

    bool isHoming;
    float homingStrength;
    bool canSlow;
    float slowDuration;
    float slowFactor;
    bool canRicochet;
    int ricochetCount;
    int maxRicochetsAllowed;
    float damageFalloffPerRicochet_bullet;
    bool canChain;
    float chainLightningChance;
    float chainLightningDmgFactor;
    float chainLightningScanRange;
    bool hasChained;
    bool isGhostBullet;
    float ghostPierceChance;
    bool piercedOnce;
    float damageFalloffAfterPierce_bullet;
    bool isExplosiveBullet;
    float explosiveAoERadius_bullet;
    float explosiveAoEDamageFactor_bullet;
    bool spawnsShrapnel;
    int shrapnelNumber_bullet;
    float shrapnelDamageFactor_bullet;

    const std::vector<Enemy>* pRegularEnemies_const;
    const std::vector<YellowSquareEnemy>* pSquareEnemies_const;
    const std::vector<GreenRhombusEnemy>* pRhombusEnemies_const;
    const std::vector<BlueTriangleEnemy>* pTriangleEnemies_const;    // НОВЫЙ
    const std::vector<PurpleHexagonSpawner>* pSpawnerEnemies_const;  // НОВЫЙ
    const std::vector<BluePentagonMinion>* pMinionEnemies_const;     // НОВЫЙ
};