#include "Player.hpp"
#define _USE_MATH_DEFINES 
#include <cmath> 
#include <algorithm> 
#include <iostream>  

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include "Game.hpp"

Player::Player() {
    shape.setRadius(25.f);
    shape.setOrigin(25.f, 25.f);
    shape.setFillColor(sf::Color::Cyan);

    multiShotLevel = 0;
    hasHomingShots = false;
    homingStrengthFactor = 0.f;
    homingDamagePenaltyFactor = 0.9f;
    hasRegeneration = false;
    regenerationRate = 0.f;
    regenerationTimer = 0.f;
    regenerationMaxHealthPenalty = 10.f;
    hasSlowingBullets = false;
    slowEffectDuration = 2.5f;
    slowEffectFactor = 0.6f;
    slowingBulletsSpeedMultiplier = 0.9f;
    hasLifesteal = false;
    lifestealFactor = 0.f;
    lifestealDamageMultiplier = 0.9f;
    hasRicochetBullets = false;
    maxRicochets = 0;
    ricochetDamageFalloffPerBounce = 0.8f;
    hasChainLightning = false;
    chainLightningChance = 0.f;
    chainLightningDamageFactor = 0.4f;
    chainLightningRange = 180.f;
    chainLightningFireRateMultiplier = 1.1f;
    hasShield = false;
    shieldActive = false;
    shieldCooldownTime = 12.0f;
    shieldTimer = 0.f;
    shieldMaxHealthPenaltyValue = 20.f;
    hasBerserk = false;
    berserkActive = false;
    berserkDamageMultiplier = 1.75f;
    berserkFireRateMultiplier = 0.6f;
    berserkSpeedPenaltyFactor = 0.85f;
    hasGhostBullets = false;
    ghostBulletChance = 0.f;
    ghostBulletDamageFalloffAfterPierce = 0.65f;

    hasAdrenalineRush = false;
    adrenalineDuration = 5.0f;
    // adrenalineTimer = 0.f; // Инициализируется в reset и конструкторе через reset
    adrenalineSpeedBonusFactor = 1.20f;
    adrenalineFireRateBonusFactor = 0.85f;
    adrenalineActiveTimer = 0.f;

    hasGlassCannon = false;
    hasLastStand = false;
    lastStandUsedThisRoom = false;
    hasShrapnelBullets = false;
    shrapnelCount = 4;
    shrapnelDamageFactor = 0.25f;
    canUseDarkPact = false;
    hasOrbitalDefender = false;
    orbitalCount = 0;
    canSpawnToxicCloud = false;
    toxicCloudChance = 0.0f;
    toxicCloudDamagePerSecond = 5.0f;
    toxicCloudDuration = 3.0f;
    toxicCloudRadius = 75.f;
    hasLootMagnet = false;
    hasExplosiveBullets = false;
    explosiveBulletDirectHitMultiplier = 0.75f;
    explosiveBulletAoERadius = 50.f;
    explosiveBulletAoEDamageFactor = 0.5f;
    hasIceTrail = false;
    iceTrailSlowFactor = 0.7f;
    iceTrailDuration = 2.5f;
    iceTrailSelfSlowFactor = 0.9f;

    shieldShape.setRadius(getRadius() + 5.f);
    shieldShape.setOrigin(shieldShape.getRadius(), shieldShape.getRadius());
    shieldShape.setFillColor(sf::Color(100, 100, 255, 100));
    shieldShape.setOutlineColor(sf::Color::Blue);
    shieldShape.setOutlineThickness(2.f);

    reset();

    healthBarBack.setSize(sf::Vector2f(50.f, 8.f));
    healthBarBack.setFillColor(sf::Color(50, 50, 50, 200));
    healthBarBack.setOutlineColor(sf::Color::Black);
    healthBarBack.setOutlineThickness(1.f);
    healthBarFront.setSize(sf::Vector2f(50.f, 8.f));
    healthBarFront.setFillColor(sf::Color::Green);
}

