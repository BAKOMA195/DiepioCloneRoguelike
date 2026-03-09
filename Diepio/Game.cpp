#define _USE_MATH_DEFINES 
#include <cmath>          
#include "Game.hpp" 
#include <iomanip>      
#include <iostream>     
#include <sstream>      
#include <algorithm>    
#include <vector>       
#include <random>       
#include <numeric>      
#include <cstdlib>      

#ifndef M_PI
#define M_PI 3.14159265358979323846 
#endif

Game::Game() :
    window(sf::VideoMode::getDesktopMode(), "Моя Супер Игра", sf::Style::Fullscreen),
    player(),
    currentState(GameState::MainMenu),
    currentRoomLevel(0),
    finalRoomLevelOnDeath(0),
    currentRoomDuration(60.0f),
    timeElapsedInRoom(0.0f),
    rng(std::random_device{}()),
    experimentalModeActive(false),
    showEnemyHpBars(true)
{
    window.setFramerateLimit(60);

    if (!gameFont.loadFromFile("RuthlessSketch.ttf")) {
        std::cerr << "Ошибка: Не удалось загрузить шрифт RuthlessSketch.ttf! Используется Arial." << std::endl;
        if (!gameFont.loadFromFile("arialmt.ttf")) {
            std::cerr << "Критическая ошибка: Не удалось загрузить и запасной шрифт arialmt.ttf!" << std::endl;
        }
    }
    uiFont = gameFont;

    initializeUiElements();
    initializeUpgradePool();
}

void Game::initializeUiElements() {
    float windowWidth = static_cast<float>(window.getSize().x);
    float windowHeight = static_cast<float>(window.getSize().y);
    float centerX = windowWidth / 2.f;

    hudBackground.setSize(sf::Vector2f(windowWidth, 60.f));
    hudBackground.setFillColor(sf::Color(0, 0, 0, 150));
    hudBackground.setPosition(0, 0);

    timerText.setFont(uiFont);
    timerText.setCharacterSize(22);
    timerText.setFillColor(sf::Color::White);

    roomLevelText.setFont(uiFont);
    roomLevelText.setCharacterSize(22);
    roomLevelText.setFillColor(sf::Color::White);

    healthText.setFont(uiFont);
    healthText.setCharacterSize(22);
    healthText.setFillColor(sf::Color::White);

    upgradeSelectionTitleText.setFont(gameFont);
    upgradeSelectionTitleText.setCharacterSize(40);
    upgradeSelectionTitleText.setFillColor(sf::Color::Yellow);
    upgradeSelectionTitleText.setStyle(sf::Text::Bold);

    pauseMenuBackground.setFillColor(sf::Color(30, 30, 70, 220));
    pauseMenuBackground.setSize(sf::Vector2f(windowWidth, windowHeight));

    pausedTitleText.setFont(gameFont);
    pausedTitleText.setCharacterSize(60);
    pausedTitleText.setFillColor(sf::Color(220, 220, 255));
    pausedTitleText.setString(L"П А У З А");
    pausedTitleText.setStyle(sf::Text::Bold | sf::Text::Underlined);

    resumeButtonText_PauseMenu.setFont(gameFont);
    resumeButtonText_PauseMenu.setCharacterSize(32);
    resumeButtonText_PauseMenu.setFillColor(sf::Color::White);
    resumeButtonText_PauseMenu.setString(L"Продолжить (ESC)");

    exitToMainMenuButton_PauseMenu.setFont(gameFont);
    exitToMainMenuButton_PauseMenu.setCharacterSize(32);
    exitToMainMenuButton_PauseMenu.setFillColor(sf::Color::White);
    exitToMainMenuButton_PauseMenu.setString(L"В Главное Меню (M)");

    exitGameButton_PauseMenu.setFont(gameFont);
    exitGameButton_PauseMenu.setCharacterSize(32);
    exitGameButton_PauseMenu.setFillColor(sf::Color::White);
    exitGameButton_PauseMenu.setString(L"Выход из игры (Q)");

    appliedUpgradesTitle_PauseMenu.setFont(gameFont);
    appliedUpgradesTitle_PauseMenu.setCharacterSize(28);
    appliedUpgradesTitle_PauseMenu.setFillColor(sf::Color(200, 200, 255));
    appliedUpgradesTitle_PauseMenu.setString(L"Ваши Улучшения:");
    appliedUpgradesTitle_PauseMenu.setStyle(sf::Text::Italic);

    mainMenuTitleText.setFont(gameFont);
    mainMenuTitleText.setCharacterSize(80);
    mainMenuTitleText.setFillColor(sf::Color(100, 200, 255));
    mainMenuTitleText.setString(L"КРИНЖИЖА");
    mainMenuTitleText.setOutlineColor(sf::Color::Black);
    mainMenuTitleText.setOutlineThickness(2.f);
    sf::FloatRect titleBounds_main_menu = mainMenuTitleText.getLocalBounds();
    mainMenuTitleText.setOrigin(titleBounds_main_menu.left + titleBounds_main_menu.width / 2.f, titleBounds_main_menu.top + titleBounds_main_menu.height / 2.f);
    mainMenuTitleText.setPosition(centerX, windowHeight / 4.f);

    mainMenuPlayButtonText.setFont(gameFont);
    mainMenuPlayButtonText.setCharacterSize(40);
    mainMenuPlayButtonText.setFillColor(sf::Color::White);
    mainMenuPlayButtonText.setString(L"И Г Р А Т Ь");
    sf::FloatRect playBtnBounds_main = mainMenuPlayButtonText.getLocalBounds();
    mainMenuPlayButtonText.setOrigin(playBtnBounds_main.left + playBtnBounds_main.width / 2.f, playBtnBounds_main.top + playBtnBounds_main.height / 2.f);
    mainMenuPlayButtonText.setPosition(centerX, windowHeight / 2.f - 30.f);

    mainMenuExitButtonText.setFont(gameFont);
    mainMenuExitButtonText.setCharacterSize(40);
    mainMenuExitButtonText.setFillColor(sf::Color::White);
    mainMenuExitButtonText.setString(L"В Ы Х О Д");
    sf::FloatRect exitBtnBounds_main = mainMenuExitButtonText.getLocalBounds();
    mainMenuExitButtonText.setOrigin(exitBtnBounds_main.left + exitBtnBounds_main.width / 2.f, exitBtnBounds_main.top + exitBtnBounds_main.height / 2.f);
    mainMenuExitButtonText.setPosition(centerX, windowHeight / 2.f + 40.f);

    mainMenuExperimentalModeText.setFont(uiFont);
    mainMenuExperimentalModeText.setCharacterSize(24);
    mainMenuShowEnemyHpText.setFont(uiFont);
    mainMenuShowEnemyHpText.setCharacterSize(24);

    gameOverBackground.setSize(sf::Vector2f(windowWidth, windowHeight));
    gameOverBackground.setFillColor(sf::Color(80, 0, 0, 200));
    gameOverTitleText.setFont(gameFont);
    gameOverTitleText.setCharacterSize(80);
    gameOverTitleText.setFillColor(sf::Color(255, 50, 50));
    gameOverTitleText.setString(L"П О Р А Ж Е Н И Е");
    gameOverTitleText.setStyle(sf::Text::Bold);
    gameOverStatsText.setFont(uiFont);
    gameOverStatsText.setCharacterSize(30);
    gameOverStatsText.setFillColor(sf::Color::White);
    gameOverRestartHintText.setFont(uiFont);
    gameOverRestartHintText.setCharacterSize(26);
    gameOverRestartHintText.setFillColor(sf::Color(220, 220, 220));
    gameOverRestartHintText.setString(L"Нажмите [R] -> Главное Меню");
    gameOverExitHintText.setFont(uiFont);
    gameOverExitHintText.setCharacterSize(26);
    gameOverExitHintText.setFillColor(sf::Color(220, 220, 220));
    gameOverExitHintText.setString(L"Нажмите [ESC] -> Выход из Игры");
}

void Game::resetGame() {
    player.reset();
    currentRoomLevel = 0;
    finalRoomLevelOnDeath = 0;
    bullets.clear();
    enemyBullets.clear();
    enemies.clear();
    yellowSquares.clear();
    greenRhombuses.clear();
    blueTriangles.clear();
    purpleSpawners.clear();
    blueMinions.clear();
    visualEffects.clear();
    timeElapsedInRoom = 0.0f;
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            if (currentState == GameState::Playing) {
                currentState = GameState::Paused;
                updateAppliedUpgradesText();
                float centerX = window.getSize().x / 2.f;
                float startY = window.getSize().y / 3.f;
                sf::FloatRect textBounds_paused = pausedTitleText.getLocalBounds();
                pausedTitleText.setOrigin(textBounds_paused.left + textBounds_paused.width / 2.f, textBounds_paused.top + textBounds_paused.height / 2.f);
                pausedTitleText.setPosition(centerX, startY);
                startY += 100.f;
                sf::FloatRect textBounds_resume = resumeButtonText_PauseMenu.getLocalBounds();
                resumeButtonText_PauseMenu.setOrigin(textBounds_resume.left + textBounds_resume.width / 2.f, textBounds_resume.top + textBounds_resume.height / 2.f);
                resumeButtonText_PauseMenu.setPosition(centerX, startY);
                startY += 60.f;
                sf::FloatRect textBounds_exitmenu = exitToMainMenuButton_PauseMenu.getLocalBounds();
                exitToMainMenuButton_PauseMenu.setOrigin(textBounds_exitmenu.left + textBounds_exitmenu.width / 2.f, textBounds_exitmenu.top + textBounds_exitmenu.height / 2.f);
                exitToMainMenuButton_PauseMenu.setPosition(centerX, startY);
                startY += 60.f;
                sf::FloatRect textBounds_exitgame = exitGameButton_PauseMenu.getLocalBounds();
                exitGameButton_PauseMenu.setOrigin(textBounds_exitgame.left + textBounds_exitgame.width / 2.f, textBounds_exitgame.top + textBounds_exitgame.height / 2.f);
                exitGameButton_PauseMenu.setPosition(centerX, startY);
                startY += 80.f;
                sf::FloatRect textBounds_upgrades_title = appliedUpgradesTitle_PauseMenu.getLocalBounds();
                appliedUpgradesTitle_PauseMenu.setOrigin(textBounds_upgrades_title.left + textBounds_upgrades_title.width / 2.f, textBounds_upgrades_title.top + textBounds_upgrades_title.height / 2.f);
                appliedUpgradesTitle_PauseMenu.setPosition(centerX, startY);
            }
            else if (currentState == GameState::Paused) {
                currentState = GameState::Playing;
            }
            else if (currentState == GameState::MainMenu) {
                window.close();
            }
            else if (currentState == GameState::GameOver) {
                window.close();
            }
        }

        switch (currentState) {
        case GameState::MainMenu: processMainMenuEvents(event); break;
        case GameState::Playing: processPlayingEvents(event); break;
        case GameState::Paused: processPausedEvents(event); break;
        case GameState::UpgradeSelection: processUpgradeSelectionEvents(event); break;
        case GameState::GameOver: processGameOverEvents(event); break;
        default: break;
        }
    }
}

