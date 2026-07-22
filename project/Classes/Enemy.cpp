//
//  Enemy.cpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#include "Enemy.hpp"
#include "Constants.h"

USING_NS_CC;

Enemy* Enemy::create()
{
    Enemy* enemy = new Enemy();

    if (enemy && enemy->init())
    {
        enemy->autorelease();
        return enemy;
    }

    delete enemy;
    return nullptr;
}

bool Enemy::init()
{
    if (!Node::init())
    {
        return false;
    }

    _health = Constants::ENEMY_STARTING_HEALTH;
    _currentWaypointIndex = 0;
    _dead = false;
    _reachedEnd = false;

    _visual = DrawNode::create();

    if (!_visual)
    {
        return false;
    }

    const float halfSize = Constants::ENEMY_SIZE * 0.5f;

    _visual->drawSolidRect(
        Vec2(-halfSize, -halfSize),
        Vec2(halfSize, halfSize),
        Color4F(
            Constants::ENEMY_R,
            Constants::ENEMY_G,
            Constants::ENEMY_B,
            1.0f
        )
    );

    addChild(_visual);

    setPosition(
        Constants::WAYPOINT_A_X,
        Constants::WAYPOINT_A_Y
    );

    return true;
}

void Enemy::updateEnemy(float deltaTime)
{
    if (_dead || _reachedEnd)
    {
        return;
    }

    moveTowardsNextWaypoint(deltaTime);
}

void Enemy::moveTowardsNextWaypoint(float deltaTime)
{
    const Vec2 waypoints[] =
    {
        Vec2(
            Constants::WAYPOINT_A_X,
            Constants::WAYPOINT_A_Y
        ),

        Vec2(
            Constants::WAYPOINT_1_X,
            Constants::WAYPOINT_1_Y
        ),

        Vec2(
            Constants::WAYPOINT_2_X,
            Constants::WAYPOINT_2_Y
        ),

        Vec2(
            Constants::WAYPOINT_3_X,
            Constants::WAYPOINT_3_Y
        ),

        Vec2(
            Constants::WAYPOINT_4_X,
            Constants::WAYPOINT_4_Y
        ),

        Vec2(
            Constants::WAYPOINT_B_X,
            Constants::WAYPOINT_B_Y
        )
    };

    constexpr int waypointCount = 6;

    if (_currentWaypointIndex >= waypointCount - 1)
    {
        _reachedEnd = true;
        return;
    }

    const Vec2 currentPosition = getPosition();

    const Vec2 targetPosition =
        waypoints[_currentWaypointIndex + 1];

    Vec2 direction =
        targetPosition - currentPosition;

    const float distance =
        direction.length();

    if (distance <= Constants::EPSILON)
    {
        setPosition(targetPosition);

        ++_currentWaypointIndex;

        if (_currentWaypointIndex >= waypointCount - 1)
        {
            _reachedEnd = true;
        }

        return;
    }

    direction.normalize();

    const float movementDistance =
        Constants::ENEMY_SPEED * deltaTime;

    if (movementDistance >= distance)
    {
        setPosition(targetPosition);

        ++_currentWaypointIndex;

        if (_currentWaypointIndex >= waypointCount - 1)
        {
            _reachedEnd = true;
        }
    }
    else
    {
        setPosition(
            currentPosition +
            direction * movementDistance
        );
    }
}

bool Enemy::takeDamage(int damage)
{
    if (_dead || damage <= 0)
    {
        return false;
    }

    _health -= damage;

    if (_health <= 0)
    {
        _health = 0;
        _dead = true;

        return true;
    }

    return false;
}

bool Enemy::isDead() const
{
    return _dead;
}

bool Enemy::hasReachedEnd() const
{
    return _reachedEnd;
}

Rect Enemy::getBounds() const
{
    const float halfSize =
        Constants::ENEMY_SIZE * 0.5f;

    const Vec2 position = getPosition();

    return Rect(
        position.x - halfSize,
        position.y - halfSize,
        Constants::ENEMY_SIZE,
        Constants::ENEMY_SIZE
    );
}