void Player::reset() {
    shape.setPosition(1920.f / 2.f, 1080.f / 2.f); // Пример, используйте ваши размеры окна

    // УСТАНАВЛИВАЕМ БАЗОВЫЕ ХАРАКТЕРИСТИКИ ПРИ СБРОСЕ
    speed = BASE_SPEED;
    shootCooldown = BASE_SHOOT_COOLDOWN;
    currentBulletDamage = BASE_BULLET_DAMAGE;
    currentBulletSpeed = BASE_BULLET_SPEED;
    currentBulletRadius = BASE_BULLET_RADIUS;
    maxHealth = BASE_MAX_HEALTH;
    health = maxHealth; // Полное здоровье при ресете

    // Сброс всех флагов улучшений
    multiShotLevel = 0;
    hasHomingShots = false;
    homingStrengthFactor = 0.f;
    // homingDamagePenaltyFactor = 0.9f; // Это константа, не сбрасываем

    hasRegeneration = false;
    regenerationRate = 0.f;
    regenerationTimer = 0.f;
    // regenerationMaxHealthPenalty = 10.f; // Константа

    hasSlowingBullets = false;
    // slowEffectDuration = 2.5f; // Константа
    // slowEffectFactor = 0.6f; // Константа
    // slowingBulletsSpeedMultiplier = 0.9f; // Константа

    hasLifesteal = false;
    lifestealFactor = 0.f;
    // lifestealDamageMultiplier = 0.9f; // Константа (было 0.9, в описании 0.88 (1-0.12), но лучше оставить как в коде)

    hasRicochetBullets = false;
    maxRicochets = 0;
    // ricochetDamageFalloffPerBounce = 0.8f; // Константа (было 0.8, в описании 0.75 (1-0.25))

    hasChainLightning = false;
    chainLightningChance = 0.f;
    // chainLightningDamageFactor = 0.4f; // Константа
    // chainLightningRange = 180.f; // Константа
    // chainLightningFireRateMultiplier = 1.1f; // Константа

    hasShield = false;
    shieldActive = false;
    shieldTimer = 0.f;
    // shieldCooldownTime = 12.0f; // Константа
    // shieldMaxHealthPenaltyValue = 20.f; // Константа

    if (berserkActive) applyBerserkEffects(false); // Сбрасываем визуальный эффект, если был
    hasBerserk = false;
    berserkActive = false; // Флаг состояния
    // berserkDamageMultiplier = 1.75f; // Константа
    // berserkFireRateMultiplier = 0.6f; // Константа
    // berserkSpeedPenaltyFactor = 0.85f; // Константа

    hasGhostBullets = false;
    ghostBulletChance = 0.f;
    // ghostBulletDamageFalloffAfterPierce = 0.65f; // Константа

    hasAdrenalineRush = false;
    adrenalineActiveTimer = 0.f; // Таймер активного эффекта
    // adrenalineDuration = 5.0f; // Константа
    // adrenalineSpeedBonusFactor = 1.20f; // Константа
    // adrenalineFireRateBonusFactor = 0.85f; // Константа

    hasGlassCannon = false;
    hasLastStand = false;
    lastStandUsedThisRoom = false;

    hasShrapnelBullets = false;
    // shrapnelCount = 4; // Константа
    // shrapnelDamageFactor = 0.25f; // Константа

    canUseDarkPact = false; // Этот флаг должен сбрасываться, чтобы апгрейд снова стал доступен

    hasOrbitalDefender = false;
    orbitalCount = 0;

    canSpawnToxicCloud = false;
    toxicCloudChance = 0.0f;
    // toxicCloudDamagePerSecond = 5.0f; // Константа
    // toxicCloudDuration = 3.0f; // Константа
    // toxicCloudRadius = 75.f; // Константа

    hasLootMagnet = false;

    hasExplosiveBullets = false;
    // explosiveBulletDirectHitMultiplier = 0.75f; // Константа
    // explosiveBulletAoERadius = 50.f; // Константа
    // explosiveBulletAoEDamageFactor = 0.5f; // Константа

    hasIceTrail = false;
    // iceTrailSlowFactor = 0.7f; // Константа
    // iceTrailDuration = 2.5f; // Константа
    // iceTrailSelfSlowFactor = 0.9f; // Константа

    shootTimer_internal = shootCooldown; // Инициализация таймера стрельбы
    appliedUpgradeDescriptions.clear();

    // recalculateStats() здесь вызывать не нужно, так как мы только что установили базовые значения.
    // Он будет вызван после применения первого апгрейда.
    // Либо можно вызвать, чтобы применить clamping, если базовые значения вдруг выйдут за пределы.
    // Но лучше, чтобы базовые значения уже были корректными.
    updateHealthBar(); // Обновить полоску ХП на основе свежих данных
}

void Player::recalculateStats() {
    float healthPercentBeforeRecalc = 0.f;
    if (maxHealth > 0.f) {
        healthPercentBeforeRecalc = health / maxHealth;
    }
    else if (health > 0.f) {
        healthPercentBeforeRecalc = 1.0f;
    }

    // Применяем ограничения к постоянным характеристикам игрока
    // (эти характеристики уже были изменены лямбдами улучшений)
    maxHealth = std::max(10.f, maxHealth);
    speed = std::max(50.f, speed);          // Минимальная скорость игрока (можно подстроить)
    shootCooldown = std::max(0.05f, shootCooldown);
    currentBulletDamage = std::max(1.f, currentBulletDamage);
    currentBulletSpeed = std::max(100.f, currentBulletSpeed);
    currentBulletRadius = std::max(1.f, currentBulletRadius); // Минимальный радиус пули (можно 0.5f или 1.f)

    if (maxHealth > 0.f) {
        if (health > 0.f || healthPercentBeforeRecalc > 0.f) {
            health = maxHealth * healthPercentBeforeRecalc;
        }
    }
    else {
        health = 0.f;
    }

    if (health > maxHealth) {
        health = maxHealth;
    }
    if (health < 0.f) {
        health = 0.f;
    }
}