void Game::update(float dt) {
    if (currentState == GameState::Paused) {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        if (resumeButtonText_PauseMenu.getGlobalBounds().contains(mousePos)) resumeButtonText_PauseMenu.setFillColor(sf::Color::Yellow);
        else resumeButtonText_PauseMenu.setFillColor(sf::Color::White);
        if (exitToMainMenuButton_PauseMenu.getGlobalBounds().contains(mousePos)) exitToMainMenuButton_PauseMenu.setFillColor(sf::Color::Yellow);
        else exitToMainMenuButton_PauseMenu.setFillColor(sf::Color::White);
        if (exitGameButton_PauseMenu.getGlobalBounds().contains(mousePos)) exitGameButton_PauseMenu.setFillColor(sf::Color::Yellow);
        else exitGameButton_PauseMenu.setFillColor(sf::Color::White);
        return;
    }
    if (currentState == GameState::MainMenu) {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        if (mainMenuPlayButtonText.getGlobalBounds().contains(mousePos)) mainMenuPlayButtonText.setFillColor(sf::Color::Yellow);
        else mainMenuPlayButtonText.setFillColor(sf::Color::White);
        if (mainMenuExitButtonText.getGlobalBounds().contains(mousePos)) mainMenuExitButtonText.setFillColor(sf::Color::Yellow);
        else mainMenuExitButtonText.setFillColor(sf::Color::White);
        if (mainMenuExperimentalModeText.getGlobalBounds().contains(mousePos)) mainMenuExperimentalModeText.setOutlineColor(sf::Color::Yellow);
        else mainMenuExperimentalModeText.setOutlineColor(sf::Color::Transparent);
        if (mainMenuShowEnemyHpText.getGlobalBounds().contains(mousePos)) mainMenuShowEnemyHpText.setOutlineColor(sf::Color::Yellow);
        else mainMenuShowEnemyHpText.setOutlineColor(sf::Color::Transparent);
        return;
    }

    switch (currentState) {
    case GameState::Playing: updatePlayingState(dt); break;
    case GameState::UpgradeSelection: break;
    case GameState::GameOver: break;
    default: break;
    }
}

void Game::render() {
    window.clear(sf::Color(30, 30, 30));
    switch (currentState) {
    case GameState::MainMenu: renderMainMenu(); break;
    case GameState::Playing: renderPlayingState(); break;
    case GameState::Paused: renderPlayingState(); renderPauseMenu(); break;
    case GameState::UpgradeSelection:
        renderPlayingState();
        {
            sf::RectangleShape dimmer(sf::Vector2f(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)));
            dimmer.setFillColor(sf::Color(0, 0, 0, 150));
            window.draw(dimmer);
            window.draw(upgradeSelectionTitleText);
            for (const auto& box : upgradeChoiceBoxes) window.draw(box);
            for (const auto& text : upgradeChoiceTexts) window.draw(text);
        }
        break;
    case GameState::GameOver:
        renderPlayingState();
        renderGameOverScreen();
        break;
    default: break;
    }
    window.display();
}

void Game::processMainMenuEvents(const sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            if (mainMenuPlayButtonText.getGlobalBounds().contains(mousePos)) {
                resetGame();
                startNewRoom();
                currentState = GameState::Playing;
            }
            else if (mainMenuExitButtonText.getGlobalBounds().contains(mousePos)) {
                window.close();
            }
            else if (mainMenuExperimentalModeText.getGlobalBounds().contains(mousePos)) {
                experimentalModeActive = !experimentalModeActive;
            }
            else if (mainMenuShowEnemyHpText.getGlobalBounds().contains(mousePos)) {
                showEnemyHpBars = !showEnemyHpBars;
            }
        }
    }
}

void Game::renderMainMenu() {
    window.draw(mainMenuTitleText);
    window.draw(mainMenuPlayButtonText);
    window.draw(mainMenuExitButtonText);

    if (experimentalModeActive) {
        mainMenuExperimentalModeText.setString(L"Режим: УБЕЙ ВСЕХ [ВКЛ]");
        mainMenuExperimentalModeText.setFillColor(sf::Color::Red);
    }
    else {
        mainMenuExperimentalModeText.setString(L"Режим: ВЫЖИВАНИЕ [ВЫКЛ]");
        mainMenuExperimentalModeText.setFillColor(sf::Color::Green);
    }
    sf::FloatRect expBtnBounds_render = mainMenuExperimentalModeText.getLocalBounds();
    mainMenuExperimentalModeText.setOrigin(expBtnBounds_render.left + expBtnBounds_render.width / 2.f, expBtnBounds_render.top + expBtnBounds_render.height / 2.f);
    mainMenuExperimentalModeText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f + 180.f);
    window.draw(mainMenuExperimentalModeText);

    if (showEnemyHpBars) {
        mainMenuShowEnemyHpText.setString(L"ХП Врагов: ВИДНО [ВКЛ]");
        mainMenuShowEnemyHpText.setFillColor(sf::Color::Green);
    }
    else {
        mainMenuShowEnemyHpText.setString(L"ХП Врагов: СКРЫТО [ВЫКЛ]");
        mainMenuShowEnemyHpText.setFillColor(sf::Color::Red);
    }
    sf::FloatRect hpBtnBounds_render = mainMenuShowEnemyHpText.getLocalBounds();
    mainMenuShowEnemyHpText.setOrigin(hpBtnBounds_render.left + hpBtnBounds_render.width / 2.f, hpBtnBounds_render.top + hpBtnBounds_render.height / 2.f);
    mainMenuShowEnemyHpText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f + 230.f);
    window.draw(mainMenuShowEnemyHpText);
}

void Game::processPlayingEvents(const sf::Event& event) {
    (void)event;
}

void Game::renderPlayingState() {
    window.draw(hudBackground);

    player.draw(window);
    for (auto& bullet : bullets) bullet.draw(window);
    for (auto& eBullet : enemyBullets) eBullet.draw(window);

    for (auto& enemy : enemies) enemy.draw(window, showEnemyHpBars, uiFont);
    for (auto& square : yellowSquares) square.draw(window, showEnemyHpBars, uiFont);
    for (auto& rhombus : greenRhombuses) rhombus.draw(window, showEnemyHpBars, uiFont);
    for (auto& triangle : blueTriangles) triangle.draw(window, showEnemyHpBars, uiFont);
    for (auto& spawner : purpleSpawners) spawner.draw(window, showEnemyHpBars, uiFont);
    for (auto& minion : blueMinions) minion.draw(window, showEnemyHpBars, uiFont);

    for (const auto& effect : visualEffects) {
        if (effect.type == VisualEffect::Type::ChainLightning) {
            sf::Vertex line[] = {
                sf::Vertex(effect.position, effect.color),
                sf::Vertex(effect.endPosition, effect.color)
            };
            sf::Color lineColor = effect.color;
            if (effect.lifetime > 0 && effect.maxLifetime > 0) {
                lineColor.a = static_cast<sf::Uint8>((effect.lifetime / effect.maxLifetime) * effect.color.a);
            }
            else if (effect.lifetime <= 0) {
                lineColor.a = 0;
            }
            line[0].color = lineColor;
            line[1].color = lineColor;
            window.draw(line, 2, sf::Lines);
        }
        else if (effect.type == VisualEffect::Type::ToxicCloud) {
            sf::CircleShape cloudShape(effect.radius);
            cloudShape.setOrigin(effect.radius, effect.radius);
            cloudShape.setPosition(effect.position);
            sf::Color cloudColor = effect.color;
            if (effect.lifetime > 0 && effect.maxLifetime > 0) {
                cloudColor.a = static_cast<sf::Uint8>((effect.lifetime / effect.maxLifetime) * effect.color.a);
            }
            else if (effect.lifetime <= 0) {
                cloudColor.a = 0;
            }
            cloudShape.setFillColor(cloudColor);
            window.draw(cloudShape);
        }
        else if (effect.type == VisualEffect::Type::Explosion) {
            float lifetimeProgress = 0.f;
            if (effect.maxLifetime > 0) {
                lifetimeProgress = 1.0f - (effect.lifetime / effect.maxLifetime);
            }
            sf::CircleShape explosionShape(effect.radius * lifetimeProgress);
            explosionShape.setOrigin(explosionShape.getRadius(), explosionShape.getRadius());
            explosionShape.setPosition(effect.position);
            sf::Color currentExploColor = effect.color;
            if (effect.lifetime > 0 && effect.maxLifetime > 0) {
                currentExploColor.a = static_cast<sf::Uint8>((1.0f - lifetimeProgress) * effect.color.a);
            }
            else if (effect.lifetime <= 0) {
                currentExploColor.a = 0;
            }
            explosionShape.setFillColor(currentExploColor);
            sf::Color outlineColor = sf::Color(255, 255, 0, currentExploColor.a / 2);
            explosionShape.setOutlineColor(outlineColor);
            explosionShape.setOutlineThickness(2.f);
            window.draw(explosionShape);
        }
    }

    float padding = 10.f;
    roomLevelText.setPosition(padding, padding + 5.f);
    window.draw(roomLevelText);

    sf::FloatRect roomTextBounds = roomLevelText.getGlobalBounds();
    healthText.setPosition(padding, roomTextBounds.top + roomTextBounds.height + padding);
    window.draw(healthText);

    sf::FloatRect timerTextBounds = timerText.getLocalBounds();
    timerText.setOrigin(timerTextBounds.left + timerTextBounds.width, timerTextBounds.top);
    timerText.setPosition(window.getSize().x - padding, padding + 5.f);
    window.draw(timerText);
}

