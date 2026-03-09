#include "PurpleHexagonSpawner.hpp"
#include "Player.hpp" 
#include <cmath>
#include <algorithm>
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const float HEX_SPAWNER_DEFAULT_HEALTH = 90.f;
static const float HEX_SPAWNER_DEFAULT_SPAWN_COOLDOWN = 7.0f;

PurpleHexagonSpawner::PurpleHexagonSpawner(sf::Vector2f pos, float healthMultiplier, float speedMultiplier_unused) {
    (void)speedMultiplier_unused;

    float radius = 40.f;
    shape.setRadius(radius);
    shape.setPointCount(6);
    shape.setOrigin(radius, radius);
    shape.setFillColor(sf::Color(128, 0, 128));
    shape.setOutlineColor(sf::Color(200, 0, 200));
    shape.setOutlineThickness(3.f);
    shape.setPosition(pos);

    initialHealth_scaled = HEX_SPAWNER_DEFAULT_HEALTH * healthMultiplier;
    health = initialHealth_scaled;

    baseSpawnCooldown = HEX_SPAWNER_DEFAULT_SPAWN_COOLDOWN;
    spawnCooldown = baseSpawnCooldown;
    currentSpawnCooldown = spawnCooldown;

    minionsToSpawn = 6;
    minionOrbitRadius = 70.f;

    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
}

void PurpleHexagonSpawner::update(float dt, Player& player_unused, std::vector<BluePentagonMinion>& allMinions, float currentRoomLevel) {
    (void)player_unused;

    if (slowTimer > 0.f) {
        slowTimer -= dt;
        if (slowTimer <= 0.f) {
            currentSpawnCooldown = spawnCooldown;
            slowFactorApplied = 1.0f;
        }
    }

    if (spawnTimerClock.getElapsedTime().asSeconds() >= currentSpawnCooldown) {
        float angleIncrement = (2.f * static_cast<float>(M_PI)) / minionsToSpawn;
        float minionHealthMultiplier = 1.0f + (currentRoomLevel - 1) * 0.05f; // Было 0.1f
        float minionSpeedMultiplier = 1.0f;                                  // Было 1.0f + (currentRoomLevel - 1) * 0.05f

        for (int i = 0; i < minionsToSpawn; ++i) {
            float angle = i * angleIncrement + ((static_cast<float>(rand() % 1000) / 1000.f) * 0.5f - 0.25f);
            allMinions.emplace_back(shape.getPosition(), minionOrbitRadius, angle, minionHealthMultiplier, minionSpeedMultiplier);
        }
        spawnTimerClock.restart();
    }
}

void PurpleHexagonSpawner::draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp) {
    window.draw(shape);
    if (showHpBar && isAlive() && health < initialHealth_scaled) {
        float barWidth = shape.getRadius() * 1.8f; // Радиус CircleShape
        float barHeight = 6.f;
        sf::Vector2f barPos = sf::Vector2f(shape.getPosition().x - barWidth / 2.f, shape.getPosition().y - shape.getRadius() - barHeight - 7.f);

        sf::RectangleShape hpBarBack(sf::Vector2f(barWidth, barHeight));
        hpBarBack.setFillColor(sf::Color(50, 50, 50, 200));
        hpBarBack.setPosition(barPos);
        window.draw(hpBarBack);

        float hpPercent = 0.f;
        if (initialHealth_scaled > 0) hpPercent = health / initialHealth_scaled;

        sf::RectangleShape hpBarFront(sf::Vector2f(barWidth * hpPercent, barHeight));
        if (hpPercent > 0.6f) hpBarFront.setFillColor(sf::Color::Green);
        else if (hpPercent > 0.3f) hpBarFront.setFillColor(sf::Color::Yellow);
        else hpBarFront.setFillColor(sf::Color::Red);
        hpBarFront.setPosition(barPos);
        window.draw(hpBarFront);
    }
}

bool PurpleHexagonSpawner::isHitByBullet(sf::Vector2f bulletPos, float bulletRadius) {
    sf::CircleShape bulletCircle(bulletRadius);
    bulletCircle.setOrigin(bulletRadius, bulletRadius);
    bulletCircle.setPosition(bulletPos);
    return shape.getGlobalBounds().intersects(bulletCircle.getGlobalBounds());
}
sf::Vector2f PurpleHexagonSpawner::getPosition() const { return shape.getPosition(); }
sf::FloatRect PurpleHexagonSpawner::getBounds() const { return shape.getGlobalBounds(); }
void PurpleHexagonSpawner::takeDamage(float amount) { health -= amount; if (health < 0) health = 0; }
bool PurpleHexagonSpawner::isAlive() const { return health > 0; }

void PurpleHexagonSpawner::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        currentSpawnCooldown = spawnCooldown / factor;
        slowFactorApplied = factor;
    }
    slowTimer = std::max(slowTimer, duration);
}