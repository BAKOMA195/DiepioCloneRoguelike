#include "BlueTriangleEnemy.hpp"
#include "Player.hpp" 
#include <cmath>     
#include <algorithm> 
#include <string> // Для std::to_string

#ifndef M_PI 
#define M_PI 3.14159265358979323846
#endif

static const float BLUE_TRIANGLE_DEFAULT_HEALTH = 17.f;
static const float BLUE_TRIANGLE_DEFAULT_SPEED = 60.f;
static const float BLUE_TRIANGLE_DEFAULT_BULLET_DAMAGE = 7.f;

BlueTriangleEnemy::BlueTriangleEnemy(sf::Vector2f pos, float healthMultiplier, float speedMultiplier, float damageMultiplier) {
    shape.setPointCount(3);
    float size = 25.f;
    shape.setPoint(0, sf::Vector2f(0, -size * 2.f / 3.f));
    shape.setPoint(1, sf::Vector2f(size * std::sqrt(3.f) / 3.f, size * 1.f / 3.f));
    shape.setPoint(2, sf::Vector2f(-size * std::sqrt(3.f) / 3.f, size * 1.f / 3.f));
    shape.setOrigin(0, 0);
    shape.setFillColor(sf::Color::Blue);
    shape.setPosition(pos);

    initialHealth_scaled = BLUE_TRIANGLE_DEFAULT_HEALTH * healthMultiplier;
    health = initialHealth_scaled;
    baseSpeed = BLUE_TRIANGLE_DEFAULT_SPEED * speedMultiplier;
    currentSpeed = baseSpeed;
    initialBulletDamage_scaled = BLUE_TRIANGLE_DEFAULT_BULLET_DAMAGE * damageMultiplier;
    bulletDamage = initialBulletDamage_scaled;

    preferredDistance = 300.f;
    tooCloseDistance = 150.f;
    bulletSpeed = 350.f;
    shootCooldown = 1.8f;

    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
}

void BlueTriangleEnemy::update(float dt, Player& player, std::vector<Bullet>& enemyBullets,
    const std::vector<Enemy>* pR_unused,
    const std::vector<YellowSquareEnemy>* pYS_unused,
    const std::vector<GreenRhombusEnemy>* pGR_unused) {
    (void)pR_unused; (void)pYS_unused; (void)pGR_unused;

    if (slowTimer > 0.f) {
        slowTimer -= dt;
        if (slowTimer <= 0.f) {
            currentSpeed = baseSpeed;
            slowFactorApplied = 1.0f;
            shape.setFillColor(sf::Color::Blue);
        }
    }

    sf::Vector2f playerPos = player.getPosition();
    sf::Vector2f currentPos = shape.getPosition();
    sf::Vector2f directionToPlayer = playerPos - currentPos;
    float distanceToPlayer = std::sqrt(directionToPlayer.x * directionToPlayer.x + directionToPlayer.y * directionToPlayer.y);

    sf::Vector2f movementDir(0.f, 0.f);
    if (distanceToPlayer > 0) {
        directionToPlayer /= distanceToPlayer;
    }

    if (distanceToPlayer < tooCloseDistance) {
        movementDir = -directionToPlayer;
    }
    else if (distanceToPlayer > preferredDistance + 50.f) {
        movementDir = directionToPlayer;
    }

    if (movementDir.x != 0.f || movementDir.y != 0.f) {
        shape.move(movementDir * currentSpeed * dt);
    }

    if (distanceToPlayer > 0) {
        float angle = std::atan2(directionToPlayer.y, directionToPlayer.x) * 180.f / static_cast<float>(M_PI);
        shape.setRotation(angle + 90.f);
    }

    if (shootTimerClock.getElapsedTime().asSeconds() >= shootCooldown) {
        if (distanceToPlayer > 0 && distanceToPlayer < preferredDistance * 1.5f) {
            enemyBullets.emplace_back(
                shape.getPosition(), directionToPlayer, bulletDamage, bulletSpeed, 4.f,
                false, 0.f, false, 0.f, 0.f, false, 0, 0.f, false, 0.f, 0.f, 0.f, false, 0.f, 0.f,
                false, 0.f, 0.f, false, 0, 0.f,
                nullptr, nullptr, nullptr, nullptr, nullptr, nullptr
            );
            shootTimerClock.restart();
        }
    }
}

void BlueTriangleEnemy::draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp) {
    window.draw(shape);
    if (showHpBar && isAlive() && health < initialHealth_scaled) {
        sf::FloatRect globalBounds = shape.getGlobalBounds();
        float barWidth = globalBounds.width * 0.8f;
        float barHeight = 5.f;
        // Позиционируем над верхней точкой треугольника (примерно)
        sf::Vector2f topPoint = shape.getTransform().transformPoint(shape.getPoint(0)); // Глобальные координаты верхней точки
        sf::Vector2f barPos = sf::Vector2f(topPoint.x - barWidth / 2.f, topPoint.y - barHeight - 10.f);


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

bool BlueTriangleEnemy::isHitByBullet(sf::Vector2f bulletPos, float bulletRadius) {
    sf::CircleShape bulletCircle(bulletRadius);
    bulletCircle.setOrigin(bulletRadius, bulletRadius);
    bulletCircle.setPosition(bulletPos);
    return shape.getGlobalBounds().intersects(bulletCircle.getGlobalBounds());
}
sf::Vector2f BlueTriangleEnemy::getPosition() const { return shape.getPosition(); }
sf::FloatRect BlueTriangleEnemy::getBounds() const { return shape.getGlobalBounds(); }

void BlueTriangleEnemy::takeDamage(float amount) {
    health -= amount;
    if (health < 0) health = 0;
}
bool BlueTriangleEnemy::isAlive() const { return health > 0; }

void BlueTriangleEnemy::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        currentSpeed = baseSpeed * factor;
        slowFactorApplied = factor;
        shape.setFillColor(sf::Color(0, 0, 150));
    }
    slowTimer = std::max(slowTimer, duration);
}