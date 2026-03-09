#include "GreenRhombusEnemy.hpp"
#include "Player.hpp" 
#include <cmath>     
#include <algorithm> 
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const float GREEN_RHOMBUS_DEFAULT_HEALTH = 7.f;
static const float GREEN_RHOMBUS_DEFAULT_SPEED = 270.f;
static const float GREEN_RHOMBUS_DEFAULT_ATTACK_DAMAGE = 20.f;

GreenRhombusEnemy::GreenRhombusEnemy(sf::Vector2f pos, float healthMultiplier, float speedMultiplier) {
    shape.setPointCount(4);
    float halfWidth = 15.f;
    float halfHeight = 25.f;
    shape.setPoint(0, sf::Vector2f(0, -halfHeight));
    shape.setPoint(1, sf::Vector2f(halfWidth, 0));
    shape.setPoint(2, sf::Vector2f(0, halfHeight));
    shape.setPoint(3, sf::Vector2f(-halfWidth, 0));
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(pos);

    initialHealth_scaled = GREEN_RHOMBUS_DEFAULT_HEALTH * healthMultiplier;
    health = initialHealth_scaled;
    baseSpeed = GREEN_RHOMBUS_DEFAULT_SPEED * speedMultiplier;
    currentSpeed = baseSpeed;
    attackDamage = GREEN_RHOMBUS_DEFAULT_ATTACK_DAMAGE * healthMultiplier;

    attackCooldown = 0.5f;
    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
}

void GreenRhombusEnemy::update(float dt, Player& player) {
    if (slowTimer > 0.f) {
        slowTimer -= dt;
        if (slowTimer <= 0.f) {
            currentSpeed = baseSpeed;
            slowFactorApplied = 1.0f;
            shape.setFillColor(sf::Color::Green);
        }
    }

    sf::Vector2f playerPos = player.getPosition();
    sf::Vector2f currentPos = shape.getPosition();
    sf::Vector2f direction = playerPos - currentPos;
    float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (distance > 5.f) {
        if (distance > 0) direction /= distance;
        shape.move(direction * currentSpeed * dt);
    }

    if (isCollidingWithPlayer(player) && attackTimerClock.getElapsedTime().asSeconds() >= attackCooldown) {
        player.takeDamage(attackDamage);
        attackTimerClock.restart();
    }
}

void GreenRhombusEnemy::draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp) {
    window.draw(shape);
    if (showHpBar && isAlive() && health < initialHealth_scaled) {
        sf::FloatRect bounds = shape.getGlobalBounds();
        float barWidth = bounds.width * 0.9f; // Ширина бара относительно ширины ромба
        float barHeight = 5.f;
        // Позиционируем над центром верхней части ромба
        sf::Vector2f topPointLocal = shape.getPoint(0); // Верхняя точка ромба в локальных координатах
        sf::Vector2f topPointGlobal = shape.getTransform().transformPoint(topPointLocal); // Глобальные координаты верхней точки
        sf::Vector2f barPos = sf::Vector2f(topPointGlobal.x - barWidth / 2.f, topPointGlobal.y - barHeight - 10.f);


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

bool GreenRhombusEnemy::isHitByBullet(sf::Vector2f bulletPos, float bulletRadius) {
    sf::CircleShape bulletCircle(bulletRadius);
    bulletCircle.setOrigin(bulletRadius, bulletRadius);
    bulletCircle.setPosition(bulletPos);
    return shape.getGlobalBounds().intersects(bulletCircle.getGlobalBounds());
}
sf::Vector2f GreenRhombusEnemy::getPosition() const { return shape.getPosition(); }
sf::FloatRect GreenRhombusEnemy::getBounds() const { return shape.getGlobalBounds(); }

void GreenRhombusEnemy::takeDamage(float amount) {
    health -= amount;
    if (health < 0) health = 0;
}
bool GreenRhombusEnemy::isAlive() const { return health > 0; }

void GreenRhombusEnemy::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        currentSpeed = baseSpeed * factor;
        slowFactorApplied = factor;
        shape.setFillColor(sf::Color(0, 100, 0));
    }
    slowTimer = std::max(slowTimer, duration);
}

bool GreenRhombusEnemy::isCollidingWithPlayer(const Player& player) const {
    sf::CircleShape playerCircle(player.getRadius());
    playerCircle.setOrigin(player.getRadius(), player.getRadius());
    playerCircle.setPosition(player.getPosition());
    return shape.getGlobalBounds().intersects(playerCircle.getGlobalBounds());
}