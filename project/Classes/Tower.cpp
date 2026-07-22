//
//  Tower.cpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#include "Tower.hpp"
#include "Constants.h"

USING_NS_CC;

Tower* Tower::create()
{
    Tower* tower = new Tower();

    if (tower && tower->init())
    {
        tower->autorelease();
        return tower;
    }

    delete tower;
    return nullptr;
}

bool Tower::init()
{
    if (!Node::init())
    {
        return false;
    }

    _aimPosition = Vec2(
        Constants::DEFAULT_AIM_X,
        Constants::DEFAULT_AIM_Y
    );

    _fireDirection = Vec2::UNIT_X;

    _fireTimer = 0.0f;

    // -------------------------------------------------------------------------
    // Tower Body
    // -------------------------------------------------------------------------

    _body = DrawNode::create();

    if (!_body)
    {
        return false;
    }

    _body->drawSolidCircle(
        Vec2::ZERO,
        Constants::TOWER_RADIUS,
        0.0f,
        32,
        Color4F(
            Constants::TOWER_R,
            Constants::TOWER_G,
            Constants::TOWER_B,
            1.0f
        )
    );

    addChild(_body);

    // -------------------------------------------------------------------------
    // Tower Barrel
    // -------------------------------------------------------------------------

    _barrel = DrawNode::create();

    if (!_barrel)
    {
        return false;
    }

    const float barrelStart =
        Constants::TOWER_BARREL_OFFSET;

    const float barrelEnd =
        Constants::TOWER_BARREL_OFFSET +
        Constants::TOWER_BARREL_LENGTH;

    const float halfWidth =
        Constants::TOWER_BARREL_WIDTH * 0.5f;

    _barrel->drawSolidRect(
        Vec2(
            barrelStart,
            -halfWidth
        ),

        Vec2(
            barrelEnd,
            halfWidth
        ),

        Color4F::WHITE
    );

    addChild(_barrel);

    return true;
}

void Tower::updateTower(float deltaTime)
{
    _fireTimer += deltaTime;

    updateAim();
}

void Tower::setAimPosition(const Vec2& aimPosition)
{
    _aimPosition = aimPosition;

    updateAim();
}

void Tower::updateAim()
{
    Vec2 direction =
        _aimPosition - getPosition();

    if (direction.lengthSquared() <=
        Constants::EPSILON)
    {
        return;
    }

    direction.normalize();

    _fireDirection = direction;

    const float angle =
        CC_RADIANS_TO_DEGREES(
            std::atan2(
                direction.y,
                direction.x
            )
        );

    _barrel->setRotation(-angle);
}

bool Tower::tryFire()
{
    if (_fireTimer <
        Constants::TOWER_FIRE_INTERVAL)
    {
        return false;
    }

    _fireTimer -=
        Constants::TOWER_FIRE_INTERVAL;

    updateAim();

    return true;
}

Vec2 Tower::getProjectileSpawnPosition() const
{
    const Vec2 localSpawnPosition =
        _fireDirection *
        (
            Constants::TOWER_BARREL_OFFSET +
            Constants::TOWER_BARREL_LENGTH
        );

    return getPosition() + localSpawnPosition;
}

Vec2 Tower::getFireDirection() const
{
    return _fireDirection;
}

Vec2 Tower::getAimPosition() const
{
    return _aimPosition;
}