void Game::processPausedEvents(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Q) {
            window.close();
        }
        if (event.key.code == sf::Keyboard::M) {
            currentState = GameState::MainMenu;
        }
    }
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            if (resumeButtonText_PauseMenu.getGlobalBounds().contains(mousePos)) {
                currentState = GameState::Playing;
            }
            else if (exitToMainMenuButton_PauseMenu.getGlobalBounds().contains(mousePos)) {
                currentState = GameState::MainMenu;
            }
            else if (exitGameButton_PauseMenu.getGlobalBounds().contains(mousePos)) {
                window.close();
            }
        }
    }
}

void Game::renderPauseMenu() {
    window.draw(pauseMenuBackground);
    window.draw(pausedTitleText);
    window.draw(resumeButtonText_PauseMenu);
    window.draw(exitToMainMenuButton_PauseMenu);
    window.draw(exitGameButton_PauseMenu);
    window.draw(appliedUpgradesTitle_PauseMenu);

    float upgradesListStartY = window.getSize().y / 2.f + 150.f;
    float upgradesListSpacingY = 28.f;

    for (size_t i = 0; i < appliedUpgradesTextList_PauseMenu.size(); ++i) {
        sf::Text tempText = appliedUpgradesTextList_PauseMenu[i];
        sf::FloatRect textBounds_applied_list_item = tempText.getLocalBounds();
        tempText.setOrigin(textBounds_applied_list_item.left + textBounds_applied_list_item.width / 2.f, textBounds_applied_list_item.top + textBounds_applied_list_item.height / 2.f);
        tempText.setPosition(window.getSize().x / 2.f, upgradesListStartY + static_cast<float>(i) * upgradesListSpacingY);
        window.draw(tempText);
    }
}

void Game::updateAppliedUpgradesText() {
    appliedUpgradesTextList_PauseMenu.clear();
    if (player.appliedUpgradeDescriptions.empty()) {
        sf::Text noUpgradesText;
        noUpgradesText.setFont(gameFont);
        noUpgradesText.setCharacterSize(20);
        noUpgradesText.setFillColor(sf::Color(180, 180, 180));
        noUpgradesText.setString(L"Улучшения отсутствуют");
        appliedUpgradesTextList_PauseMenu.push_back(noUpgradesText);
    }
    else {
        for (const auto& desc : player.appliedUpgradeDescriptions) {
            sf::Text upgradeText;
            upgradeText.setFont(gameFont);
            upgradeText.setCharacterSize(20);
            upgradeText.setFillColor(sf::Color::White);
            upgradeText.setString(L"- " + desc);
            appliedUpgradesTextList_PauseMenu.push_back(upgradeText);
        }
    }
}

void Game::processUpgradeSelectionEvents(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Num1 || event.key.code == sf::Keyboard::Numpad1) {
            if (currentOfferedUpgrades.size() >= 1) applyUpgrade(0);
        }
        else if (event.key.code == sf::Keyboard::Num2 || event.key.code == sf::Keyboard::Numpad2) {
            if (currentOfferedUpgrades.size() >= 2) applyUpgrade(1);
        }
        else if (event.key.code == sf::Keyboard::Num3 || event.key.code == sf::Keyboard::Numpad3) {
            if (currentOfferedUpgrades.size() >= 3) applyUpgrade(2);
        }
        else if ((event.key.code == sf::Keyboard::Num4 || event.key.code == sf::Keyboard::Numpad4) && player.hasLootMagnet) {
            if (currentOfferedUpgrades.size() >= 4) applyUpgrade(3);
        }
    }
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            for (size_t i = 0; i < currentOfferedUpgrades.size() && i < upgradeChoiceBoxes.size(); ++i) {
                if (upgradeChoiceBoxes[i].getGlobalBounds().contains(mousePos)) {
                    applyUpgrade(static_cast<int>(i));
                    break;
                }
            }
        }
    }
}

void Game::processGameOverEvents(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::R) {
            currentState = GameState::MainMenu;
        }
    }
}

void Game::renderGameOverScreen() {
    window.draw(gameOverBackground);
    float centerX = window.getSize().x / 2.f;
    float currentY = window.getSize().y / 4.f;
    sf::FloatRect bounds_title_go = gameOverTitleText.getLocalBounds();
    gameOverTitleText.setOrigin(bounds_title_go.left + bounds_title_go.width / 2.f, bounds_title_go.top + bounds_title_go.height / 2.f);
    gameOverTitleText.setPosition(centerX, currentY);
    window.draw(gameOverTitleText);
    currentY += 100.f;
    gameOverStatsText.setString(L"Достигнут уровень комнаты: " + std::to_wstring(finalRoomLevelOnDeath));
    sf::FloatRect bounds_stats_go = gameOverStatsText.getLocalBounds();
    gameOverStatsText.setOrigin(bounds_stats_go.left + bounds_stats_go.width / 2.f, bounds_stats_go.top + bounds_stats_go.height / 2.f);
    gameOverStatsText.setPosition(centerX, currentY);
    window.draw(gameOverStatsText);
    currentY += 80.f;
    sf::FloatRect bounds_restart_hint_go = gameOverRestartHintText.getLocalBounds();
    gameOverRestartHintText.setOrigin(bounds_restart_hint_go.left + bounds_restart_hint_go.width / 2.f, bounds_restart_hint_go.top + bounds_restart_hint_go.height / 2.f);
    gameOverRestartHintText.setPosition(centerX, currentY);
    window.draw(gameOverRestartHintText);
    currentY += 50.f;
    sf::FloatRect bounds_exit_hint_go = gameOverExitHintText.getLocalBounds();
    gameOverExitHintText.setOrigin(bounds_exit_hint_go.left + bounds_exit_hint_go.width / 2.f, bounds_exit_hint_go.top + bounds_exit_hint_go.height / 2.f);
    gameOverExitHintText.setPosition(centerX, currentY);
    window.draw(gameOverExitHintText);
}

