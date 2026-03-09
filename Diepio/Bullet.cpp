#include "Bullet.hpp"
#include "Enemy.hpp"             
#include "YellowSquareEnemy.hpp" 
#include "GreenRhombusEnemy.hpp" 
#include "BlueTriangleEnemy.hpp"   // ¬ключаем дл€ доступа к isAlive/getPosition
#include "PurpleHexagonSpawner.hpp"
#include "BluePentagonMinion.hpp"
#include <cmath> 
#include <algorithm> 
#include <cstdlib>   

Bullet::Bullet(sf::Vector2f pos, sf::Vector2f dir,
    float initialDamageVal, float speedVal, float radiusVal,
    bool homing, float homingStrFactor,
    bool slowing, float slowDur, float slowFact,
    bool ricocheting, int maxRicochetCount, float ricochetDmgFalloff,
    bool chaining, float chainChance, float chainDmgFactor, float chainRange,
    bool ghosting, float ghostCh, float ghostDmgFalloff,
    bool explosive, float exploAoERadius, float exploAoEDmgFactor,
    bool shrapnel, int shrapnelNum, float shrapnelDmgFact,
    const std::vector<Enemy>* regularEnemies,
    const std::vector<YellowSquareEnemy>* squareEnemies,
    const std::vector<GreenRhombusEnemy>* rhombusEnemies,
    const std::vector<BlueTriangleEnemy>* triangleEnemies,
    const std::vector<PurpleHexagonSpawner>* spawnerEnemies,
    const std::vector<BluePentagonMinion>* minionEnemies
)
{
    this->initialDamage = initialDamageVal;
    this->currentDamage = initialDamageVal;
    shape.setRadius(radiusVal);
    shape.setOrigin(radiusVal, radiusVal);
    shape.setFillColor(sf::Color::Yellow);
    if (slowing) shape.setFillColor(sf::Color(0, 200, 200));
    if (ricocheting && maxRicochetCount > 0) {
        shape.setOutlineThickness(2.f);
        shape.setOutlineColor(sf::Color::Magenta);
    }
    if (chaining) shape.setFillColor(sf::Color(150, 50, 250));
    if (ghosting) {
        sf::Color ghostColor = sf::Color(220, 220, 255, 150);
        shape.setFillColor(ghostColor);
    }
    if (explosive) {
        shape.setFillColor(sf::Color(255, 140, 0));
    }
    if (shrapnel) {
        shape.setOutlineColor(sf::Color(128, 128, 128));
        if (shape.getOutlineThickness() < 1.f) shape.setOutlineThickness(1.f);
    }

    shape.setPosition(pos);
    this->currentBulletSpeed = speedVal;
    velocity = dir * currentBulletSpeed;
    toBeRemoved = false;
    isHoming = homing;
    homingStrength = 0.015f * homingStrFactor;
    canSlow = slowing;
    slowDuration = slowDur;
    slowFactor = slowFact;
    canRicochet = ricocheting;
    ricochetCount = 0;
    maxRicochetsAllowed = maxRicochetCount;
    damageFalloffPerRicochet_bullet = ricochetDmgFalloff;
    canChain = chaining;
    chainLightningChance = chainChance;
    chainLightningDmgFactor = chainDmgFactor;
    chainLightningScanRange = chainRange;
    hasChained = false;
    isGhostBullet = ghosting;
    ghostPierceChance = ghostCh;
    piercedOnce = false;
    damageFalloffAfterPierce_bullet = ghostDmgFalloff;
    isExplosiveBullet = explosive;
    explosiveAoERadius_bullet = exploAoERadius;
    explosiveAoEDamageFactor_bullet = exploAoEDmgFactor;
    spawnsShrapnel = shrapnel;
    shrapnelNumber_bullet = shrapnelNum;
    shrapnelDamageFactor_bullet = shrapnelDmgFact;

    pRegularEnemies_const = regularEnemies;
    pSquareEnemies_const = squareEnemies;
    pRhombusEnemies_const = rhombusEnemies;
    pTriangleEnemies_const = triangleEnemies; // —охран€ем новые указатели
    pSpawnerEnemies_const = spawnerEnemies;
    pMinionEnemies_const = minionEnemies;
}

