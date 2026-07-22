//
//  GameScene.cpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#include "GameScene.hpp"

#include "Constants.h"
#include "Enemy.hpp"
#include "Tower.hpp"
#include "Projectile.hpp"

#include <algorithm>
#include <cmath>
#include <string>

USING_NS_CC;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    _lives = Constants::STARTING_LIVES;
    _money = Constants::STARTING_MONEY;
    _score = Constants::STARTING_SCORE;

    _isGameOver = false;

    _enemySpawnTimer = 0.0f;

    _mousePosition = Vec2(
        Constants::DEFAULT_AIM_X,
        Constants::DEFAULT_AIM_Y
    );

    _isPlacementMode = false;
    _isPlacementValid = false;

    _isMouseDown = false;

    // -------------------------------------------------------------------------
    // Layers
    // -------------------------------------------------------------------------

    _gameplayLayer = Node::create();

    addChild(_gameplayLayer);

    _uiLayer = Node::create();

    addChild(_uiLayer);

    // -------------------------------------------------------------------------
    // Setup
    // -------------------------------------------------------------------------

    setupBackground();
    setupPath();
    setupEndpoints();
    setupUI();
    setupInput();

    scheduleUpdate();

    updateHUD();
    updateBuyButton();

    return true;
}

void GameScene::setupBackground()
{
    _background = DrawNode::create();

    const Color4F backgroundColor(
        Constants::BACKGROUND_R,
        Constants::BACKGROUND_G,
        Constants::BACKGROUND_B,
        1.0f
    );

    _background->drawSolidRect(
        Vec2::ZERO,
        Vec2(
            Constants::SCREEN_WIDTH,
            Constants::SCREEN_HEIGHT
        ),
        backgroundColor
    );

    _gameplayLayer->addChild(
        _background,
        -100
    );
}

void GameScene::setupPath()
{
    _path = DrawNode::create();

    const Color4F pathColor(
        Constants::PATH_R,
        Constants::PATH_G,
        Constants::PATH_B,
        1.0f
    );

    const float halfWidth =
        Constants::PATH_WIDTH * 0.5f;

    // -------------------------------------------------------------------------
    // Segment 1
    // (40, 390) -> (280, 390)
    // -------------------------------------------------------------------------

    _path->drawSolidRect(
        Vec2(
            Constants::WAYPOINT_A_X,
            Constants::WAYPOINT_A_Y - halfWidth
        ),

        Vec2(
            Constants::WAYPOINT_1_X,
            Constants::WAYPOINT_1_Y + halfWidth
        ),

        pathColor
    );

    // -------------------------------------------------------------------------
    // Segment 2
    // (280, 390) -> (280, 270)
    // -------------------------------------------------------------------------

    _path->drawSolidRect(
        Vec2(
            Constants::WAYPOINT_1_X - halfWidth,
            Constants::WAYPOINT_2_Y
        ),

        Vec2(
            Constants::WAYPOINT_1_X + halfWidth,
            Constants::WAYPOINT_1_Y
        ),

        pathColor
    );

    // -------------------------------------------------------------------------
    // Segment 3
    // (280, 270) -> (700, 270)
    // -------------------------------------------------------------------------

    _path->drawSolidRect(
        Vec2(
            Constants::WAYPOINT_2_X,
            Constants::WAYPOINT_2_Y - halfWidth
        ),

        Vec2(
            Constants::WAYPOINT_3_X,
            Constants::WAYPOINT_3_Y + halfWidth
        ),

        pathColor
    );

    // -------------------------------------------------------------------------
    // Segment 4
    // (700, 270) -> (700, 445)
    // -------------------------------------------------------------------------

    _path->drawSolidRect(
        Vec2(
            Constants::WAYPOINT_3_X - halfWidth,
            Constants::WAYPOINT_3_Y
        ),

        Vec2(
            Constants::WAYPOINT_3_X + halfWidth,
            Constants::WAYPOINT_4_Y
        ),

        pathColor
    );

    // -------------------------------------------------------------------------
    // Segment 5
    // (700, 445) -> (920, 445)
    // -------------------------------------------------------------------------

    _path->drawSolidRect(
        Vec2(
            Constants::WAYPOINT_4_X,
            Constants::WAYPOINT_4_Y - halfWidth
        ),

        Vec2(
            Constants::WAYPOINT_B_X,
            Constants::WAYPOINT_B_Y + halfWidth
        ),

        pathColor
    );

    _gameplayLayer->addChild(
        _path,
        -10
    );
}