void Player::applyBerserkEffects(bool activate) {
    if (activate) {
        if (!berserkActive) {
            berserkActive = true;
            shape.setFillColor(sf::Color(255, 50, 50, 220));
        }
    }
    else {
        if (berserkActive) {
            berserkActive = false;
            shape.setFillColor(sf::Color::Cyan);
        }
    }
}

void Player::updateAdrenaline(float dt) {
    if (adrenalineActiveTimer > 0) {
        adrenalineActiveTimer -= dt;
        if (adrenalineActiveTimer <= 0) {
            adrenalineActiveTimer = 0;
        }
    }
}

// ОПРЕДЕЛЕНИЕ НОВОГО МЕТОДА
void Player::triggerAdrenaline() {
    if (hasAdrenalineRush) {
        adrenalineActiveTimer = adrenalineDuration;
    }
}

void Player::update(float dt, const sf::RenderWindow& window, const sf::Vector2i& mousePosUi,
    std::vector<Bullet>& bullets,
    const std::vector<Enemy>& gameEnemies,
    const std::vector<YellowSquareEnemy>& gameYellowSquares,
    const std::vector<GreenRhombusEnemy>& gameGreenRhombuses,
    const std::vector<BlueTriangleEnemy>& gameBlueTriangles,    // ДОЛЖЕН БЫТЬ
    const std::vector<PurpleHexagonSpawner>& gamePurpleSpawners, // ДОЛЖЕН БЫТЬ
    const std::vector<BluePentagonMinion>& gameBlueMinions,      // ДОЛЖЕН БЫТЬ
    sf::Time gameTime_unused
) {
    (void)gameTime_unused; // Если не используется

    updateAdrenaline(dt);

    if (hasBerserk) {
        if (health < maxHealth * 0.33f) {
            if (!berserkActive) applyBerserkEffects(true);
        }
        else {
            if (berserkActive) applyBerserkEffects(false);
        }
    }
    else {
        if (berserkActive) applyBerserkEffects(false);
    }

    float actualSpeed = speed;
    float actualShootCooldown = shootCooldown;
    float actualBulletDamage = currentBulletDamage;
    if (hasGlassCannon) {
        actualBulletDamage *= 1.75f;
    }

    if (berserkActive) {
        actualSpeed *= berserkSpeedPenaltyFactor;
        actualShootCooldown *= berserkFireRateMultiplier;
        actualBulletDamage *= berserkDamageMultiplier;
    }
    if (hasAdrenalineRush && adrenalineActiveTimer > 0) {
        actualSpeed *= adrenalineSpeedBonusFactor;
        actualShootCooldown *= adrenalineFireRateBonusFactor;
    }
    if (hasIceTrail) {
        actualSpeed *= iceTrailSelfSlowFactor;
    }

    sf::Vector2f movement(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) movement.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) movement.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) movement.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) movement.x += 1.f;

    if (movement.x != 0.f && movement.y != 0.f) {
        float length = std::sqrt(movement.x * movement.x + movement.y * movement.y);
        if (length != 0) movement /= length;
    }
    shape.move(movement * actualSpeed * dt);

    sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePosUi);
    float dx = mouseWorldPos.x - shape.getPosition().x;
    float dy = mouseWorldPos.y - shape.getPosition().y;
    float angleDegrees = std::atan2(dy, dx) * 180.f / static_cast<float>(M_PI);
    shape.setRotation(angleDegrees);

    shootTimer_internal += dt;
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && shootTimer_internal >= actualShootCooldown) {
        shootTimer_internal = 0.f;

        sf::Vector2f mainDir = mouseWorldPos - shape.getPosition();
        float len = std::sqrt(mainDir.x * mainDir.x + mainDir.y * mainDir.y);

        if (len > 0) {
            mainDir /= len;
            int numBulletsToShoot = 1 + multiShotLevel;
            float totalSpreadAngleRad = (numBulletsToShoot > 1) ? (10.f + 5.f * (numBulletsToShoot - 1)) * (static_cast<float>(M_PI) / 180.f) : 0.f;

            float baseAngle = std::atan2(mainDir.y, mainDir.x);
            float startAngleOffset = (numBulletsToShoot > 1) ? -totalSpreadAngleRad / 2.f : 0.f;
            float angleIncrementPerBullet = (numBulletsToShoot > 1) ? totalSpreadAngleRad / (numBulletsToShoot - 1) : 0.f;
            if (numBulletsToShoot == 1) angleIncrementPerBullet = 0;

            for (int i = 0; i < numBulletsToShoot; ++i) {
                float currentAngle;
                if (numBulletsToShoot == 1 && totalSpreadAngleRad == 0.f) {
                    currentAngle = baseAngle;
                }
                else {
                    currentAngle = baseAngle + startAngleOffset + i * angleIncrementPerBullet;
                }

                sf::Vector2f bulletDir(std::cos(currentAngle), std::sin(currentAngle));

                float finalBulletDamage = actualBulletDamage;
                if (hasExplosiveBullets) {
                    finalBulletDamage *= explosiveBulletDirectHitMultiplier;
                }

                bullets.emplace_back(shape.getPosition(), bulletDir, finalBulletDamage, currentBulletSpeed, currentBulletRadius,
                    hasHomingShots, homingStrengthFactor,
                    hasSlowingBullets, slowEffectDuration, slowEffectFactor,
                    hasRicochetBullets, maxRicochets, ricochetDamageFalloffPerBounce,
                    hasChainLightning, chainLightningChance, chainLightningDamageFactor, chainLightningRange,
                    hasGhostBullets, ghostBulletChance, ghostBulletDamageFalloffAfterPierce,
                    hasExplosiveBullets, explosiveBulletAoERadius, explosiveBulletAoEDamageFactor,
                    hasShrapnelBullets, shrapnelCount, shrapnelDamageFactor,
                    &gameEnemies, &gameYellowSquares, &gameGreenRhombuses,
                    &gameBlueTriangles, &gamePurpleSpawners, &gameBlueMinions 
                );
            }
        }
    }

    if (hasRegeneration && health < maxHealth) {
        regenerationTimer += dt;
        if (regenerationTimer >= 1.0f) {
            heal(regenerationRate);
            regenerationTimer -= 1.0f;
        }
    }
    updateShield(dt);

    sf::Vector2u windowSize = window.getSize();
    float r = getRadius();
    sf::Vector2f pos = shape.getPosition();
    if (pos.x - r < 0) pos.x = r;
    else if (pos.x + r > windowSize.x) pos.x = windowSize.x - r;
    if (pos.y - r < 0) pos.y = r;
    else if (pos.y + r > windowSize.y) pos.y = windowSize.y - r;
    shape.setPosition(pos);
    updateHealthBar();
}