void Game::startNewRoom() {
    currentRoomLevel++;
    bullets.clear();
    enemyBullets.clear();
    enemies.clear();
    yellowSquares.clear();
    greenRhombuses.clear();
    blueTriangles.clear();
    purpleSpawners.clear();
    blueMinions.clear();
    visualEffects.clear();
    player.lastStandUsedThisRoom = false;
    timeElapsedInRoom = 0.0f;

    // Уменьшаем рост сложности
    float healthMultiplier = 1.0f + (currentRoomLevel - 1) * 0.05f; // Было 0.15f
    float speedMultiplier = 1.0f;                                   // Было 1.0f + (currentRoomLevel - 1) * 0.05f. Теперь скорость не растет.
    float damageMultiplier = 1.0f + (currentRoomLevel - 1) * 0.03f; // Было 0.10f

    int numNormalEnemies = 1 + currentRoomLevel + (rand() % (currentRoomLevel / 2 + 1));
    numNormalEnemies = std::max(1, numNormalEnemies);
    for (int i_norm = 0; i_norm < numNormalEnemies; ++i_norm) {
        float angle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
        float dist = static_cast<float>(window.getSize().x / 3 + rand() % 150);
        sf::Vector2f spawnPos(static_cast<float>(window.getSize().x) / 2.f + std::cos(angle) * dist, static_cast<float>(window.getSize().y) / 2.f + std::sin(angle) * dist);
        spawnPos.x = std::max(30.f, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - 30.f));
        spawnPos.y = std::max(30.f, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - 30.f));
        sf::Vector2f playerPos = player.getPosition();
        while (std::sqrt(std::pow(spawnPos.x - playerPos.x, 2) + std::pow(spawnPos.y - playerPos.y, 2)) < 150.f) {
            angle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
            dist = static_cast<float>(window.getSize().x / 3 + rand() % 200);
            spawnPos.x = static_cast<float>(window.getSize().x) / 2.f + std::cos(angle) * dist;
            spawnPos.y = static_cast<float>(window.getSize().y) / 2.f + std::sin(angle) * dist;
            spawnPos.x = std::max(30.f, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - 30.f));
            spawnPos.y = std::max(30.f, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - 30.f));
        }
        enemies.emplace_back(spawnPos, healthMultiplier, speedMultiplier);
    }

    int numYellowSquares = (currentRoomLevel >= 1) ? (currentRoomLevel / 2 + rand() % 2) : 0;
    if (currentRoomLevel == 1 && numYellowSquares == 0) numYellowSquares = 1;
    for (int i_ys = 0; i_ys < numYellowSquares; ++i_ys) {
        float angle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
        float dist = static_cast<float>(window.getSize().x / 2.5 + rand() % 150);
        sf::Vector2f spawnPos(static_cast<float>(window.getSize().x) / 2.f + std::cos(angle) * dist, static_cast<float>(window.getSize().y) / 2.f + std::sin(angle) * dist);
        spawnPos.x = std::max(60.f, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - 60.f));
        spawnPos.y = std::max(60.f, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - 60.f));
        sf::Vector2f playerPos = player.getPosition();
        while (std::sqrt(std::pow(spawnPos.x - playerPos.x, 2) + std::pow(spawnPos.y - playerPos.y, 2)) < 200.f) {
            angle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
            dist = static_cast<float>(window.getSize().x / 3 + rand() % 250);
            spawnPos.x = static_cast<float>(window.getSize().x) / 2.f + std::cos(angle) * dist;
            spawnPos.y = static_cast<float>(window.getSize().y) / 2.f + std::sin(angle) * dist;
            spawnPos.x = std::max(60.f, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - 60.f));
            spawnPos.y = std::max(60.f, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - 60.f));
        }
        yellowSquares.emplace_back(spawnPos, healthMultiplier, speedMultiplier);
    }

    int numGreenRhombuses = (currentRoomLevel >= 2) ? (1 + (currentRoomLevel - 2) / 2 + rand() % 2) : 0;
    for (int i_gr = 0; i_gr < numGreenRhombuses; ++i_gr) {
        float angle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
        float dist = static_cast<float>(window.getSize().x / 2.0f + rand() % 200);
        sf::Vector2f spawnPos(static_cast<float>(window.getSize().x) / 2.f + std::cos(angle) * dist, static_cast<float>(window.getSize().y) / 2.f + std::sin(angle) * dist);
        spawnPos.x = std::max(40.f, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - 40.f));
        spawnPos.y = std::max(40.f, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - 40.f));
        sf::Vector2f playerPos = player.getPosition();
        while (std::sqrt(std::pow(spawnPos.x - playerPos.x, 2) + std::pow(spawnPos.y - playerPos.y, 2)) < 250.f) {
            angle = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
            dist = static_cast<float>(window.getSize().x / 2.5f + rand() % 250);
            spawnPos.x = static_cast<float>(window.getSize().x) / 2.f + std::cos(angle) * dist;
            spawnPos.y = static_cast<float>(window.getSize().y) / 2.f + std::sin(angle) * dist;
            spawnPos.x = std::max(40.f, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - 40.f));
            spawnPos.y = std::max(40.f, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - 40.f));
        }
        greenRhombuses.emplace_back(spawnPos, healthMultiplier, speedMultiplier);
    }

    int numBlueTriangles = (currentRoomLevel >= 3) ? (1 + (currentRoomLevel - 3) / 3 + rand() % 2) : 0;
    for (int i_bt = 0; i_bt < numBlueTriangles; ++i_bt) {
        sf::Vector2f spawnPos;
        float side = static_cast<float>(rand() % 4);
        if (side < 1.f) spawnPos = sf::Vector2f(static_cast<float>(rand() % window.getSize().x), 50.f);
        else if (side < 2.f) spawnPos = sf::Vector2f(static_cast<float>(rand() % window.getSize().x), static_cast<float>(window.getSize().y) - 50.f);
        else if (side < 3.f) spawnPos = sf::Vector2f(50.f, static_cast<float>(rand() % window.getSize().y));
        else spawnPos = sf::Vector2f(static_cast<float>(window.getSize().x) - 50.f, static_cast<float>(rand() % window.getSize().y));
        blueTriangles.emplace_back(spawnPos, healthMultiplier * 0.8f, speedMultiplier * 0.9f, damageMultiplier);
    }

    int numSpawners = (currentRoomLevel >= 4) ? (1 + (currentRoomLevel - 4) / 4) : 0;
    if (currentRoomLevel == 4 && numSpawners == 0) numSpawners = 1;
    for (int i_sp = 0; i_sp < numSpawners; ++i_sp) {
        sf::Vector2f spawnPos;
        float angle_ps = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
        // Уменьшим максимальную дистанцию, чтобы он не прижимался к краям
        float dist_ps = static_cast<float>(window.getSize().x / 5 + rand() % 50); // Было /4 и %100
        spawnPos = sf::Vector2f(static_cast<float>(window.getSize().x) / 2.f + std::cos(angle_ps) * dist_ps,
            static_cast<float>(window.getSize().y) / 2.f + std::sin(angle_ps) * dist_ps);

        // Добавим проверку и коррекцию позиции, чтобы спавнер не вылезал за экран
        // Учитываем радиус спавнера (40.f, как в его конструкторе)
        float spawnerRadius = 40.f;
        spawnPos.x = std::max(spawnerRadius, std::min(spawnPos.x, static_cast<float>(window.getSize().x) - spawnerRadius));
        spawnPos.y = std::max(spawnerRadius, std::min(spawnPos.y, static_cast<float>(window.getSize().y) - spawnerRadius));

        purpleSpawners.emplace_back(spawnPos, healthMultiplier * 1.5f);
    }
}

void Game::initializeUpgradePool() {
    upgradePool.clear();
    upgradePool.emplace_back("player_speed_1", L"Проворство", L"+15% Скорость, -5% Макс. ХП",
        [](Player& p) {
            p.speed *= 1.15f;
            p.maxHealth *= 0.95f; // Напрямую изменяем maxHealth
            // Сразу корректируем текущее здоровье, если оно стало больше нового максимума
            if (p.health > p.maxHealth) {
                p.health = p.maxHealth;
            }
        });
    upgradePool.emplace_back("max_health_1", L"Крепость", L"+30 Макс. ХП, -7% Скорость",
        [](Player& p) {
            p.maxHealth += 30.f; // Напрямую изменяем maxHealth
            p.speed *= 0.93f;
            p.heal(30.f);        // Лечим (heal сам учтет новый maxHealth)
        });
    upgradePool.emplace_back("fire_rate_1", L"Скорострельность", L"-15% КД выстрела", // Убрали ", +7% неточность (пока нет)"
        [](Player& p) { p.shootCooldown = std::max(0.05f, p.shootCooldown * 0.85f); });
    upgradePool.emplace_back("bullet_damage_1", L"Убойность", L"+20% Урон пуль, -8% Скорострел.",
        [](Player& p) { p.currentBulletDamage *= 1.20f; p.shootCooldown *= 1.08f; });
    upgradePool.emplace_back("bullet_speed_1", L"Скорость пуль", L"+20% Скорость, -10% Размер",
        [](Player& p) { p.currentBulletSpeed *= 1.20f; p.currentBulletRadius *= 0.90f; });
    upgradePool.emplace_back("bullet_size_1", L"Размер пуль", L"+25% Радиус, -10% Скорость",
        [](Player& p) {
            p.currentBulletRadius *= 1.25f; // Увеличиваем радиус
            p.currentBulletSpeed *= 0.90f;  // Уменьшаем скорость
        });
    upgradePool.emplace_back("multishot", L"Мультивыстрел", L"+1 пуля, +10% КД выстрела",
        [](Player& p) { p.multiShotLevel++; p.shootCooldown *= 1.10f; });
    upgradePool.emplace_back("homing_shots", L"Самонаводка", L"Улучш. наводки, -10% урон пуль",
        [](Player& p) { p.hasHomingShots = true; p.homingStrengthFactor += 0.45f; });
    upgradePool.emplace_back("regeneration_1", L"Регенерация", L"+0.5 ХП/с, -10 Макс. ХП",
        [](Player& p) {
            p.hasRegeneration = true;
            p.regenerationRate += 0.5f;
            // Применяем штраф за этот конкретный полученный уровень регенерации
            p.maxHealth -= p.regenerationMaxHealthPenalty; // regenerationMaxHealthPenalty = 10.f
            if (p.health > p.maxHealth) {
                p.health = p.maxHealth;
            }
        });
    upgradePool.emplace_back("slowing_bullets_1", L"Ледяные пули", L"Замедляют врагов, -10% скорость этих пуль",
        [](Player& p) { p.hasSlowingBullets = true; });
    upgradePool.emplace_back("lifesteal_1", L"Вампиризм", L"+4% Вампиризм, -12% общий урон",
        [](Player& p) { p.hasLifesteal = true; p.lifestealFactor += 0.04f; });
    upgradePool.emplace_back("ricochet_1", L"Рикошет", L"+1 отскок, -25% урон после отскока",
        [](Player& p) { p.hasRicochetBullets = true; p.maxRicochets += 1; });
    upgradePool.emplace_back("chain_lightning_1", L"Цепная молния", L"+15% шанс, +12% КД",
        [](Player& p) { p.hasChainLightning = true; p.chainLightningChance = std::min(1.0f, p.chainLightningChance + 0.15f); });
    upgradePool.emplace_back("player_shield_1", L"Энергощит", L"Щит (1 удар/12с КД), -15 Макс. ХП",
        [](Player& p) {
            p.hasShield = true;
            p.maxHealth -= p.shieldMaxHealthPenaltyValue; // shieldMaxHealthPenaltyValue = 20.f (было 15 в описании, уточни)
            // Пусть будет как в коде Player.hpp: shieldMaxHealthPenaltyValue
            if (p.health > p.maxHealth) {
                p.health = p.maxHealth;
            }
        });
    upgradePool.emplace_back("berserk_1", L"Берсерк", L"Урон/скоростр.++ (<33%ХП), скорость--",
        [](Player& p) { p.hasBerserk = true; });
    upgradePool.emplace_back("ghost_bullets_1", L"Призрачные пули", L"+20% шанс пробить, -30% урон после",
        [](Player& p) { p.hasGhostBullets = true; p.ghostBulletChance = std::min(1.0f, p.ghostBulletChance + 0.20f); });
    upgradePool.emplace_back("adrenaline_rush", L"Адреналин", L"Бафф скорости/атаки после убийств (5с)",
        [](Player& p) { p.hasAdrenalineRush = true; });
    upgradePool.emplace_back("glass_cannon", L"Стеклянная пушка", L"+75% Урон пуль, -50% Макс. ХП",
        [](Player& p) {
            p.hasGlassCannon = true; // Устанавливаем флаг
            p.maxHealth *= 0.5f;     // Напрямую изменяем maxHealth
            if (p.health > p.maxHealth) {
                p.health = p.maxHealth;
            }
        });
    upgradePool.emplace_back("last_stand", L"Последний шанс", L"1 раз/комната: выжить с 1 ХП",
        [](Player& p) { p.hasLastStand = true; });
    upgradePool.emplace_back("shrapnel_bullets", L"Осколочные пули", L"Пули раскалываются (4 ос., 25% ур.)",
        [](Player& p) { p.hasShrapnelBullets = true; });
    upgradePool.emplace_back("dark_pact", L"Темный пакт", L"-20% МАКС ХП = 1 доп. улучшение!",
        [](Player& p) {
            p.canUseDarkPact = true; // Этот флаг используется в applyUpgrade для специальной логики
            // Уменьшение maxHealth происходит в Game::applyUpgrade, когда этот апгрейд выбран.
            // p.maxHealth *= 0.80f;
            // if (p.health > p.maxHealth) p.health = p.maxHealth;
        });
    //upgradePool.emplace_back("orbital_defender", L"Орб. Защитник", L"+1 вращающаяся сфера (пассивно)",
        //[](Player& p) { p.hasOrbitalDefender = true; p.orbitalCount = std::max(1, p.orbitalCount + 1); });
    upgradePool.emplace_back("toxic_cloud_on_kill", L"Трупный яд", L"30% шанс ядовитого облака при смерти врага",
        [](Player& p) { p.canSpawnToxicCloud = true; p.toxicCloudChance = 0.3f; });
    upgradePool.emplace_back("loot_magnet", L"Магнит Удачи", L"Предлагается +1 вариант улучшения",
        [](Player& p) { p.hasLootMagnet = true; });
    upgradePool.emplace_back("explosive_bullets", L"Взрывные пули", L"Пули взрываются (урон по области)",
        [](Player& p) { p.hasExplosiveBullets = true; });
    //upgradePool.emplace_back("ice_trail_player", L"Ледяной шлейф", L"Оставляет след, замедляющий врагов и вас",
        //[](Player& p) { p.hasIceTrail = true; });
}