void GameScene::setupEndpoints()
{
    DrawNode* pointA = DrawNode::create();

    pointA->drawSolidCircle(
        Vec2::ZERO,
        Constants::ENDPOINT_RADIUS,
        0.0f,
        32,
        Color4F(
            Constants::POINT_A_R,
            Constants::POINT_A_G,
            Constants::POINT_A_B,
            1.0f
        )
    );

    pointA->setPosition(
        Constants::WAYPOINT_A_X,
        Constants::WAYPOINT_A_Y
    );

    _gameplayLayer->addChild(
        pointA,
        0
    );

    Label* labelA =
        Label::createWithTTF(
            "A",
            "fonts/arial.ttf",
            24.0f
        );

    labelA->setTextColor(
        Color4B::WHITE
    );

    labelA->setPosition(
        Constants::WAYPOINT_A_X,
        Constants::WAYPOINT_A_Y
    );

    _uiLayer->addChild(
        labelA,
        1
    );

    // -------------------------------------------------------------------------
    // Point B
    // -------------------------------------------------------------------------

    DrawNode* pointB = DrawNode::create();

    pointB->drawSolidCircle(
        Vec2::ZERO,
        Constants::ENDPOINT_RADIUS,
        0.0f,
        32,
        Color4F(
            Constants::POINT_B_R,
            Constants::POINT_B_G,
            Constants::POINT_B_B,
            1.0f
        )
    );

    pointB->setPosition(
        Constants::WAYPOINT_B_X,
        Constants::WAYPOINT_B_Y
    );

    _gameplayLayer->addChild(
        pointB,
        0
    );

    Label* labelB =
        Label::createWithTTF(
            "B",
            "fonts/arial.ttf",
            24.0f
        );

    labelB->setTextColor(
        Color4B::WHITE
    );

    labelB->setPosition(
        Constants::WAYPOINT_B_X,
        Constants::WAYPOINT_B_Y
    );

    _uiLayer->addChild(
        labelB,
        1
    );
}