void Bullet::update(float dt, const sf::RenderWindow& window,
    std::vector<Enemy>& gameEnemies_unused,
    std::vector<YellowSquareEnemy>& gameYellowSquares_unused,
    std::vector<GreenRhombusEnemy>& gameGreenRhombuses_unused,
    std::vector<BlueTriangleEnemy>& gameBlueTriangles_unused,
    std::vector<PurpleHexagonSpawner>& gamePurpleSpawners_unused,
    std::vector<BluePentagonMinion>& gameBlueMinions_unused
) {
    (void)gameEnemies_unused;
    (void)gameYellowSquares_unused;
    (void)gameGreenRhombuses_unused;
    (void)gameBlueTriangles_unused;
    (void)gamePurpleSpawners_unused;
    (void)gameBlueMinions_unused;


    if (toBeRemoved) return;

    if (isHoming) {
        sf::Vector2f targetPos = { -10000.f, -10000.f };
        float minDistanceSq = -1.f;
        auto findClosestTarget = [&](const auto* enemyVector) {
            if (!enemyVector) return;
            for (const auto& enemy : *enemyVector) {
                if (enemy.isAlive()) {
                    sf::Vector2f enemyPos = enemy.getPosition();
                    sf::Vector2f toEnemy = enemyPos - shape.getPosition();
                    float distSq = toEnemy.x * toEnemy.x + toEnemy.y * toEnemy.y;
                    float homingDetectionRadius = 150.f + 100.f * (std::max(0.f, homingStrength / 0.015f - 1.0f));
                    if (homingDetectionRadius < 150.f) homingDetectionRadius = 150.f;
                    float homingDetectionRadiusSq = homingDetectionRadius * homingDetectionRadius;
                    if (distSq < homingDetectionRadiusSq) {
                        if (minDistanceSq < 0 || distSq < minDistanceSq) {
                            minDistanceSq = distSq;
                            targetPos = enemyPos;
                        }
                    }
                }
            }
            };
        findClosestTarget(pRegularEnemies_const);
        findClosestTarget(pSquareEnemies_const);
        findClosestTarget(pRhombusEnemies_const);
        findClosestTarget(pTriangleEnemies_const);   // »щем среди новых
        findClosestTarget(pSpawnerEnemies_const);
        findClosestTarget(pMinionEnemies_const);


        if (minDistanceSq >= 0) {
            sf::Vector2f desiredDir = targetPos - shape.getPosition();
            float len = std::sqrt(desiredDir.x * desiredDir.x + desiredDir.y * desiredDir.y);
            if (len > 0) {
                desiredDir /= len;
                sf::Vector2f currentDir = velocity;
                float currentDirLen = std::sqrt(currentDir.x * currentDir.x + currentDir.y * currentDir.y);
                if (currentDirLen > 0) currentDir /= currentDirLen;
                else currentDir = desiredDir;
                sf::Vector2f interpolatedDir = currentDir + (desiredDir - currentDir) * homingStrength * (60.f * dt);
                float interpolatedDirLen = std::sqrt(interpolatedDir.x * interpolatedDir.x + interpolatedDir.y * interpolatedDir.y);
                if (interpolatedDirLen > 0) interpolatedDir /= interpolatedDirLen;
                else interpolatedDir = desiredDir;
                velocity = interpolatedDir * currentBulletSpeed;
            }
        }
    }

    shape.move(velocity * dt);

    if (canRicochet && ricochetCount < maxRicochetsAllowed) {
        sf::Vector2f pos = shape.getPosition();
        float r = shape.getRadius();
        sf::Vector2u windowSize = window.getSize();
        bool bouncedThisFrame = false;
        if ((pos.x - r <= 0 && velocity.x < 0)) { velocity.x *= -1; pos.x = r + 0.1f; bouncedThisFrame = true; }
        else if ((pos.x + r >= windowSize.x && velocity.x > 0)) { velocity.x *= -1; pos.x = windowSize.x - r - 0.1f; bouncedThisFrame = true; }
        if ((pos.y - r <= 0 && velocity.y < 0)) { velocity.y *= -1; pos.y = r + 0.1f; bouncedThisFrame = true; }
        else if ((pos.y + r >= windowSize.y && velocity.y > 0)) { velocity.y *= -1; pos.y = windowSize.y - r - 0.1f; bouncedThisFrame = true; }
        if (bouncedThisFrame) {
            ricochetCount++;
            currentDamage *= damageFalloffPerRicochet_bullet;
            currentDamage = std::max(1.0f, currentDamage);
            shape.setPosition(pos);
        }
    }
    if (isOffscreen(window) && (!canRicochetBullet() || ricochetCount >= maxRicochetsAllowed)) {
        toBeRemoved = true;
    }
}

void Bullet::setPierced() {
    piercedOnce = true;
    currentDamage *= damageFalloffAfterPierce_bullet;
    currentDamage = std::max(1.0f, currentDamage);
}

void Bullet::draw(sf::RenderWindow& window) { if (toBeRemoved) return; window.draw(shape); }
bool Bullet::isOffscreen(const sf::RenderWindow& window) {
    if (canRicochetBullet() && ricochetCount < maxRicochetsAllowed) return false;
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2u size = window.getSize();
    float radius = shape.getRadius();
    return pos.x + radius < 0 || pos.y + radius < 0 || pos.x - radius > size.x || pos.y - radius > size.y;
}
bool Bullet::shouldBeRemoved() const { return toBeRemoved; }