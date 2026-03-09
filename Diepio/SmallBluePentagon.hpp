#pragma once
#include <SFML/Graphics.hpp>

class Player;

class SmallBluePentagon {
public:
    SmallBluePentagon(sf::Vector2f spawnerPos, float orbitRadius, float initialAngle, float healthMultiplier = 1.f, float speedMultiplier = 1.f);

    void update(float dt, Player& player, sf::Vector2f spawnerPos);
    void draw(sf::RenderWindow& window);

    bool isHitByPlayerBullet(sf::Vector2f bulletPos, float bulletRadius);
    sf::Vector2f getPosition() const;
    float getRadius() const;

    void takeDamage(float amount);
    bool isAlive() const;

    void applySlow(float factor, float duration);
    bool isSlowed() const { return slowTimer > 0.f; }

private:
    sf::CircleShape shape;
    float health;
    const float BASE_HEALTH = 15.f;
    float baseAngularSpeed; // Скорость вращения по орбите
    const float BASE_ANGULAR_SPEED_VALUE = 1.5f; // Радианы в секунду
    float currentAngularSpeed;

    sf::Vector2f spawnerCenter; // Центр вращения (позиция спавнера)
    float orbitDistance;
    float currentAngle; // Текущий угол на орбите

    float attackDamage;
    const float BASE_ATTACK_DAMAGE = 5.f;

    // Для замедления
    float slowFactorApplied;
    float slowTimer;

    bool isCollidingWithPlayer(const Player& player) const;
};