void GameScene::setupUI()
{
    // -------------------------------------------------------------------------
    // Lives
    // -------------------------------------------------------------------------

    _livesLabel =
        Label::createWithTTF(
            "Lives: 20",
            "fonts/arial.ttf",
            Constants::UI_FONT_SIZE
        );

    _livesLabel->setAnchorPoint(
        Vec2(0.0f, 1.0f)
    );

    _livesLabel->setPosition(
        Constants::UI_MARGIN,
        Constants::SCREEN_HEIGHT -
        Constants::UI_MARGIN
    );

    _livesLabel->setTextColor(
        Color4B::WHITE
    );

    _uiLayer->addChild(
        _livesLabel,
        100
    );

    // -------------------------------------------------------------------------
    // Money
    // -------------------------------------------------------------------------

    _moneyLabel =
        Label::createWithTTF(
            "$100",
            "fonts/arial.ttf",
            Constants::UI_FONT_SIZE
        );

    _moneyLabel->setAnchorPoint(
        Vec2(0.0f, 1.0f)
    );

    _moneyLabel->setPosition(
        Constants::UI_MARGIN,
        Constants::SCREEN_HEIGHT -
        Constants::UI_MARGIN -
        42.0f
    );

    _moneyLabel->setTextColor(
        Color4B::WHITE
    );

    _uiLayer->addChild(
        _moneyLabel,
        100
    );

    // -------------------------------------------------------------------------
    // Score
    // -------------------------------------------------------------------------

    _scoreLabel =
        Label::createWithTTF(
            "Score: 0",
            "fonts/arial.ttf",
            Constants::UI_FONT_SIZE
        );

    _scoreLabel->setAnchorPoint(
        Vec2(1.0f, 1.0f)
    );

    _scoreLabel->setPosition(
        Constants::SCREEN_WIDTH -
        Constants::UI_MARGIN,

        Constants::SCREEN_HEIGHT -
        Constants::UI_MARGIN
    );

    _scoreLabel->setTextColor(
        Color4B::WHITE
    );

    _uiLayer->addChild(
        _scoreLabel,
        100
    );

    // -------------------------------------------------------------------------
    // Buy Tower Button
    // -------------------------------------------------------------------------

    _buyButtonBackground =
        DrawNode::create();

    const float halfWidth =
        Constants::BUY_BUTTON_WIDTH * 0.5f;

    const float halfHeight =
        Constants::BUY_BUTTON_HEIGHT * 0.5f;

    _buyButtonBackground->drawSolidRect(
        Vec2(
            -halfWidth,
            -halfHeight
        ),

        Vec2(
            halfWidth,
            halfHeight
        ),

        Color4F(
            0.15f,
            0.35f,
            0.55f,
            1.0f
        )
    );

    _buyButtonBackground->setPosition(
        Constants::BUY_BUTTON_CENTER_X,
        Constants::BUY_BUTTON_CENTER_Y
    );

    _uiLayer->addChild(
        _buyButtonBackground,
        100
    );

    _buyTowerLabel =
        Label::createWithTTF(
            "Buy Tower ($50)",
            "fonts/arial.ttf",
            28.0f
        );

    _buyTowerLabel->setPosition(
        Constants::BUY_BUTTON_CENTER_X,
        Constants::BUY_BUTTON_CENTER_Y
    );

    _buyTowerLabel->setTextColor(
        Color4B::WHITE
    );

    _uiLayer->addChild(
        _buyTowerLabel,
        101
    );

    // -------------------------------------------------------------------------
    // Placement Preview
    // -------------------------------------------------------------------------

    _placementPreview =
        DrawNode::create();

    _placementPreview->setVisible(
        false
    );

    _gameplayLayer->addChild(
        _placementPreview,
        50
    );

    // -------------------------------------------------------------------------
    // Game Over UI
    // -------------------------------------------------------------------------

    _gameOverLabel =
        Label::createWithTTF(
            "GAME OVER",
            "fonts/arial.ttf",
            Constants::GAME_OVER_FONT_SIZE
        );

    _gameOverLabel->setPosition(
        Constants::GAME_OVER_CENTER_X,
        Constants::GAME_OVER_CENTER_Y +
        60.0f
    );

    _gameOverLabel->setTextColor(
        Color4B::WHITE
    );

    _gameOverLabel->setVisible(
        false
    );

    _uiLayer->addChild(
        _gameOverLabel,
        200
    );

    _gameOverScoreLabel =
        Label::createWithTTF(
            "Score: 0",
            "fonts/arial.ttf",
            Constants::GAME_OVER_SCORE_FONT_SIZE
        );

    _gameOverScoreLabel->setPosition(
        Constants::GAME_OVER_CENTER_X,
        Constants::GAME_OVER_CENTER_Y
    );

    _gameOverScoreLabel->setTextColor(
        Color4B::WHITE
    );

    _gameOverScoreLabel->setVisible(
        false
    );

    _uiLayer->addChild(
        _gameOverScoreLabel,
        200
    );

    _restartLabel =
        Label::createWithTTF(
            "Click to Restart",
            "fonts/arial.ttf",
            Constants::RESTART_FONT_SIZE
        );

    _restartLabel->setPosition(
        Constants::GAME_OVER_CENTER_X,
        Constants::GAME_OVER_CENTER_Y -
        55.0f
    );

    _restartLabel->setTextColor(
        Color4B::WHITE
    );

    _restartLabel->setVisible(
        false
    );

    _uiLayer->addChild(
        _restartLabel,
        200
    );
}

void GameScene::setupInput()
{
    auto mouseListener =
        EventListenerMouse::create();

    mouseListener->onMouseMove =
        CC_CALLBACK_1(
            GameScene::onMouseMove,
            this
        );

    mouseListener->onMouseDown =
        CC_CALLBACK_1(
            GameScene::onMouseDown,
            this
        );

//    mouseListener->onMouseUp =
//        CC_CALLBACK_1(
//            GameScene::onMouseUp,
//            this
//        );

    _eventDispatcher->addEventListenerWithSceneGraphPriority(
        mouseListener,
        this
    );

    auto keyboardListener =
        EventListenerKeyboard::create();

    keyboardListener->onKeyPressed =
        CC_CALLBACK_2(
            GameScene::onKeyPressed,
            this
        );

    _eventDispatcher->addEventListenerWithSceneGraphPriority(
        keyboardListener,
        this
    );
}