void Game::updatePlayingState(float dt) {
    timeElapsedInRoom += dt; // Накапливаем время, проведенное в комнате

    // ИСПРАВЛЕННЫЙ ВЫЗОВ player.update
    player.update(dt, window, sf::Mouse::getPosition(window), bullets,
        enemies, yellowSquares, greenRhombuses,
        blueTriangles, purpleSpawners, blueMinions,
        sf::seconds(timeElapsedInRoom)); // Передаем sf::Time

    // Обновление пуль игрока
    for (auto& bullet : bullets) {
        bullet.update(dt, window, enemies, yellowSquares, greenRhombuses, blueTriangles, purpleSpawners, blueMinions);
    }
    // Обновление пуль врагов
    for (auto enemyBulletIt = enemyBullets.begin(); enemyBulletIt != enemyBullets.end(); ) {
        enemyBulletIt->update(dt, window, enemies, yellowSquares, greenRhombuses, blueTriangles, purpleSpawners, blueMinions);
        if (enemyBulletIt->shouldBeRemoved() || enemyBulletIt->isOffscreen(window)) {
            enemyBulletIt = enemyBullets.erase(enemyBulletIt);
        }
        else {
            ++enemyBulletIt;
        }
    }

    // Обновление врагов
    for (auto& enemy : enemies) enemy.update(dt, player);
    for (auto& square : yellowSquares) square.update(dt, player);
    for (auto& rhombus : greenRhombuses) rhombus.update(dt, player);
    for (auto& triangle : blueTriangles) triangle.update(dt, player, enemyBullets, &enemies, &yellowSquares, &greenRhombuses);
    for (auto& spawner : purpleSpawners) spawner.update(dt, player, blueMinions, static_cast<float>(currentRoomLevel));

    for (auto minionIt = blueMinions.begin(); minionIt != blueMinions.end(); ) {
        // В BluePentagonMinion::update теперь передается const sf::RenderWindow& window
        minionIt->update(dt, player, window);

        if (!minionIt->isAlive()) {
            minionIt = blueMinions.erase(minionIt);
        }
        else {
            ++minionIt;
        }
    }

    // Обновление визуальных эффектов
    for (auto it = visualEffects.begin(); it != visualEffects.end(); ) {
        it->lifetime -= dt;
        if (it->lifetime <= 0) {
            it = visualEffects.erase(it);
        }
        else {
            if (it->type == VisualEffect::Type::ToxicCloud) {
                auto damageInCloud = [&](auto& enemyVector) {
                    for (auto& enemy_in_cloud : enemyVector) {
                        if (enemy_in_cloud.isAlive()) {
                            sf::Vector2f toCloud = enemy_in_cloud.getPosition() - it->position;
                            if ((toCloud.x * toCloud.x + toCloud.y * toCloud.y) < (it->radius * it->radius)) {
                                enemy_in_cloud.takeDamage(player.toxicCloudDamagePerSecond * dt);
                            }
                        }
                    }
                    };
                damageInCloud(enemies); damageInCloud(yellowSquares); damageInCloud(greenRhombuses);
                damageInCloud(blueTriangles); damageInCloud(purpleSpawners); damageInCloud(blueMinions);
            }
            ++it;
        }
    }

    std::vector<Bullet> newBulletsFromEffects;

    for (auto bulletIt = bullets.begin(); bulletIt != bullets.end();) {
        bool bullet_should_be_removed_after_hit = true;
        bool bullet_hit_an_enemy_this_frame = false;
        sf::Vector2f hitEnemyPositionForChain;
        sf::Vector2f bulletImpactPosition = bulletIt->getPosition();
        float originalBulletDamage = bulletIt->getDamage();

        auto handleEnemyHit =
            [&](auto& enemy_obj_ref) -> bool {
            if (bulletIt->getRadius() > 0 && enemy_obj_ref.isAlive() &&
                enemy_obj_ref.isHitByBullet(bulletIt->getPosition(), bulletIt->getRadius())) {
                float actualDamageToApply = bulletIt->getDamage();
                enemy_obj_ref.takeDamage(actualDamageToApply);
                hitEnemyPositionForChain = enemy_obj_ref.getPosition();
                bulletImpactPosition = enemy_obj_ref.getPosition();
                bullet_hit_an_enemy_this_frame = true;
                if (player.hasLifesteal) player.heal(actualDamageToApply * player.lifestealFactor);
                if (bulletIt->causesSlow()) enemy_obj_ref.applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration());
                if (bulletIt->canPierce() && !bulletIt->hasPiercedOnce()) {
                    if (static_cast<float>(rand()) / RAND_MAX < bulletIt->getPierceChance()) {
                        bullet_should_be_removed_after_hit = false;
                        bulletIt->setPierced();
                    }
                }
                return true;
            }
            return false;
            };

        bool hitProcessedThisBullet = false;
        for (auto& current_enemy : enemies) { if (handleEnemyHit(current_enemy)) { hitProcessedThisBullet = true; if (bullet_should_be_removed_after_hit) break; } }
        if (!hitProcessedThisBullet || !bullet_should_be_removed_after_hit) {
            for (auto& current_square : yellowSquares) { if (handleEnemyHit(current_square)) { hitProcessedThisBullet = true; if (bullet_should_be_removed_after_hit) break; } }
        }
        if (!hitProcessedThisBullet || !bullet_should_be_removed_after_hit) {
            for (auto& current_rhombus : greenRhombuses) { if (handleEnemyHit(current_rhombus)) { hitProcessedThisBullet = true; if (bullet_should_be_removed_after_hit) break; } }
        }
        if (!hitProcessedThisBullet || !bullet_should_be_removed_after_hit) {
            for (auto& current_triangle : blueTriangles) { if (handleEnemyHit(current_triangle)) { hitProcessedThisBullet = true; if (bullet_should_be_removed_after_hit) break; } }
        }
        if (!hitProcessedThisBullet || !bullet_should_be_removed_after_hit) {
            for (auto& current_spawner : purpleSpawners) { if (handleEnemyHit(current_spawner)) { hitProcessedThisBullet = true; if (bullet_should_be_removed_after_hit) break; } }
        }
        if (!hitProcessedThisBullet || !bullet_should_be_removed_after_hit) {
            for (auto& current_minion : blueMinions) { if (handleEnemyHit(current_minion)) { hitProcessedThisBullet = true; if (bullet_should_be_removed_after_hit) break; } }
        }

        bool advance_iterator_normally_flag = true;

        if (bullet_hit_an_enemy_this_frame) {
            bool effect_consumed_bullet = false; // Флаг, что спецэффект (взрыв/осколки) уничтожил пулю

            // 1. Эффект взрыва (если есть)
            // Он срабатывает независимо от других и "потребляет" пулю.
            if (bulletIt->isExplosive() && player.hasExplosiveBullets) {
                visualEffects.emplace_back(VisualEffect::Type::Explosion, bulletImpactPosition, bulletIt->getExplosiveAoERadius(), sf::Color(255, 100, 0, 200), 0.35f);
                float aoeRadius = bulletIt->getExplosiveAoERadius();
                // originalBulletDamage - это урон пули до применения этого конкретного эффекта.
                // Если у взрывных пуль прямой урон меньше (explosiveBulletDirectHitMultiplier), то этот множитель уже учтен
                // при создании пули в player.currentBulletDamage. Здесь AoE урон базируется на этом уже уменьшенном прямом уроне.
                float aoeDamage = bulletIt->getDamage() * bulletIt->getExplosiveAoEDamageFactor(); // Используем текущий урон пули для расчета AoE

                auto applyAreaDamage = [&](auto& enemyVector) {
                    for (auto& vic : enemyVector) {
                        if (vic.isAlive()) {
                            // Проверяем, что это не тот же враг, в которого попала пуля (если он уже получил урон от прямого попадания)
                            // Однако, для простоты AoE может дамажить и его, если он в радиусе.
                            // Обычно, урон от прямого попадания и AoE не стакаются на первичной цели, либо AoE не дамажит первичную цель.
                            // В текущей реализации applyAreaDamage просто наносит урон всем в радиусе.
                            sf::Vector2f toVic = vic.getPosition() - bulletImpactPosition;
                            if ((toVic.x * toVic.x + toVic.y * toVic.y) < (aoeRadius * aoeRadius)) {
                                vic.takeDamage(aoeDamage);
                                // Замедление от взрыва, если пуля замедляющая
                                if (bulletIt->causesSlow()) vic.applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration());
                            }
                        }
                    }
                    };
                applyAreaDamage(enemies);
                applyAreaDamage(yellowSquares);
                applyAreaDamage(greenRhombuses);
                applyAreaDamage(blueTriangles);
                applyAreaDamage(purpleSpawners);
                applyAreaDamage(blueMinions);

                effect_consumed_bullet = true; // Взрыв уничтожает основную пулю
            }

            // 2. Эффект осколков (если есть)
            // Он также срабатывает независимо и "потребляет" пулю.
            // Если был и взрыв, и осколки, оба эффекта произойдут, и пуля будет считаться потребленной.
            if (bulletIt->createsShrapnel() && player.hasShrapnelBullets) {
                int shrapCount = bulletIt->getShrapnelCount();
                // Урон осколков должен базироваться на УРОНЕ ИСХОДНОЙ ПУЛИ ДО ВСЕХ ЭФФЕКТОВ,
                // или на текущем уроне пули (bulletIt->getDamage()), если это предполагается.
                // originalBulletDamage был сохранен ранее.
                float shrapnelBaseDamage = originalBulletDamage; // Используем урон пули до всех модификаторов этого кадра

                float shrapDmgFactorForShrapnel = bulletIt->getShrapnelDamageFactor();
                for (int i_shrap = 0; i_shrap < shrapCount; ++i_shrap) {
                    float angle_shrap_rad = static_cast<float>(rand() % 360) * (static_cast<float>(M_PI) / 180.f);
                    sf::Vector2f shrapDirVec(std::cos(angle_shrap_rad), std::sin(angle_shrap_rad));

                    // Осколки - это новые пули, они не наследуют все спецэффекты родительской пули (например, они не взрываются снова и не создают еще осколки)
                    // Передаем false для большинства спецэффектов осколков.
                    newBulletsFromEffects.emplace_back(
                        bulletImpactPosition, shrapDirVec, shrapnelBaseDamage * shrapDmgFactorForShrapnel,
                        player.BASE_BULLET_SPEED * 0.75f, player.BASE_BULLET_RADIUS * 0.5f, // Скорость и радиус осколков
                        false, 0.f,                                                              // No homing
                        bulletIt->causesSlow(), bulletIt->getSlowDuration(), bulletIt->getSlowFactor(), // Осколки могут наследовать замедление
                        false, 0, 0.f,                                                              // No ricochet
                        false, 0.f, 0.f, 0.f,                                                       // No chain lightning
                        false, 0.f, 0.f,                                                              // No ghosting
                        false, 0.f, 0.f,                                                              // No explosive (сами осколки)
                        false, 0, 0.f,                                                              // No shrapnel (сами осколки не создают еще осколки)
                        &enemies, &yellowSquares, &greenRhombuses, &blueTriangles, &purpleSpawners, &blueMinions
                    );
                }
                effect_consumed_bullet = true; // Создание осколков также уничтожает основную пулю
            }

            // 3. Эффект цепной молнии
            // Срабатывает только если не было взрыва И не было осколков от этой пули,
            // И если пуля еще не пронзила (bullet_should_be_removed_after_hit был бы false для пронзающей).
            if (!effect_consumed_bullet && bulletIt->canChainLightning() && !bulletIt->hasChainedAlready() && bullet_should_be_removed_after_hit) {
                if (static_cast<float>(rand()) / RAND_MAX < bulletIt->getChainChance()) {
                    float minChainDistSqVal = bulletIt->getChainRange() * bulletIt->getChainRange();
                    Enemy* localTargetEnemyPtr = nullptr;
                    YellowSquareEnemy* localTargetSquarePtr = nullptr;
                    GreenRhombusEnemy* localTargetRhombusPtr = nullptr;
                    BlueTriangleEnemy* localTargetTrianglePtr = nullptr;
                    PurpleHexagonSpawner* localTargetSpawnerPtr = nullptr;
                    BluePentagonMinion* localTargetMinionPtr = nullptr;

                    auto findChainTargetLambda =
                        [&](auto& enemyVector, auto& currentTypeTargetLambdaPtr,
                            auto& otherPtr1, auto& otherPtr2, auto& otherPtr3, auto& otherPtr4, auto& otherPtr5,
                            const sf::Vector2f& originHitPos) {
                                for (auto& potentialTarget : enemyVector) {
                                    if (potentialTarget.isAlive() && potentialTarget.getPosition() != originHitPos) { // Не целимся в того же врага
                                        sf::Vector2f toPotential = potentialTarget.getPosition() - originHitPos;
                                        float distSq = toPotential.x * toPotential.x + toPotential.y * toPotential.y;
                                        if (distSq < minChainDistSqVal && distSq > 0.1f) { // distSq > 0.1f чтобы избежать проблем с нулевым расстоянием
                                            minChainDistSqVal = distSq;
                                            currentTypeTargetLambdaPtr = &potentialTarget;
                                            if (otherPtr1) otherPtr1 = nullptr; if (otherPtr2) otherPtr2 = nullptr;
                                            if (otherPtr3) otherPtr3 = nullptr; if (otherPtr4) otherPtr4 = nullptr;
                                            if (otherPtr5) otherPtr5 = nullptr;
                                        }
                                    }
                                }
                        };
                    findChainTargetLambda(enemies, localTargetEnemyPtr, localTargetSquarePtr, localTargetRhombusPtr, localTargetTrianglePtr, localTargetSpawnerPtr, localTargetMinionPtr, hitEnemyPositionForChain);
                    findChainTargetLambda(yellowSquares, localTargetSquarePtr, localTargetEnemyPtr, localTargetRhombusPtr, localTargetTrianglePtr, localTargetSpawnerPtr, localTargetMinionPtr, hitEnemyPositionForChain);
                    findChainTargetLambda(greenRhombuses, localTargetRhombusPtr, localTargetEnemyPtr, localTargetSquarePtr, localTargetTrianglePtr, localTargetSpawnerPtr, localTargetMinionPtr, hitEnemyPositionForChain);
                    findChainTargetLambda(blueTriangles, localTargetTrianglePtr, localTargetEnemyPtr, localTargetSquarePtr, localTargetRhombusPtr, localTargetSpawnerPtr, localTargetMinionPtr, hitEnemyPositionForChain);
                    findChainTargetLambda(purpleSpawners, localTargetSpawnerPtr, localTargetEnemyPtr, localTargetSquarePtr, localTargetRhombusPtr, localTargetTrianglePtr, localTargetMinionPtr, hitEnemyPositionForChain);
                    findChainTargetLambda(blueMinions, localTargetMinionPtr, localTargetEnemyPtr, localTargetSquarePtr, localTargetRhombusPtr, localTargetTrianglePtr, localTargetSpawnerPtr, hitEnemyPositionForChain);

                    float chainDmg = originalBulletDamage * bulletIt->getChainDamageFactor(); // Урон молнии от первоначального урона пули
                    bool didChainOccur = false;
                    sf::Vector2f chainEndPosition = hitEnemyPositionForChain;

                    if (localTargetEnemyPtr) { localTargetEnemyPtr->takeDamage(chainDmg); if (bulletIt->causesSlow()) localTargetEnemyPtr->applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration()); didChainOccur = true; chainEndPosition = localTargetEnemyPtr->getPosition(); }
                    else if (localTargetSquarePtr) { localTargetSquarePtr->takeDamage(chainDmg); if (bulletIt->causesSlow()) localTargetSquarePtr->applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration()); didChainOccur = true; chainEndPosition = localTargetSquarePtr->getPosition(); }
                    else if (localTargetRhombusPtr) { localTargetRhombusPtr->takeDamage(chainDmg); if (bulletIt->causesSlow()) localTargetRhombusPtr->applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration()); didChainOccur = true; chainEndPosition = localTargetRhombusPtr->getPosition(); }
                    else if (localTargetTrianglePtr) { localTargetTrianglePtr->takeDamage(chainDmg); if (bulletIt->causesSlow()) localTargetTrianglePtr->applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration()); didChainOccur = true; chainEndPosition = localTargetTrianglePtr->getPosition(); }
                    else if (localTargetSpawnerPtr) { localTargetSpawnerPtr->takeDamage(chainDmg); if (bulletIt->causesSlow()) localTargetSpawnerPtr->applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration()); didChainOccur = true; chainEndPosition = localTargetSpawnerPtr->getPosition(); }
                    else if (localTargetMinionPtr) { localTargetMinionPtr->takeDamage(chainDmg); if (bulletIt->causesSlow()) localTargetMinionPtr->applySlow(bulletIt->getSlowFactor(), bulletIt->getSlowDuration()); didChainOccur = true; chainEndPosition = localTargetMinionPtr->getPosition(); }

                    if (didChainOccur) {
                        visualEffects.emplace_back(VisualEffect::Type::ChainLightning, hitEnemyPositionForChain, chainEndPosition, sf::Color::Cyan, 0.15f);
                        bulletIt->setChained(); // Помечаем, что молния сработала
                        // Реши, уничтожает ли цепная молния пулю. Обычно нет, если только это не последний ее эффект.
                        // Если да: effect_consumed_bullet = true;
                    }
                }
                else {
                    // Если шанс не сработал, но пуля могла его иметь, помечаем, чтобы не пытаться снова для этой пули.
                    if (bulletIt->canChainLightning()) bulletIt->setChained();
                }
            }

            // Решение об удалении исходной пули:
            // Пуля удаляется, если:
            // 1. Сработал эффект, который ее "потребляет" (взрыв или осколки).
            // 2. ИЛИ это было обычное попадание не пронзающей пули (bullet_should_be_removed_after_hit было true).
            if (effect_consumed_bullet || bullet_should_be_removed_after_hit) {
                bulletIt = bullets.erase(bulletIt);
                advance_iterator_normally_flag = false;
            }
        }

        if (advance_iterator_normally_flag) {
            if (bulletIt->shouldBeRemoved() || (bulletIt->isOffscreen(window) && (!bulletIt->canRicochetBullet() || bulletIt->getRicochetCount() >= bulletIt->getMaxRicochetsAllowed()))) {
                bulletIt = bullets.erase(bulletIt);
            }
            else {
                ++bulletIt;
            }
        }
    }
    bullets.insert(bullets.end(), std::make_move_iterator(newBulletsFromEffects.begin()), std::make_move_iterator(newBulletsFromEffects.end()));
    newBulletsFromEffects.clear();

    for (auto enemyBulletIt = enemyBullets.begin(); enemyBulletIt != enemyBullets.end(); ) {
        float dx_p = player.getPosition().x - enemyBulletIt->getPosition().x;
        float dy_p = player.getPosition().y - enemyBulletIt->getPosition().y;
        float dist_p_eb = std::sqrt(dx_p * dx_p + dy_p * dy_p);
        if (dist_p_eb < player.getRadius() + enemyBulletIt->getRadius()) {
            player.takeDamage(enemyBulletIt->getDamage());
            enemyBulletIt = enemyBullets.erase(enemyBulletIt);
        }
        else if (enemyBulletIt->isOffscreen(window)) {
            enemyBulletIt = enemyBullets.erase(enemyBulletIt);
        }
        else {
            ++enemyBulletIt;
        }
    }

    if (!player.isAlive()) {
        finalRoomLevelOnDeath = currentRoomLevel;
        currentState = GameState::GameOver;
    }

    auto processEnemyDeathEffectsLambda = [&](auto& dead_enemy_obj_ref, const sf::Vector2f& deathPosition) {
        (void)dead_enemy_obj_ref;
        if (player.canSpawnToxicCloud && static_cast<float>(rand()) / RAND_MAX < player.toxicCloudChance) {
            visualEffects.emplace_back(VisualEffect::Type::ToxicCloud, deathPosition, player.toxicCloudRadius, sf::Color(0, 180, 50, 120), player.toxicCloudDuration);
        }
        if (player.hasAdrenalineRush) {
            player.triggerAdrenaline();
        }
        };

    for (auto squareIt = yellowSquares.begin(); squareIt != yellowSquares.end();) {
        bool removedThisIterationSquare = false;
        if (!squareIt->isAlive()) {
            processEnemyDeathEffectsLambda(*squareIt, squareIt->getPosition());
            if (squareIt->shouldSpawnChildren()) {
                sf::Vector2f parentPos = squareIt->getPosition();
                for (int i_child = 0; i_child < 3; ++i_child) {
                    float angleOffset = (2.f * static_cast<float>(M_PI) / 3.f) * i_child;
                    float spawnDist = 30.f;
                    sf::Vector2f childPos = parentPos + sf::Vector2f(std::cos(angleOffset) * spawnDist, std::sin(angleOffset) * spawnDist);

                    float childHealth = 3.f;
                    float childSpeed = 2.f;
                    float childRadius = 10.f; // МОЖНО СДЕЛАТЬ ИХ МЕНЬШЕ, ЕСЛИ ХОТИТЕ

                    // Создаем ребенка
                    enemies.emplace_back(childPos, childHealth, childSpeed);

                    // Получаем ссылку на только что добавленного ребенка
                    // и устанавливаем ему цвет и, если нужно, другой радиус
                    if (!enemies.empty()) {
                        Enemy& newChild = enemies.back();
                        newChild.setColor(sf::Color::Yellow); // Устанавливаем желтый цвет
                    }
                }
                squareIt->spawnedChildren();
            }
        }
        if (!squareIt->isAlive() && !squareIt->shouldSpawnChildren()) {
            squareIt = yellowSquares.erase(squareIt);
            removedThisIterationSquare = true;
        }
        if (!removedThisIterationSquare) {
            ++squareIt;
        }
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [&](const Enemy& e) { if (!e.isAlive()) { processEnemyDeathEffectsLambda(e, e.getPosition()); return true; } return false; }), enemies.end());
    greenRhombuses.erase(std::remove_if(greenRhombuses.begin(), greenRhombuses.end(),
        [&](const GreenRhombusEnemy& r) { if (!r.isAlive()) { processEnemyDeathEffectsLambda(r, r.getPosition()); return true; } return false; }), greenRhombuses.end());
    blueTriangles.erase(std::remove_if(blueTriangles.begin(), blueTriangles.end(),
        [&](const BlueTriangleEnemy& bt) { if (!bt.isAlive()) { processEnemyDeathEffectsLambda(bt, bt.getPosition()); return true; } return false; }), blueTriangles.end());
    purpleSpawners.erase(std::remove_if(purpleSpawners.begin(), purpleSpawners.end(),
        [&](const PurpleHexagonSpawner& ps) { if (!ps.isAlive()) { processEnemyDeathEffectsLambda(ps, ps.getPosition()); return true; } return false; }), purpleSpawners.end());
    blueMinions.erase(std::remove_if(blueMinions.begin(), blueMinions.end(),
        [&](const BluePentagonMinion& bm) { if (!bm.isAlive()) { return true; } return false; }), blueMinions.end());


    float timeRemaining = currentRoomDuration - timeElapsedInRoom;
    bool allEnemiesDefeated = enemies.empty() && yellowSquares.empty() && greenRhombuses.empty() &&
        blueTriangles.empty() && purpleSpawners.empty() && blueMinions.empty();

    // Логика завершения комнаты в зависимости от режима
    if (experimentalModeActive) { // Режим "Убей всех"
        if (allEnemiesDefeated && currentRoomLevel > 0) { // Все враги убиты
            if (player.isAlive()) { // Убедимся, что игрок жив
                currentState = GameState::UpgradeSelection;
                generateUpgradeChoices();
            }
        }
        else if (timeRemaining <= 0 && !allEnemiesDefeated) { // Время вышло, а враги остались
            finalRoomLevelOnDeath = currentRoomLevel; // Поражение
            currentState = GameState::GameOver;
        }
    }
    else { // Режим "Выживание" (стандартный)
        // Условие победы: время вышло ИЛИ всех врагов убил досрочно
        // (и это не первая комната, где currentRoomLevel == 0, хотя у вас он всегда > 0 здесь)
        if (timeRemaining <= 0 || (allEnemiesDefeated && currentRoomLevel > 0)) {
            if (player.isAlive()) { // Убедимся, что игрок жив
                currentState = GameState::UpgradeSelection;
                generateUpgradeChoices();
            }
        }
    }

    // Отдельно проверяем, не умер ли игрок (это может случиться в любой момент)
    if (!player.isAlive()) {
        finalRoomLevelOnDeath = currentRoomLevel;
        currentState = GameState::GameOver;
    }

    // Обновление текстов HUD (остается как было)
    std::wstringstream ssTimer; ssTimer << L"Время: " << std::fixed << std::setprecision(1) << std::max(0.f, timeRemaining); timerText.setString(ssTimer.str());
    roomLevelText.setString(L"Комната: " + std::to_wstring(currentRoomLevel));
    std::wstringstream ssHealth; ssHealth << L"Жизни: " << static_cast<int>(player.health) << "/" << static_cast<int>(player.maxHealth); healthText.setString(ssHealth.str());
}

