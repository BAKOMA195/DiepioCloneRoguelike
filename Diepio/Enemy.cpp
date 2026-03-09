#include "Enemy.hpp"
#include "Player.hpp" 
#include <cmath>
#include <algorithm> 
#include <string> 
#include <iostream> // Для отладки

static const float ENEMY_DEFAULT_HEALTH = 2.f;
static const float ENEMY_DEFAULT_SPEED = 75.f; // УМЕНЬШИЛ БАЗОВУЮ СКОРОСТЬ ДЛЯ ТЕСТА
static const float ENEMY_DEFAULT_ATTACK_DAMAGE = 10.f;


Enemy::Enemy(sf::Vector2f pos, float healthMultiplier, float speedMultiplier) {
    shape.setRadius(20.f);
    shape.setOrigin(20.f, 20.f);
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(pos);

    initialHealth_scaled = ENEMY_DEFAULT_HEALTH * healthMultiplier;
    health = initialHealth_scaled;
    baseSpeed = ENEMY_DEFAULT_SPEED * speedMultiplier;
    currentSpeed = baseSpeed;
    attackDamage = ENEMY_DEFAULT_ATTACK_DAMAGE * healthMultiplier;

    attackCooldown = 1.0f;
    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
    // attackTimerClock.restart(); // Убедимся, что таймер сброшен при создании
}

void Enemy::update(float dt, Player& player) {
    if (!isAlive()) return; // Если враг не жив, ничего не делаем

    if (slowTimer > 0.f) {
        slowTimer -= dt;
        if (slowTimer <= 0.f) {
            currentSpeed = baseSpeed;
            slowFactorApplied = 1.0f;
            shape.setFillColor(sf::Color::Red);
        }
    }

    sf::Vector2f playerPos = player.getPosition();
    sf::Vector2f currentPos = shape.getPosition();
    sf::Vector2f directionToPlayer = playerPos - currentPos;
    float distanceToPlayer = std::sqrt(directionToPlayer.x * directionToPlayer.x + directionToPlayer.y * directionToPlayer.y);

    float stopDistance = shape.getRadius() + player.getRadius() + 1.0f; // Останавливаться на расстоянии 1 пикселя

    if (distanceToPlayer > stopDistance) {
        if (distanceToPlayer > 0) { // Избегаем деления на ноль
            sf::Vector2f moveVector = (directionToPlayer / distanceToPlayer) * currentSpeed * dt;
            // Ограничим максимальное перемещение за кадр, чтобы избежать "телепортации" при большом dt или скорости
            float maxMovePerFrame = shape.getRadius(); // Например, не больше своего радиуса за кадр
            float moveMagnitude = std::sqrt(moveVector.x * moveVector.x + moveVector.y * moveVector.y);
            if (moveMagnitude > maxMovePerFrame) {
                moveVector = (moveVector / moveMagnitude) * maxMovePerFrame;
            }
            shape.move(moveVector);
        }
    }
    else if (distanceToPlayer < shape.getRadius() + player.getRadius() - 1.0f) {
        if (distanceToPlayer > 0) { // Чтобы не делить на ноль, если они точно в одной точке
            sf::Vector2f pushDirection = -(directionToPlayer / distanceToPlayer);
            shape.move(pushDirection * 10.f * dt); // Небольшая сила отталкивания
        }
    }


    if (isCollidingWithPlayer(player) && attackTimerClock.getElapsedTime().asSeconds() >= attackCooldown) {
        player.takeDamage(attackDamage);
        attackTimerClock.restart();
    }
}

void Enemy::draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp) {
    window.draw(shape);
    if (showHpBar && isAlive() && health < initialHealth_scaled) {
        float barWidth = shape.getRadius() * 1.8f;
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

bool Enemy::isHitByBullet(sf::Vector2f bulletPos, float bulletRadius) {
    float dx = shape.getPosition().x - bulletPos.x;
    float dy = shape.getPosition().y - bulletPos.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    return dist <= (shape.getRadius() + bulletRadius);
}
sf::Vector2f Enemy::getPosition() const { return shape.getPosition(); }
float Enemy::getRadius() const { return shape.getRadius(); }

void Enemy::takeDamage(float amount) {
    health -= amount;
    if (health < 0) {
        health = 0;
    }
}
bool Enemy::isAlive() const { return health > 0; }

void Enemy::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        currentSpeed = baseSpeed * factor;
        slowFactorApplied = factor;
        shape.setFillColor(sf::Color(150, 0, 0));
    }
    slowTimer = std::max(slowTimer, duration);
}

bool Enemy::isCollidingWithPlayer(const Player& player) const {
    sf::Vector2f playerPos = player.getPosition();
    float playerRadius = player.getRadius();
    float dx = shape.getPosition().x - playerPos.x;
    float dy = shape.getPosition().y - playerPos.y;
    float distSq = dx * dx + dy * dy;
    float radiiSum = shape.getRadius() + playerRadius;
    return distSq <= (radiiSum * radiiSum);
}
void Enemy::setColor(sf::Color color) {
    shape.setFillColor(color);
}