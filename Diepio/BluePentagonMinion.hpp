#pragma once
#include <SFML/Graphics.hpp>

class Player;

class BluePentagonMinion {
public:
    BluePentagonMinion(sf::Vector2f spawnerPos, float orbitRadius, float initialAngle, float healthMultiplier = 1.f, float speedMultiplier = 1.f);

    void update(float dt, Player& player, const sf::RenderWindow& window);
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

    sf::Vector2f velocity;
    float baseSpeed;
    float currentSpeed;

    bool launchedFromOrbit;
    float launchSpeedFactor;

    float attackDamage;
    float initialAttackDamage_scaled;

    int ricochetCount;
    static const int MAX_RICOCHETS_ALLOWED = 2;

    float slowFactorApplied;
    float slowTimer;

    bool isCollidingWithPlayer(const Player& player) const;
};