void Game::applyUpgrade(int choiceIndex) {
    if (choiceIndex >= 0 && static_cast<size_t>(choiceIndex) < currentOfferedUpgrades.size()) {
        const auto& chosenUpgrade = currentOfferedUpgrades[choiceIndex];
        bool isDarkPactSelected = (chosenUpgrade.id == "dark_pact" && player.canUseDarkPact);

        if (isDarkPactSelected) {
            player.maxHealth *= 0.80f;
            if (player.health > player.maxHealth) player.health = player.maxHealth;
            player.appliedUpgradeDescriptions.push_back(L"Темный Пакт: Жертва принесена!");

            std::vector<Upgrade> availableBonusUpgrades;
            for (const auto& upg : upgradePool) {
                if (upg.id == "dark_pact") continue;
                if (upg.id == "player_shield_1" && player.hasShield) continue;
                if (upg.id == "berserk_1" && player.hasBerserk) continue;
                if (upg.id == "slowing_bullets_1" && player.hasSlowingBullets) continue;
                availableBonusUpgrades.push_back(upg);
            }

            if (!availableBonusUpgrades.empty()) {
                int randomBonusIndex = rand() % availableBonusUpgrades.size();
                const auto& bonusUpgrade = availableBonusUpgrades[randomBonusIndex];
                bonusUpgrade.applyFunc(player);

                std::wstring bonusBaseName = L"";
                size_t bonusBracketPos = bonusUpgrade.name.find(L" (");
                if (bonusBracketPos != std::wstring::npos) bonusBaseName = bonusUpgrade.name.substr(0, bonusBracketPos);
                else bonusBaseName = bonusUpgrade.name;
                player.appliedUpgradeDescriptions.push_back(L"(Пакт!) " + bonusBaseName + L": " + bonusUpgrade.description);
            }
            player.canUseDarkPact = false;
        }
        else {
            chosenUpgrade.applyFunc(player);
        }

        player.recalculateStats();

        std::wstring baseNameDisplay = L"";
        size_t bracketPosDisplayName = chosenUpgrade.name.find(L" (");
        if (bracketPosDisplayName != std::wstring::npos) baseNameDisplay = chosenUpgrade.name.substr(0, bracketPosDisplayName);
        else baseNameDisplay = chosenUpgrade.name;

        if (chosenUpgrade.id == "multishot" || chosenUpgrade.id == "homing_shots" ||
            chosenUpgrade.id == "regeneration_1" || chosenUpgrade.id == "lifesteal_1" ||
            chosenUpgrade.id == "ricochet_1" || chosenUpgrade.id == "chain_lightning_1" ||
            chosenUpgrade.id == "ghost_bullets_1") {
            int level = 0;
            if (chosenUpgrade.id == "multishot") level = player.multiShotLevel;
            else if (chosenUpgrade.id == "homing_shots") level = static_cast<int>(player.homingStrengthFactor / 0.4f);
            else if (chosenUpgrade.id == "regeneration_1") level = static_cast<int>(player.regenerationRate / 0.5f);
            else if (chosenUpgrade.id == "lifesteal_1") level = static_cast<int>(player.lifestealFactor / 0.04f);
            else if (chosenUpgrade.id == "ricochet_1") level = player.maxRicochets;
            else if (chosenUpgrade.id == "chain_lightning_1") level = static_cast<int>(player.chainLightningChance / 0.15f);
            else if (chosenUpgrade.id == "ghost_bullets_1") level = static_cast<int>(player.ghostBulletChance / 0.20f);
            std::wstring newDescWithLevel = baseNameDisplay + L" (Ур. " + std::to_wstring(level) + L")" + L": " + chosenUpgrade.description;
            bool foundAndUpdated = false;
            for (auto& appliedDesc : player.appliedUpgradeDescriptions) {
                if (appliedDesc.rfind(baseNameDisplay, 0) == 0) { appliedDesc = newDescWithLevel; foundAndUpdated = true; break; }
            }
            if (!foundAndUpdated && !isDarkPactSelected) {
                player.appliedUpgradeDescriptions.push_back(newDescWithLevel);
            }
        }
        else if (!isDarkPactSelected) {
            bool foundNonStacking = false;
            for (const auto& desc : player.appliedUpgradeDescriptions) {
                if (desc.rfind(chosenUpgrade.name, 0) == 0) { foundNonStacking = true; break; }
            }
            if (!foundNonStacking) {
                player.appliedUpgradeDescriptions.push_back(chosenUpgrade.name + L": " + chosenUpgrade.description);
            }
        }

        startNewRoom();
        currentState = GameState::Playing;
    }
}