void GameScene::update(float deltaTime)
{
    if (_isGameOver)
    {
        return;
    }

    // -------------------------------------------------------------------------
    // Spawn Enemies
    // -------------------------------------------------------------------------

    _enemySpawnTimer += deltaTime;

    if (_enemySpawnTimer >=
        Constants::ENEMY_SPAWN_INTERVAL)
    {
        _enemySpawnTimer -=
            Constants::ENEMY_SPAWN_INTERVAL;

        spawnEnemy();
    }

    // -------------------------------------------------------------------------
    // Enemy Movement
    // -------------------------------------------------------------------------

    updateEnemies(deltaTime);

    // -------------------------------------------------------------------------
    // Towers
    // -------------------------------------------------------------------------

    updateTowers(deltaTime);

    // -------------------------------------------------------------------------
    // Projectiles
    // -------------------------------------------------------------------------

    updateProjectiles(deltaTime);

    // -------------------------------------------------------------------------
    // Placement Preview
    // -------------------------------------------------------------------------

    if (_isPlacementMode)
    {
        updatePlacementPreview();
    }

    updateHUD();
}

void GameScene::spawnEnemy()
{
    Enemy* enemy =
        Enemy::create();

    if (!enemy)
    {
        return;
    }

    _enemies.push_back(
        enemy
    );

    _gameplayLayer->addChild(
        enemy,
        20
    );
}

void GameScene::updateEnemies(
    float deltaTime
)
{
    for (Enemy* enemy : _enemies)
    {
        if (!enemy)
        {
            continue;
        }

        enemy->updateEnemy(
            deltaTime
        );

        if (enemy->hasReachedEnd())
        {
            loseLife();
        }
    }

    removeFinishedEnemies();
}

void GameScene::removeFinishedEnemies()
{
    auto iterator =
        _enemies.begin();

    while (iterator !=
           _enemies.end())
    {
        Enemy* enemy =
            *iterator;

        if (enemy->isDead() ||
            enemy->hasReachedEnd())
        {
            enemy->removeFromParent();

            iterator =
                _enemies.erase(
                    iterator
                );
        }
        else
        {
            ++iterator;
        }
    }
}

void GameScene::updateTowers(
    float deltaTime
)
{
    for (Tower* tower : _towers)
    {
        if (!tower)
        {
            continue;
        }

        // Every tower receives the
        // exact same mouse aim point.

        tower->setAimPosition(
            _mousePosition
        );

        tower->updateTower(
            deltaTime
        );

        if (tower->tryFire())
        {
            fireTower(
                tower
            );
        }
    }
}

void GameScene::fireTower(
    Tower* tower
)
{
    if (!tower)
    {
        return;
    }

    const Vec2 spawnPosition =
        tower->getProjectileSpawnPosition();

    const Vec2 direction =
        tower->getFireDirection();

    Projectile* projectile =
        Projectile::create(
            spawnPosition,
            direction
        );

    if (!projectile)
    {
        return;
    }

    _projectiles.push_back(
        projectile
    );

    _gameplayLayer->addChild(
        projectile,
        40
    );
}

void GameScene::updateProjectiles(
    float deltaTime
)
{
    for (Projectile* projectile :
         _projectiles)
    {
        if (!projectile)
        {
            continue;
        }

        projectile->updateProjectile(
            deltaTime
        );

        if (projectile->isOutsideScreen())
        {
            projectile->removeFromParent();

            continue;
        }

        bool projectileHit =
            false;

        for (Enemy* enemy :
             _enemies)
        {
            if (!enemy ||
                enemy->isDead() ||
                enemy->hasReachedEnd())
            {
                continue;
            }

            if (!projectile->checkCollision(
                    enemy))
            {
                continue;
            }

            const bool destroyed =
                enemy->takeDamage(
                    projectile->getDamage()
                );

            if (destroyed)
            {
                ++_score;

                _money +=
                    Constants::ENEMY_MONEY_REWARD;
            }

            projectile->removeFromParent();

            projectileHit =
                true;

            break;
        }

        if (projectileHit)
        {
            continue;
        }
    }

    removeFinishedProjectiles();
}

void GameScene::removeFinishedProjectiles()
{
    auto iterator =
        _projectiles.begin();

    while (iterator !=
           _projectiles.end())
    {
        Projectile* projectile =
            *iterator;

        if (!projectile ||
            projectile->isOutsideScreen())
        {
            if (projectile)
            {
                projectile->removeFromParent();
            }

            iterator =
                _projectiles.erase(
                    iterator
                );
        }
        else
        {
            ++iterator;
        }
    }
}

