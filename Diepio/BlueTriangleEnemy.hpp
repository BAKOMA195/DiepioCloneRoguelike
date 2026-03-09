#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Bullet.hpp" 

class Player;
class Enemy;
class YellowSquareEnemy;
class GreenRhombusEnemy;

class BlueTriangleEnemy {
public:
    BlueTriangleEnemy(sf::Vector2f pos, float healthMultiplier = 1.f, float speedMultiplier = 1.f, float damageMultiplier = 1.f);

    void update(float dt, Player& player, std::vector<Bullet>& enemyBullets,
        const std::vector<Enemy>* pR,
        const std::vector<YellowSquareEnemy>* pYS,
        const std::vector<GreenRhombusEnemy>* pGR);
    void draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp); // ОБНОВЛЕНО

    bool isHitByBullet(sf::Vector2f bulletPos, float bulletRadius);
    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;

    void takeDamage(float amount);
    bool isAlive() const;

    void applySlow(float factor, float duration);
    bool isSlowed() const { return slowTimer > 0.f; }

    float getMaxHealth() const { return initialHealth_scaled; } // НОВЫЙ
    float getCurrentHealth() const { return health; }         // НОВЫЙ

private:
    sf::ConvexShape shape;
    float health;
    float initialHealth_scaled;
    float baseSpeed;
    float currentSpeed;

    float preferredDistance;
    float tooCloseDistance;

    float bulletDamage;
    float initialBulletDamage_scaled; // Для хранения базового урона пули с учетом множителя
    float bulletSpeed;
    float shootCooldown;
    sf::Clock shootTimerClock;

    float slowFactorApplied;
    float slowTimer;
};