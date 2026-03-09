#pragma once
#include <SFML/Graphics.hpp>
#include "Bullet.hpp" 
#include <vector>
#include <string> 
#include <random> 

class Enemy;
class YellowSquareEnemy;
class GreenRhombusEnemy;
class BlueTriangleEnemy;     // Добавляем предварительное объявление
class PurpleHexagonSpawner;  // Добавляем предварительное объявление
class BluePentagonMinion;    // Добавляем предварительное объявление

class Player {
public:
    Player();

    void update(float dt, const sf::RenderWindow& window, const sf::Vector2i& mousePosUi,
        std::vector<Bullet>& bullets,
        const std::vector<Enemy>& gameEnemies,
        const std::vector<YellowSquareEnemy>& gameYellowSquares,
        const std::vector<GreenRhombusEnemy>& gameGreenRhombuses,
        const std::vector<BlueTriangleEnemy>& gameBlueTriangles,     // ДОЛЖЕН БЫТЬ
        const std::vector<PurpleHexagonSpawner>& gamePurpleSpawners, // ДОЛЖЕН БЫТЬ
        const std::vector<BluePentagonMinion>& gameBlueMinions,       // ДОЛЖЕН БЫТЬ
        sf::Time gameTime
    );
    void draw(sf::RenderWindow& window);

    sf::Vector2f getPosition() const;
    float getRadius() const;

    void takeDamage(float amount);
    bool isAlive() const;
    void heal(float amount);
    void reset();
    void recalculateStats();
    void triggerAdrenaline();

    const float BASE_SPEED = 250.f;
    const float BASE_SHOOT_COOLDOWN = 0.25f;
    const float BASE_BULLET_DAMAGE = 10.f;
    const float BASE_BULLET_SPEED = 500.f;
    const float BASE_BULLET_RADIUS = 5.f;
    const float BASE_MAX_HEALTH = 100.f;

    float speed;
    float shootCooldown;
    float currentBulletDamage;
    float currentBulletSpeed;
    float currentBulletRadius;
    float maxHealth;
    float health;

    std::vector<std::wstring> appliedUpgradeDescriptions;

    int multiShotLevel;
    bool hasHomingShots;
    float homingStrengthFactor;
    float homingDamagePenaltyFactor;
    bool hasRegeneration;
    float regenerationRate;
    float regenerationTimer;
    float regenerationMaxHealthPenalty;
    bool hasSlowingBullets;
    float slowEffectDuration;
    float slowEffectFactor;
    float slowingBulletsSpeedMultiplier;
    bool hasLifesteal;
    float lifestealFactor;
    float lifestealDamageMultiplier;
    bool hasRicochetBullets;
    int maxRicochets;
    float ricochetDamageFalloffPerBounce;
    bool hasChainLightning;
    float chainLightningChance;
    float chainLightningDamageFactor;
    float chainLightningRange;
    float chainLightningFireRateMultiplier;
    bool hasShield;
    bool shieldActive;
    float shieldCooldownTime;
    float shieldTimer;
    float shieldMaxHealthPenaltyValue;
    bool hasBerserk;
    bool berserkActive;
    float berserkDamageMultiplier;
    float berserkFireRateMultiplier;
    float berserkSpeedPenaltyFactor;
    bool hasGhostBullets;
    float ghostBulletChance;
    float ghostBulletDamageFalloffAfterPierce;

    bool hasAdrenalineRush;
    float adrenalineDuration;
    float adrenalineSpeedBonusFactor;
    float adrenalineFireRateBonusFactor;
    bool hasGlassCannon;
    bool hasLastStand;
    bool lastStandUsedThisRoom;
    bool hasShrapnelBullets;
    int shrapnelCount;
    float shrapnelDamageFactor;
    bool canUseDarkPact;
    bool hasOrbitalDefender;
    int orbitalCount;
    bool canSpawnToxicCloud;
    float toxicCloudChance;
    float toxicCloudDamagePerSecond;
    float toxicCloudDuration;
    float toxicCloudRadius;
    bool hasLootMagnet;
    bool hasExplosiveBullets;
    float explosiveBulletDirectHitMultiplier;
    float explosiveBulletAoERadius;
    float explosiveBulletAoEDamageFactor;
    bool hasIceTrail;
    float iceTrailSlowFactor;
    float iceTrailDuration;
    float iceTrailSelfSlowFactor;

private:
    sf::CircleShape shape;
    sf::CircleShape shieldShape;
    float shootTimer_internal;

    sf::RectangleShape healthBarBack;
    sf::RectangleShape healthBarFront;

    float adrenalineActiveTimer;

    void updateHealthBar();
    void updateShield(float dt);
    void applyBerserkEffects(bool activate);
    void updateAdrenaline(float dt);
};