void GameScene::updatePlacementPreview()
{
    if (!_placementPreview)
    {
        return;
    }

    _placementPreview->clear();

    _placementPreview->setPosition(
        _mousePosition
    );

    Vec2 direction =
        _mousePosition -
        _placementPreview->getPosition();

    // The preview is centered at the mouse,
    // so use the shared mouse aim direction
    // from the last known tower aim direction.

    Vec2 aimDirection =
        _mousePosition -
        Vec2(
            Constants::SCREEN_WIDTH * 0.5f,
            Constants::SCREEN_HEIGHT * 0.5f
        );

    if (aimDirection.lengthSquared() >
        Constants::EPSILON)
    {
        aimDirection.normalize();

        const float angle =
            CC_RADIANS_TO_DEGREES(
                std::atan2(
                    aimDirection.y,
                    aimDirection.x
                )
            );

        _placementPreview->setRotation(
            -angle
        );
    }

    _isPlacementValid =
        isValidTowerPlacement(
            _mousePosition
        );

    const Color4F previewColor =
        _isPlacementValid
        ?
        Color4F(
            Constants::PREVIEW_VALID_R,
            Constants::PREVIEW_VALID_G,
            Constants::PREVIEW_VALID_B,
            Constants::PREVIEW_ALPHA
        )
        :
        Color4F(
            Constants::PREVIEW_INVALID_R,
            Constants::PREVIEW_INVALID_G,
            Constants::PREVIEW_INVALID_B,
            Constants::PREVIEW_ALPHA
        );

    _placementPreview->drawSolidCircle(
        Vec2::ZERO,
        Constants::TOWER_RADIUS,
        0.0f,
        32,
        previewColor
    );

    const float halfWidth =
        Constants::TOWER_BARREL_WIDTH * 0.5f;

    const float barrelStart =
        Constants::TOWER_BARREL_OFFSET;

    const float barrelEnd =
        Constants::TOWER_BARREL_OFFSET +
        Constants::TOWER_BARREL_LENGTH;

    _placementPreview->drawSolidRect(
        Vec2(
            barrelStart,
            -halfWidth
        ),

        Vec2(
            barrelEnd,
            halfWidth
        ),

        previewColor
    );
}

bool GameScene::isValidTowerPlacement(
    const Vec2& position
) const
{
    return
        isInsidePlayableArea(position) &&
        isOutsidePath(position) &&
        isFarEnoughFromTowers(position);
}

bool GameScene::isInsidePlayableArea(
    const Vec2& position
) const
{
    const float radius =
        Constants::TOWER_RADIUS;

    if (position.x - radius < 0.0f)
    {
        return false;
    }

    if (position.x + radius >
        Constants::SCREEN_WIDTH)
    {
        return false;
    }

    if (position.y - radius <
        Constants::UI_EXCLUSION_MIN_Y)
    {
        return false;
    }

    if (position.y + radius >
        Constants::SCREEN_HEIGHT)
    {
        return false;
    }

    return true;
}

bool GameScene::isOutsidePath(
    const Vec2& position
) const
{
    const float halfPathWidth =
        Constants::PATH_WIDTH * 0.5f;

    const float towerRadius =
        Constants::TOWER_RADIUS;

    const float clearance =
        halfPathWidth +
        towerRadius;

    // -------------------------------------------------------------------------
    // Horizontal segment 1
    // -------------------------------------------------------------------------

    if (position.x >=
            Constants::WAYPOINT_A_X -
            clearance &&
        position.x <=
            Constants::WAYPOINT_1_X +
            clearance &&
        std::abs(
            position.y -
            Constants::WAYPOINT_A_Y
        ) <= clearance)
    {
        return false;
    }

    // -------------------------------------------------------------------------
    // Vertical segment 1
    // -------------------------------------------------------------------------

    if (position.y >=
            Constants::WAYPOINT_2_Y -
            clearance &&
        position.y <=
            Constants::WAYPOINT_1_Y +
            clearance &&
        std::abs(
            position.x -
            Constants::WAYPOINT_1_X
        ) <= clearance)
    {
        return false;
    }

    // -------------------------------------------------------------------------
    // Horizontal segment 2
    // -------------------------------------------------------------------------

    if (position.x >=
            Constants::WAYPOINT_2_X -
            clearance &&
        position.x <=
            Constants::WAYPOINT_3_X +
            clearance &&
        std::abs(
            position.y -
            Constants::WAYPOINT_2_Y
        ) <= clearance)
    {
        return false;
    }

    // -------------------------------------------------------------------------
    // Vertical segment 2
    // -------------------------------------------------------------------------

    if (position.y >=
            Constants::WAYPOINT_3_Y -
            clearance &&
        position.y <=
            Constants::WAYPOINT_4_Y +
            clearance &&
        std::abs(
            position.x -
            Constants::WAYPOINT_3_X
        ) <= clearance)
    {
        return false;
    }

    // -------------------------------------------------------------------------
    // Horizontal segment 3
    // -------------------------------------------------------------------------

    if (position.x >=
            Constants::WAYPOINT_4_X -
            clearance &&
        position.x <=
            Constants::WAYPOINT_B_X +
            clearance &&
        std::abs(
            position.y -
            Constants::WAYPOINT_4_Y
        ) <= clearance)
    {
        return false;
    }

    return true;
}

