#pragma once
#include <SFML/Graphics.hpp>
#include "Player.hpp"
#include "Enemy.hpp"
#include "Bullet.hpp" 
#include "Upgrade.hpp"
#include "YellowSquareEnemy.hpp" 
#include "GreenRhombusEnemy.hpp" 
#include "BlueTriangleEnemy.hpp"   
#include "BluePentagonMinion.hpp"  
#include "PurpleHexagonSpawner.hpp"

#include <vector>
#include <string> 
#include <random>   
#include <numeric>  
#include <algorithm> 
#include <list> 

enum class GameState {
    MainMenu,
    Playing,
    UpgradeSelection,
    GameOver,
    Paused
};

struct VisualEffect {
    enum class Type { ChainLightning, ToxicCloud, Explosion };
    Type type;
    sf::Vector2f position;
    sf::Vector2f endPosition;
    float radius;
    sf::Color color;
    float lifetime;
    float maxLifetime;

    VisualEffect(Type t, sf::Vector2f pos, float rad, sf::Color col, float life) :
        type(t), position(pos), endPosition(pos), radius(rad), color(col), lifetime(life), maxLifetime(life) {
    }

    VisualEffect(Type t, sf::Vector2f startPos, sf::Vector2f endPos_param, sf::Color col, float life) :
        type(t), position(startPos), endPosition(endPos_param), radius(0), color(col), lifetime(life), maxLifetime(life) {
    }
};

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(float dt);
    void render();

    void processMainMenuEvents(const sf::Event& event);
    void renderMainMenu();

    void processPlayingEvents(const sf::Event& event);
    void updatePlayingState(float dt);
    void renderPlayingState();

    void processPausedEvents(const sf::Event& event);
    void renderPauseMenu();
    void updateAppliedUpgradesText();

    void processUpgradeSelectionEvents(const sf::Event& event);

    void processGameOverEvents(const sf::Event& event);
    void renderGameOverScreen();

    void startNewRoom();
    void resetGame();
    void initializeUiElements();

    void initializeUpgradePool();
    void generateUpgradeChoices();
    void applyUpgrade(int choiceIndex);

    sf::RenderWindow window;
    Player player;
    std::vector<Bullet> bullets;
    std::vector<Bullet> enemyBullets;

    std::vector<Enemy> enemies;
    std::vector<YellowSquareEnemy> yellowSquares;
    std::vector<GreenRhombusEnemy> greenRhombuses;
    std::vector<BlueTriangleEnemy> blueTriangles;
    std::vector<PurpleHexagonSpawner> purpleSpawners;
    std::vector<BluePentagonMinion> blueMinions;

    std::list<VisualEffect> visualEffects;
    GameState currentState;
    int currentRoomLevel;
    int finalRoomLevelOnDeath;

    float currentRoomDuration;
    float timeElapsedInRoom;

    sf::Font gameFont;
    sf::Font uiFont;

    sf::Text timerText;
    sf::Text roomLevelText;
    sf::Text healthText;
    sf::Text upgradeSelectionTitleText;
    std::vector<sf::Text> upgradeChoiceTexts;
    std::vector<sf::RectangleShape> upgradeChoiceBoxes;
    sf::RectangleShape hudBackground;

    sf::Text pausedTitleText;
    sf::Text resumeButtonText_PauseMenu;
    sf::Text exitToMainMenuButton_PauseMenu;
    sf::Text exitGameButton_PauseMenu;
    sf::RectangleShape pauseMenuBackground;
    std::vector<sf::Text> appliedUpgradesTextList_PauseMenu;
    sf::Text appliedUpgradesTitle_PauseMenu;

    sf::Text mainMenuTitleText;
    sf::Text mainMenuPlayButtonText;
    sf::Text mainMenuExitButtonText;
    sf::Text mainMenuExperimentalModeText;
    sf::Text mainMenuShowEnemyHpText;

    sf::RectangleShape gameOverBackground;
    sf::Text gameOverTitleText;
    sf::Text gameOverStatsText;
    sf::Text gameOverRestartHintText;
    sf::Text gameOverExitHintText;

    std::vector<Upgrade> upgradePool;
    std::vector<Upgrade> currentOfferedUpgrades;

    std::mt19937 rng;

    bool experimentalModeActive;
    bool showEnemyHpBars;
};