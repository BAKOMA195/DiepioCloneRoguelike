#include "YellowSquareEnemy.hpp"
#include "Player.hpp" 
// #include "Enemy.hpp"; // Не нужен здесь, если YellowSquareEnemy не создает Enemy напрямую
#include <cmath>
#include <algorithm> 
#include <string> // Для std::to_string

static const float YELLOW_SQUARE_DEFAULT_HEALTH = 20.f;
static const float YELLOW_SQUARE_DEFAULT_SPEED = 50.f;
static const float YELLOW_SQUARE_DEFAULT_ATTACK_DAMAGE = 15.f;

YellowSquareEnemy::YellowSquareEnemy(sf::Vector2f pos, float healthMultiplier, float speedMultiplier) {
    float size = 60.f;
    shape.setSize(sf::Vector2f(size, size));
    shape.setOrigin(size / 2.f, size / 2.f);
    shape.setFillColor(sf::Color::Yellow);
    shape.setPosition(pos);

    initialHealth_scaled = YELLOW_SQUARE_DEFAULT_HEALTH * healthMultiplier;
    health = initialHealth_scaled;
    baseSpeed = YELLOW_SQUARE_DEFAULT_SPEED * speedMultiplier;
    currentSpeed = baseSpeed;
    attackDamage = YELLOW_SQUARE_DEFAULT_ATTACK_DAMAGE * healthMultiplier;

    attackCooldown = 1.5f;
    alive = true;
    childrenSpawned = false;
    slowFactorApplied = 1.0f;
    slowTimer = 0.f;
}

void YellowSquareEnemy::update(float dt, Player& player) {
    if (!alive && childrenSpawned) return;

    if (slowTimer > 0.f) {
        slowTimer -= dt;
        if (slowTimer <= 0.f) {
            currentSpeed = baseSpeed;
            slowFactorApplied = 1.0f;
            shape.setFillColor(sf::Color::Yellow);
        }
    }

    if (!alive) return;

    sf::Vector2f playerPos = player.getPosition();
    sf::Vector2f currentPos = shape.getPosition();
    sf::Vector2f direction = playerPos - currentPos;
    float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (distance > getEffectiveRadius() + player.getRadius() + 5.f) {
        if (distance > 0) {
            direction /= distance;
            shape.move(direction * currentSpeed * dt);
        }
    }

    if (isCollidingWithPlayer(player) && attackTimerClock.getElapsedTime().asSeconds() >= attackCooldown) {
        player.takeDamage(attackDamage);
        attackTimerClock.restart();
    }
}

void YellowSquareEnemy::draw(sf::RenderWindow& window, bool showHpBar, sf::Font& fontForHp) {
    if (!alive && childrenSpawned) return;
    window.draw(shape);

    if (showHpBar && isAlive() && health < initialHealth_scaled) {
        sf::FloatRect bounds = shape.getGlobalBounds();
        float barWidth = bounds.width * 0.8f; // Ширина бара относительно ширины квадрата
        float barHeight = 6.f;
        sf::Vector2f barPos = sf::Vector2f(bounds.left + (bounds.width - barWidth) / 2.f, bounds.top - barHeight - 7.f);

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

bool YellowSquareEnemy::isHitByBullet(sf::Vector2f bulletPos, float bulletRadius) {
    if (!alive) return false;
    sf::FloatRect bounds = shape.getGlobalBounds();
    sf::CircleShape bulletCircle(bulletRadius);
    bulletCircle.setOrigin(bulletRadius, bulletRadius);
    bulletCircle.setPosition(bulletPos);
    return bounds.intersects(bulletCircle.getGlobalBounds());
}

sf::Vector2f YellowSquareEnemy::getPosition() const { return shape.getPosition(); }
float YellowSquareEnemy::getEffectiveRadius() const { return shape.getSize().x / 2.f; }
void YellowSquareEnemy::takeDamage(float amount) {
    if (!alive) return;
    health -= amount;
    if (health <= 0) { health = 0; alive = false; }
}
bool YellowSquareEnemy::isAlive() const { return alive; }
bool YellowSquareEnemy::shouldSpawnChildren() const { return !alive && !childrenSpawned; }
void YellowSquareEnemy::spawnedChildren() { childrenSpawned = true; }

void YellowSquareEnemy::applySlow(float factor, float duration) {
    if (!isSlowed() || factor < slowFactorApplied) {
        currentSpeed = baseSpeed * factor;
        slowFactorApplied = factor;
        shape.setFillColor(sf::Color(200, 200, 0));
    }
    slowTimer = std::max(slowTimer, duration);
}

bool YellowSquareEnemy::isCollidingWithPlayer(const Player& player) const {
    if (!alive) return false;
    sf::FloatRect enemyBounds = shape.getGlobalBounds();
    sf::CircleShape playerShape(player.getRadius());
    playerShape.setOrigin(player.getRadius(), player.getRadius());
    playerShape.setPosition(player.getPosition());
    return enemyBounds.intersects(playerShape.getGlobalBounds());
}