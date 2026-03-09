#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "BluePentagonMinion.hpp" 

class Player;

class PurpleHexagonSpawner {
public:
    PurpleHexagonSpawner(sf::Vector2f pos, float healthMultiplier = 1.f, float speedMultiplier_unused = 1.f);

    void update(float dt, Player& player, std::vector<BluePentagonMinion>& allMinions, float currentRoomLevel);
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
    sf::CircleShape shape;
    float health;
    float initialHealth_scaled;

    float spawnCooldown;
    float baseSpawnCooldown;
    float currentSpawnCooldown;
    sf::Clock spawnTimerClock;
    int minionsToSpawn;
    float minionOrbitRadius;

    float slowFactorApplied;
    float slowTimer;
};