void Game::generateUpgradeChoices() {
    currentOfferedUpgrades.clear();
    upgradeChoiceTexts.clear();
    upgradeChoiceBoxes.clear();
    upgradeSelectionTitleText.setString(L"Комната зачищена! Выберите улучшение (1, 2 или 3):");
    sf::FloatRect titleBounds_ug_gen = upgradeSelectionTitleText.getLocalBounds();
    upgradeSelectionTitleText.setOrigin(titleBounds_ug_gen.left + titleBounds_ug_gen.width / 2.0f, titleBounds_ug_gen.top + titleBounds_ug_gen.height / 2.0f);
    upgradeSelectionTitleText.setPosition(static_cast<float>(window.getSize().x) / 2.0f, 100.f);
    if (upgradePool.empty()) return;
    std::vector<int> indices(upgradePool.size());
    std::iota(indices.begin(), indices.end(), 0);
    std::shuffle(indices.begin(), indices.end(), rng);
    int numChoices = player.hasLootMagnet ? 4 : 3;
    numChoices = std::min(numChoices, static_cast<int>(upgradePool.size()));
    std::vector<std::string> chosenUpgradeIdsThisTurn_gen;
    currentOfferedUpgrades.clear();
    for (int k_gen = 0; currentOfferedUpgrades.size() < numChoices && k_gen < static_cast<int>(upgradePool.size()); ++k_gen) {
        const auto& potentialUpgrade = upgradePool[indices[k_gen]];
        bool skip_gen = false;

        // Существующие проверки на уникальность/условия
        if (potentialUpgrade.id == "player_shield_1" && player.hasShield) skip_gen = true;
        if (potentialUpgrade.id == "berserk_1" && player.hasBerserk) skip_gen = true;
        if (potentialUpgrade.id == "slowing_bullets_1" && player.hasSlowingBullets) skip_gen = true;
        if (potentialUpgrade.id == "dark_pact" && !player.canUseDarkPact) skip_gen = true;

        // ИСПРАВЛЕНО: Добавляем проверки для других не-стакающихся улучшений
        if (potentialUpgrade.id == "shrapnel_bullets" && player.hasShrapnelBullets) skip_gen = true;
        if (potentialUpgrade.id == "glass_cannon" && player.hasGlassCannon) skip_gen = true;
        if (potentialUpgrade.id == "last_stand" && player.hasLastStand) skip_gen = true;
        if (potentialUpgrade.id == "loot_magnet" && player.hasLootMagnet) skip_gen = true;
        if (potentialUpgrade.id == "explosive_bullets" && player.hasExplosiveBullets) skip_gen = true;
        if (potentialUpgrade.id == "toxic_cloud_on_kill" && player.canSpawnToxicCloud) skip_gen = true;
        if (potentialUpgrade.id == "adrenaline_rush" && player.hasAdrenalineRush) skip_gen = true;
        // Если раскомментируете другие уникальные апгрейды, добавьте их сюда:
        // if (potentialUpgrade.id == "orbital_defender" && player.hasOrbitalDefender) skip_gen = true;
        // if (potentialUpgrade.id == "ice_trail_player" && player.hasIceTrail) skip_gen = true;


        for (const auto& chosenId_gen : chosenUpgradeIdsThisTurn_gen) {
            if (potentialUpgrade.id == chosenId_gen) { skip_gen = true; break; }
        }
        if (!skip_gen) {
            currentOfferedUpgrades.push_back(potentialUpgrade);
            chosenUpgradeIdsThisTurn_gen.push_back(potentialUpgrade.id);
        }
    }
    float startY_ug_gen = 200.f; float spacingY_ug_gen = 100.f; float boxWidth_ug_gen = 500.f; float boxHeight_ug_gen = 90.f;
    for (size_t j_gen = 0; j_gen < currentOfferedUpgrades.size(); ++j_gen) {
        sf::Text choiceText; choiceText.setFont(gameFont);
        std::wstring displayName_gen = currentOfferedUpgrades[j_gen].name;
        std::wstring effectDescription_gen = L"\n   " + currentOfferedUpgrades[j_gen].description;
        if (currentOfferedUpgrades[j_gen].id == "multishot") displayName_gen += L" (Текущий: " + std::to_wstring(player.multiShotLevel) + L" -> След. ур: " + std::to_wstring(player.multiShotLevel + 1) + L" пули)";
        else if (currentOfferedUpgrades[j_gen].id == "homing_shots") displayName_gen += L" (Усилить наводку)";
        else if (currentOfferedUpgrades[j_gen].id == "regeneration_1") displayName_gen += L" (Текущий: " + std::to_wstring(static_cast<int>(player.regenerationRate)) + L" -> След. ур: +" + std::to_wstring(static_cast<int>(player.regenerationRate) + 1) + L" ХП/с)";
        else if (currentOfferedUpgrades[j_gen].id == "lifesteal_1") displayName_gen += L" (Текущий: " + std::to_wstring(static_cast<int>(player.lifestealFactor * 100)) + L"% -> След. ур: +" + std::to_wstring(static_cast<int>((player.lifestealFactor + 0.04f) * 100)) + L"%)";
        else if (currentOfferedUpgrades[j_gen].id == "ricochet_1") displayName_gen += L" (Текущий: " + std::to_wstring(player.maxRicochets) + L" -> След. ур: +" + std::to_wstring(player.maxRicochets + 1) + L" отскок)";
        else if (currentOfferedUpgrades[j_gen].id == "chain_lightning_1") displayName_gen += L" (Текущий: " + std::to_wstring(static_cast<int>(player.chainLightningChance * 100)) + L"% -> След. ур: +" + std::to_wstring(static_cast<int>((player.chainLightningChance + 0.15f) * 100)) + L"%)";
        else if (currentOfferedUpgrades[j_gen].id == "ghost_bullets_1") displayName_gen += L" (Текущий: " + std::to_wstring(static_cast<int>(player.ghostBulletChance * 100)) + L"% -> След. ур: +" + std::to_wstring(static_cast<int>((player.ghostBulletChance + 0.20f) * 100)) + L"%)";
        choiceText.setString(std::to_wstring(j_gen + 1) + L". " + displayName_gen + effectDescription_gen);
        choiceText.setCharacterSize(15); choiceText.setFillColor(sf::Color::White);
        sf::FloatRect textBounds_choice_ug_gen = choiceText.getLocalBounds();
        choiceText.setOrigin(textBounds_choice_ug_gen.left, textBounds_choice_ug_gen.top);
        choiceText.setPosition(static_cast<float>(window.getSize().x) / 2.0f - boxWidth_ug_gen / 2.f + 15.f, startY_ug_gen + j_gen * spacingY_ug_gen - boxHeight_ug_gen / 2.f + 7.f);
        upgradeChoiceTexts.push_back(choiceText);
        sf::RectangleShape box_ug_gen(sf::Vector2f(boxWidth_ug_gen, boxHeight_ug_gen));
        box_ug_gen.setFillColor(sf::Color(70, 70, 70, 200)); box_ug_gen.setOutlineColor(sf::Color::Cyan); box_ug_gen.setOutlineThickness(2.f);
        box_ug_gen.setOrigin(boxWidth_ug_gen / 2.f, boxHeight_ug_gen / 2.f); box_ug_gen.setPosition(static_cast<float>(window.getSize().x) / 2.0f, startY_ug_gen + j_gen * spacingY_ug_gen);
        upgradeChoiceBoxes.push_back(box_ug_gen);
    }
}