void Player::updateShield(float dt) {
    if (hasShield) {
        if (!shieldActive) {
            shieldTimer += dt;
            if (shieldTimer >= shieldCooldownTime) {
                shieldActive = true;
                shieldTimer = 0.f;
            }
        }
        if (shieldActive) {
            shieldShape.setPosition(shape.getPosition());
        }
    }
    else {
        shieldActive = false;
    }
}

void Player::takeDamage(float amount) {
    if (hasShield && shieldActive) {
        shieldActive = false;
        shieldTimer = 0.f;
        return;
    }

    health -= amount;
    if (health <= 0) {
        health = 0;
        if (hasLastStand && !lastStandUsedThisRoom) {
            health = 1;
            lastStandUsedThisRoom = true;
            // appliedUpgradeDescriptions.push_back(L"Последний шанс сработал!"); // Можно добавить в Game, если нужно видеть в UI паузы
        }
    }
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(shape);
    if (hasShield && shieldActive) {
        window.draw(shieldShape);
    }
    window.draw(healthBarBack);
    window.draw(healthBarFront);
}

sf::Vector2f Player::getPosition() const { return shape.getPosition(); }
float Player::getRadius() const { return shape.getRadius(); }
bool Player::isAlive() const { return health > 0; }

void Player::heal(float amount) {
    health += amount;
    if (health > maxHealth) health = maxHealth;
}

void Player::updateHealthBar() {
    float barWidth = 50.f;
    healthBarBack.setPosition(shape.getPosition().x - barWidth / 2.f, shape.getPosition().y - getRadius() - 15.f);
    healthBarFront.setPosition(healthBarBack.getPosition());
    float healthPercent = 0;
    if (maxHealth > 0) healthPercent = health / maxHealth;
    healthBarFront.setSize(sf::Vector2f(barWidth * healthPercent, healthBarBack.getSize().y));
    if (healthPercent > 0.6f) healthBarFront.setFillColor(sf::Color::Green);
    else if (healthPercent > 0.3f) healthBarFront.setFillColor(sf::Color::Yellow);
    else healthBarFront.setFillColor(sf::Color::Red);
}