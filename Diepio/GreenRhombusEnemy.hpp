#pragma once
#include <SFML/Graphics.hpp>

class Player;

class GreenRhombusEnemy {
public:
    GreenRhombusEnemy(sf::Vector2f pos, float healthMultiplier = 1.f, float speedMultiplier = 1.f);

    void update(float dt, Player& player);
    void draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp); // намнбкемн

    bool isHitByBullet(sf::Vector2f bulletPos, float bulletRadius);
    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;

    void takeDamage(float amount);
    bool isAlive() const;

    void applySlow(float factor, float duration);
    bool isSlowed() const { return slowTimer > 0.f; }

    float getMaxHealth() const { return initialHealth_scaled; } // мнбши
    float getCurrentHealth() const { return health; }         // мнбши

private:
    sf::ConvexShape shape;
    float health;
    float initialHealth_scaled;
    float baseSpeed;
    float currentSpeed;
    float attackDamage;

    float attackCooldown;
    sf::Clock attackTimerClock;

    float slowFactorApplied;
    float slowTimer;

    bool isCollidingWithPlayer(const Player& player) const;
};