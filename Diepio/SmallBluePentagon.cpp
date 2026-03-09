#include "SmallBluePentagon.hpp"
#include "Player.hpp"
#include <cmath>
#include <algorithm> // Для std::max

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Базовые значения
static const float PENTAGON_DEFAULT_HEALTH = 8.f;
static const float PENTAGON_DEFAULT_ANGULAR_SPEED = 1.8f; // Радианы в секунду
static const float PENTAGON_DEFAULT_ATTACK_DAMAGE = 7.f;

SmallBluePentagon::SmallBluePentagon(sf::Vector2f spawnerPos, float orbitRad, float initialAng, float healthMultiplier, float speedMultiplier)
    : spawnerCenter(spawnerPos), orbitDistance(orbitRad), currentAngle(initialAng) {

    shape.setRadius(10.f); // Маленький размер
    shape.setPointCount(5); // Пятиугольник
    shape.setOrigin(shape.getRadius(), shape.getRadius());
    shape.setFillColor(sf::Color(0, 150, 255)); // Голубой
    shape.setOutlineColor(sf::Color::Cyan);
    shape.setOutlineThickness(1.f);

    health = PENTAGON_DEFAULT_HEALTH * healthMultiplier;
    baseAngularSpeed = PENTAGON_DEFAULT_ANGULAR_SPEED * speedMultiplier;
    currentAngularSpeed = baseAngularSpeed;
    attackDamage = PENTAGON_DEFAULT_ATTACK_DAMAGE * healthMultiplier;

    // Начальная позиция на орбите
    sf::Vector2f offset(std::cos(currentAngle) * orbitDistance, std::sin(currentAngle) * orbitDistance);
    shape.setPosition(spawnerCenter + offset);

    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
}

void SmallBluePentagon::update(float dt, Player& player, sf::Vector2f spawnerPos) {
    if (!isAlive()) return;

    spawnerCenter = spawnerPos; // Обновляем центр орбиты, если спавнер вдруг сможет двигаться

    if (slowTimer > 0.f) {
        slowTimer -= dt;
        currentAngularSpeed = baseAngularSpeed * slowFactorApplied;
        if (slowTimer <= 0.f) {
            currentAngularSpeed = baseAngularSpeed;
            slowFactorApplied = 1.0f;
            shape.setFillColor(sf::Color(0, 150, 255));
        }
    }
    else {
        currentAngularSpeed = baseAngularSpeed;
    }

    // Движение по орбите
    currentAngle += currentAngularSpeed * dt;
    if (currentAngle > 1.9 * M_PI) currentAngle -= 1.9 * M_PI;
    if (currentAngle < 0) currentAngle += 1.9 * M_PI;

    sf::Vector2f offset(std::cos(currentAngle) * orbitDistance, std::sin(currentAngle) * orbitDistance);
    shape.setPosition(spawnerCenter + offset);

    // Поворот (можно сделать, чтобы смотрел в центр или по направлению движения)
    shape.setRotation(currentAngle * 180.f / static_cast<float>(M_PI) + 90.f); // +90 для корректной ориентации пятиугольника

    // Атака игрока прикосновением
    if (isCollidingWithPlayer(player)) {
        player.takeDamage(attackDamage);
        // Миньон может исчезать после атаки или иметь кулдаун (пока просто наносит урон при касании)
        // Для исчезновения: health = 0;
    }
}

void SmallBluePentagon::draw(sf::RenderWindow& window) {
    if (!isAlive()) return;
    window.draw(shape);
}

bool SmallBluePentagon::isHitByPlayerBullet(sf::Vector2f bulletPos, float bulletRadius) {
    sf::Vector2f currentPos = shape.getPosition();
    float dx = currentPos.x - bulletPos.x;
    float dy = currentPos.y - bulletPos.y;
    float distSq = dx * dx + dy * dy;
    float radiiSum = shape.getRadius() + bulletRadius;
    return distSq <= (radiiSum * radiiSum);
}

sf::Vector2f SmallBluePentagon::getPosition() const { return shape.getPosition(); }
float SmallBluePentagon::getRadius() const { return shape.getRadius(); }

void SmallBluePentagon::takeDamage(float amount) {
    health -= amount;
    if (health < 0) health = 0;
}
bool SmallBluePentagon::isAlive() const { return health > 0; }

void SmallBluePentagon::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        slowFactorApplied = factor; // Запоминаем фактор для currentAngularSpeed
        shape.setFillColor(sf::Color(0, 80, 150)); // Темно-голубой
    }
    slowTimer = std::max(slowTimer, duration);
}

bool SmallBluePentagon::isCollidingWithPlayer(const Player& player) const {
    sf::Vector2f playerPos = player.getPosition();
    float playerRadius = player.getRadius();
    sf::Vector2f currentPos = shape.getPosition();
    float dx = currentPos.x - playerPos.x;
    float dy = currentPos.y - playerPos.y;
    float distSq = dx * dx + dy * dy;
    float radiiSum = shape.getRadius() + playerRadius;
    return distSq <= (radiiSum * radiiSum);
}