bool GameScene::isFarEnoughFromTowers(
    const Vec2& position
) const
{
    for (Tower* tower :
         _towers)
    {
        if (!tower)
        {
            continue;
        }

        const float distance =
            position.distance(
                tower->getPosition()
            );

        if (distance <
            Constants::TOWER_MIN_DISTANCE)
        {
            return false;
        }
    }

    return true;
}

void GameScene::onMouseMove(
    Event* event
)
{
    EventMouse* mouseEvent =
        dynamic_cast<EventMouse*>(
            event
        );

    if (!mouseEvent)
    {
        return;
    }

    _mousePosition =
        Vec2(
            mouseEvent->getCursorX(),
            mouseEvent->getCursorY()
        );

    if (_isPlacementMode)
    {
        updatePlacementPreview();
    }
}

void GameScene::onMouseDown(
    EventMouse* mouseEvent
)
{
    if (!mouseEvent)
    {
        return;
    }

    _mousePosition =
        Vec2(
            mouseEvent->getCursorX(),
            mouseEvent->getCursorY()
        );

    auto mouseButton = mouseEvent->getMouseButton();

    // -------------------------------------------------------------------------
    // Game Over Restart
    // -------------------------------------------------------------------------

    if (_isGameOver)
    {
        if (mouseButton ==
            EventMouse::MouseButton::BUTTON_LEFT)
        {
            restartGame();
        }

        return;
    }

    // -------------------------------------------------------------------------
    // Right Click Cancels Placement
    // -------------------------------------------------------------------------

    if (mouseButton ==
        EventMouse::MouseButton::BUTTON_RIGHT)
    {
        if (_isPlacementMode)
        {
            cancelPlacementMode();
        }

        return;
    }

    // -------------------------------------------------------------------------
    // Left Click
    // -------------------------------------------------------------------------

    if (mouseButton !=
        EventMouse::MouseButton::BUTTON_LEFT)
    {
        return;
    }

    if (_isPlacementMode)
    {
        updatePlacementPreview();

        if (_isPlacementValid)
        {
            placeTower();
        }

        return;
    }

    // -------------------------------------------------------------------------
    // Buy Button
    // -------------------------------------------------------------------------

    const Rect buttonRect(
        Constants::BUY_BUTTON_CENTER_X -
        Constants::BUY_BUTTON_WIDTH * 0.5f,

        Constants::BUY_BUTTON_CENTER_Y -
        Constants::BUY_BUTTON_HEIGHT * 0.5f,

        Constants::BUY_BUTTON_WIDTH,

        Constants::BUY_BUTTON_HEIGHT
    );

    if (buttonRect.containsPoint(
            _mousePosition))
    {
        enterPlacementMode();
    }
}

void GameScene::onKeyPressed(
    EventKeyboard::KeyCode keyCode,
    Event* event
)
{
    if (_isGameOver)
    {
        return;
    }

    if (keyCode ==
        EventKeyboard::KeyCode::KEY_ESCAPE)
    {
        if (_isPlacementMode)
        {
            cancelPlacementMode();
        }
    }
}

void GameScene::enterPlacementMode()
{
    if (_money <
        Constants::TOWER_COST)
    {
        return;
    }

    _isPlacementMode =
        true;

    _isPlacementValid =
        false;

    _placementPreview->setVisible(
        true
    );

    updatePlacementPreview();
}

