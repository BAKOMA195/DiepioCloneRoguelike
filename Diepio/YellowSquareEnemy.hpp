#pragma once
#include <SFML/Graphics.hpp>
#include <vector> 

class Player;

class YellowSquareEnemy {
public:
    YellowSquareEnemy(sf::Vector2f pos, float healthMultiplier = 1.f, float speedMultiplier = 1.f);

    void update(float dt, Player& player);
    void draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp); // намнбкемн

    bool isHitByBullet(sf::Vector2f bulletPos, float bulletRadius);
    sf::Vector2f getPosition() const;
    float getEffectiveRadius() const;

    void takeDamage(float amount);
    bool isAlive() const;
    bool shouldSpawnChildren() const;
    void spawnedChildren();

    void applySlow(float factor, float duration);
    bool isSlowed() const { return slowTimer > 0.f; }

    float getMaxHealth() const { return initialHealth_scaled; } // мнбши
    float getCurrentHealth() const { return health; }         // мнбши

private:
    sf::RectangleShape shape;
    float health;
    float initialHealth_scaled;
    float baseSpeed;
    float currentSpeed;
    float attackDamage;

    float attackCooldown;
    sf::Clock attackTimerClock;

    bool alive;
    bool childrenSpawned;

    float slowFactorApplied;
    float slowTimer;

    bool isCollidingWithPlayer(const Player& player) const;
};