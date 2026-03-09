#include "BluePentagonMinion.hpp"
#include "Player.hpp"
#include <cmath>
#include <algorithm>
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const float PENTAGON_MINION_DEFAULT_HEALTH = 8.f;
static const float PENTAGON_MINION_DEFAULT_ATTACK_DAMAGE = 5.f;
static const float PENTAGON_MINION_DEFAULT_SPEED = 120.f;

BluePentagonMinion::BluePentagonMinion(sf::Vector2f spawnerPos, float orbitRadius, float initialAngleRad, float healthMultiplier, float speedMultiplier) {
    shape.setPointCount(5);
    float size = 10.f;
    for (int i = 0; i < 5; ++i) {
        float angle = (i / 5.0f) * 2.f * static_cast<float>(M_PI) - static_cast<float>(M_PI) / 2.f;
        shape.setPoint(i, sf::Vector2f(std::cos(angle) * size, std::sin(angle) * size));
    }
    shape.setOrigin(0, 0);
    shape.setFillColor(sf::Color(100, 150, 255));

    initialHealth_scaled = PENTAGON_MINION_DEFAULT_HEALTH * healthMultiplier;
    health = initialHealth_scaled;
    initialAttackDamage_scaled = PENTAGON_MINION_DEFAULT_ATTACK_DAMAGE * healthMultiplier;
    attackDamage = initialAttackDamage_scaled;

    baseSpeed = PENTAGON_MINION_DEFAULT_SPEED * speedMultiplier;
    currentSpeed = baseSpeed;
    velocity = sf::Vector2f(0.f, 0.f);
    launchedFromOrbit = false;
    launchSpeedFactor = 1.5f;

    shape.setPosition(spawnerPos.x + std::cos(initialAngleRad) * orbitRadius,
        spawnerPos.y + std::sin(initialAngleRad) * orbitRadius);

    ricochetCount = 0;
    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
}

void BluePentagonMinion::update(float dt, Player& player, const sf::RenderWindow& window) {
    if (slowTimer > 0.f) {
        slowTimer -= dt;
        if (slowTimer <= 0.f) {
            currentSpeed = baseSpeed;
            slowFactorApplied = 1.0f;
            shape.setFillColor(sf::Color(100, 150, 255));
        }
    }

    if (!launchedFromOrbit) {
        sf::Vector2f directionToPlayer = player.getPosition() - shape.getPosition();
        float dist = std::sqrt(directionToPlayer.x * directionToPlayer.x + directionToPlayer.y * directionToPlayer.y);
        if (dist > 0) {
            directionToPlayer /= dist;
        }
        else {
            float randomAngle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
            directionToPlayer = sf::Vector2f(std::cos(randomAngle), std::sin(randomAngle));
        }
        velocity = directionToPlayer * currentSpeed * launchSpeedFactor;
        launchedFromOrbit = true;
    }
    else {
        sf::Vector2f directionToPlayer = player.getPosition() - shape.getPosition();
        float distToPlayer = std::sqrt(directionToPlayer.x * directionToPlayer.x + directionToPlayer.y * directionToPlayer.y);
        if (distToPlayer > 0) {
            directionToPlayer /= distToPlayer;
            float homingFactor = 0.5f;
            velocity += (directionToPlayer * currentSpeed - velocity) * homingFactor * dt;
            float velMag = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
            if (velMag > 0) {
                velocity = (velocity / velMag) * currentSpeed;
            }
        }
    }

    shape.move(velocity * dt);
    shape.rotate(120.f * dt);

    if (ricochetCount < MAX_RICOCHETS_ALLOWED) {
        sf::Vector2f pos = shape.getPosition();
        sf::FloatRect bounds = shape.getGlobalBounds();
        float shapeHalfWidth = bounds.width / 2.f;
        float shapeHalfHeight = bounds.height / 2.f;
        sf::Vector2u windowSize = window.getSize();
        bool bouncedThisFrame = false;

        if ((pos.x - shapeHalfWidth <= 0 && velocity.x < 0)) {
            velocity.x *= -1; pos.x = shapeHalfWidth + 0.1f; bouncedThisFrame = true;
        }
        else if ((pos.x + shapeHalfWidth >= windowSize.x && velocity.x > 0)) {
            velocity.x *= -1; pos.x = windowSize.x - shapeHalfWidth - 0.1f; bouncedThisFrame = true;
        }
        if ((pos.y - shapeHalfHeight <= 0 && velocity.y < 0)) {
            velocity.y *= -1; pos.y = shapeHalfHeight + 0.1f; bouncedThisFrame = true;
        }
        else if ((pos.y + shapeHalfHeight >= windowSize.y && velocity.y > 0)) {
            velocity.y *= -1; pos.y = windowSize.y - shapeHalfHeight - 0.1f; bouncedThisFrame = true;
        }

        if (bouncedThisFrame) {
            ricochetCount++;
            shape.setPosition(pos);
        }
    }
    else {
        sf::Vector2f pos = shape.getPosition();
        sf::FloatRect bounds = shape.getGlobalBounds();
        sf::Vector2u windowSize = window.getSize();
        if (pos.x + bounds.width < 0 || pos.x - bounds.width > windowSize.x ||
            pos.y + bounds.height < 0 || pos.y - bounds.height > windowSize.y) {
            health = 0;
        }
    }

    if (isCollidingWithPlayer(player)) {
        player.takeDamage(attackDamage);
        health = 0;
    }
}

void BluePentagonMinion::draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp) {
    window.draw(shape);
    if (showHpBar && isAlive() && health < initialHealth_scaled) {
        sf::FloatRect globalBounds = shape.getGlobalBounds();
        float barWidth = globalBounds.width * 0.7f; // Миньоны меньше, бар тоже
        float barHeight = 4.f;
        sf::Vector2f barPos = sf::Vector2f(globalBounds.left + (globalBounds.width - barWidth) / 2.f, globalBounds.top - barHeight - 5.f);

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

bool BluePentagonMinion::isHitByBullet(sf::Vector2f bulletPos, float bulletRadius) {
    sf::CircleShape bulletCircle(bulletRadius);
    bulletCircle.setOrigin(bulletRadius, bulletRadius);
    bulletCircle.setPosition(bulletPos);
    return shape.getGlobalBounds().intersects(bulletCircle.getGlobalBounds());
}
sf::Vector2f BluePentagonMinion::getPosition() const { return shape.getPosition(); }
sf::FloatRect BluePentagonMinion::getBounds() const { return shape.getGlobalBounds(); }
void BluePentagonMinion::takeDamage(float amount) { health -= amount; if (health < 0) health = 0; }
bool BluePentagonMinion::isAlive() const { return health > 0; }

void BluePentagonMinion::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        currentSpeed = baseSpeed * factor;
        slowFactorApplied = factor;
        shape.setFillColor(sf::Color(50, 75, 180));
    }
    slowTimer = std::max(slowTimer, duration);
}

bool BluePentagonMinion::isCollidingWithPlayer(const Player& player) const {
    sf::CircleShape playerCircle(player.getRadius()); // Первый вызов player.getRadius() здесь корректен
    playerCircle.setOrigin(player.getRadius(), player.getRadius());
    playerCircle.setPosition(player.getPosition());
    return shape.getGlobalBounds().intersects(playerCircle.getGlobalBounds());
}