void GameScene::cancelPlacementMode()
{
    _isPlacementMode =
        false;

    _isPlacementValid =
        false;

    if (_placementPreview)
    {
        _placementPreview->setVisible(
            false
        );
    }
}

void GameScene::placeTower()
{
    if (!_isPlacementMode)
    {
        return;
    }

    if (!_isPlacementValid)
    {
        return;
    }

    if (_money <
        Constants::TOWER_COST)
    {
        cancelPlacementMode();

        return;
    }

    Tower* tower =
        Tower::create();

    if (!tower)
    {
        return;
    }

    tower->setPosition(
        _mousePosition
    );

    tower->setAimPosition(
        _mousePosition
    );

    _towers.push_back(
        tower
    );

    _gameplayLayer->addChild(
        tower,
        30
    );

    _money -=
        Constants::TOWER_COST;

    cancelPlacementMode();

    updateHUD();
}

void GameScene::loseLife()
{
    if (_isGameOver)
    {
        return;
    }

    --_lives;

    if (_lives <= 0)
    {
        _lives = 0;

        enterGameOver();
    }
}

void GameScene::enterGameOver()
{
    _isGameOver =
        true;

    // Stop placement.
    cancelPlacementMode();

    // Stop future enemy spawning.
    _enemySpawnTimer =
        0.0f;

    _gameOverLabel->setVisible(
        true
    );

    _gameOverScoreLabel->setString(
        "Score: " +
        std::to_string(
            _score
        )
    );

    _gameOverScoreLabel->setVisible(
        true
    );

    _restartLabel->setVisible(
        true
    );

    updateHUD();
}

void GameScene::restartGame()
{
    _isGameOver =
        false;

    _lives =
        Constants::STARTING_LIVES;

    _money =
        Constants::STARTING_MONEY;

    _score =
        Constants::STARTING_SCORE;

    _enemySpawnTimer =
        0.0f;

    cancelPlacementMode();

    // -------------------------------------------------------------------------
    // Remove Enemies
    // -------------------------------------------------------------------------

    for (Enemy* enemy :
         _enemies)
    {
        if (enemy)
        {
            enemy->removeFromParent();
        }
    }

    _enemies.clear();

    // -------------------------------------------------------------------------
    // Remove Towers
    // -------------------------------------------------------------------------

    for (Tower* tower :
         _towers)
    {
        if (tower)
        {
            tower->removeFromParent();
        }
    }

    _towers.clear();

    // -------------------------------------------------------------------------
    // Remove Projectiles
    // -------------------------------------------------------------------------

    for (Projectile* projectile :
         _projectiles)
    {
        if (projectile)
        {
            projectile->removeFromParent();
        }
    }

    _projectiles.clear();

    // -------------------------------------------------------------------------
    // Hide Game Over
    // -------------------------------------------------------------------------

    _gameOverLabel->setVisible(
        false
    );

    _gameOverScoreLabel->setVisible(
        false
    );

    _restartLabel->setVisible(
        false
    );

    updateHUD();
    updateBuyButton();
}

void GameScene::updateHUD()
{
    if (_livesLabel)
    {
        _livesLabel->setString(
            "Lives: " +
            std::to_string(
                _lives
            )
        );
    }

    if (_moneyLabel)
    {
        _moneyLabel->setString(
            "$" +
            std::to_string(
                _money
            )
        );
    }

    if (_scoreLabel)
    {
        _scoreLabel->setString(
            "Score: " +
            std::to_string(
                _score
            )
        );
    }

    updateBuyButton();
}

void GameScene::updateBuyButton()
{
    if (!_buyTowerLabel)
    {
        return;
    }

    if (_money >=
        Constants::TOWER_COST)
    {
        _buyTowerLabel->setOpacity(
            255
        );

        _buyButtonBackground->setOpacity(
            255
        );
    }
    else
    {
        _buyTowerLabel->setOpacity(
            100
        );

        _buyButtonBackground->setOpacity(
            100
        );
    }
}

Vec2 GameScene::getMousePosition(
    EventMouse* eventMouse
) const
{
    if (!eventMouse) {
        return Vec2::ZERO;
    }

    return Vec2(
                eventMouse->getCursorX(),
                eventMouse->getCursorY()
    );
}
