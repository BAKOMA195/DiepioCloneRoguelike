#pragma once
#include <SFML/Graphics.hpp>

class Player;

class Enemy {
public:
    Enemy(sf::Vector2f pos, float healthMultiplier = 1.f, float speedMultiplier = 1.f);

    void update(float dt, Player& player);
    void draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp);

    bool isHitByBullet(sf::Vector2f bulletPos, float bulletRadius);
    sf::Vector2f getPosition() const;
    float getRadius() const;

    void takeDamage(float amount);
    bool isAlive() const;

    void applySlow(float factor, float duration);
    bool isSlowed() const { return slowTimer > 0.f; }

    float getMaxHealth() const { return initialHealth_scaled; }
    float getCurrentHealth() const { return health; }
    void setColor(sf::Color color); // мнбши лернд

private:
    sf::CircleShape shape;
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