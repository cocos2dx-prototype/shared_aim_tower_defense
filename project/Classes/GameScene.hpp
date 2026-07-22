//
//  GameScene.hpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#ifndef GameScene_hpp
#define GameScene_hpp

#pragma once

#include "cocos2d.h"
#include <vector>

class Enemy;
class Tower;
class Projectile;

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();

    CREATE_FUNC(GameScene);

    virtual bool init() override;

private:
    // -------------------------------------------------------------------------
    // Scene Setup
    // -------------------------------------------------------------------------

    void setupBackground();
    void setupPath();
    void setupEndpoints();
    void setupUI();
    void setupInput();

    // -------------------------------------------------------------------------
    // Game Loop
    // -------------------------------------------------------------------------

    void update(float deltaTime);

    // -------------------------------------------------------------------------
    // Enemy
    // -------------------------------------------------------------------------

    void spawnEnemy();
    void updateEnemies(float deltaTime);
    void removeFinishedEnemies();

    // -------------------------------------------------------------------------
    // Towers
    // -------------------------------------------------------------------------

    void updateTowers(float deltaTime);
    void fireTower(Tower* tower);

    // -------------------------------------------------------------------------
    // Projectiles
    // -------------------------------------------------------------------------

    void updateProjectiles(float deltaTime);
    void removeFinishedProjectiles();

    // -------------------------------------------------------------------------
    // Placement
    // -------------------------------------------------------------------------

    void updatePlacementPreview();
    bool isValidTowerPlacement(
        const cocos2d::Vec2& position
    ) const;

    bool isInsidePlayableArea(
        const cocos2d::Vec2& position
    ) const;

    bool isOutsidePath(
        const cocos2d::Vec2& position
    ) const;

    bool isFarEnoughFromTowers(
        const cocos2d::Vec2& position
    ) const;

    // -------------------------------------------------------------------------
    // Input
    // -------------------------------------------------------------------------

    void onMouseMove(
        cocos2d::Event* event
    );

    void onMouseDown(
        cocos2d::EventMouse* mouseEvent
    );

//    void onMouseUp(
//        cocos2d::Event* event
//    );

    void onKeyPressed(
        cocos2d::EventKeyboard::KeyCode keyCode,
        cocos2d::Event* event
    );

    // -------------------------------------------------------------------------
    // Buy Tower
    // -------------------------------------------------------------------------

    void enterPlacementMode();
    void cancelPlacementMode();
    void placeTower();

    // -------------------------------------------------------------------------
    // Game State
    // -------------------------------------------------------------------------

    void loseLife();

    void enterGameOver();

    void restartGame();

    // -------------------------------------------------------------------------
    // UI
    // -------------------------------------------------------------------------

    void updateHUD();

    void updateBuyButton();

    // -------------------------------------------------------------------------
    // Helpers
    // -------------------------------------------------------------------------

    cocos2d::Vec2 getMousePosition(
        cocos2d::EventMouse* eventMouse
    ) const;

private:
    // -------------------------------------------------------------------------
    // Scene Nodes
    // -------------------------------------------------------------------------

    cocos2d::Node* _gameplayLayer = nullptr;
    cocos2d::Node* _uiLayer = nullptr;

    cocos2d::DrawNode* _background = nullptr;
    cocos2d::DrawNode* _path = nullptr;

    // -------------------------------------------------------------------------
    // UI
    // -------------------------------------------------------------------------

    cocos2d::Label* _livesLabel = nullptr;
    cocos2d::Label* _moneyLabel = nullptr;
    cocos2d::Label* _scoreLabel = nullptr;

    cocos2d::Label* _buyTowerLabel = nullptr;

    cocos2d::DrawNode* _buyButtonBackground = nullptr;

    cocos2d::Label* _gameOverLabel = nullptr;
    cocos2d::Label* _gameOverScoreLabel = nullptr;
    cocos2d::Label* _restartLabel = nullptr;

    // -------------------------------------------------------------------------
    // Placement Preview
    // -------------------------------------------------------------------------

    cocos2d::DrawNode* _placementPreview = nullptr;

    bool _isPlacementMode = false;
    bool _isPlacementValid = false;

    // -------------------------------------------------------------------------
    // Mouse
    // -------------------------------------------------------------------------

    cocos2d::Vec2 _mousePosition;

    bool _isMouseDown = false;

    // -------------------------------------------------------------------------
    // Game State
    // -------------------------------------------------------------------------

    int _lives = 0;
    int _money = 0;
    int _score = 0;

    bool _isGameOver = false;

    float _enemySpawnTimer = 0.0f;

    // -------------------------------------------------------------------------
    // Gameplay Objects
    // -------------------------------------------------------------------------

    std::vector<Enemy*> _enemies;
    std::vector<Tower*> _towers;
    std::vector<Projectile*> _projectiles;
};

#endif /* GameScene_hpp */
