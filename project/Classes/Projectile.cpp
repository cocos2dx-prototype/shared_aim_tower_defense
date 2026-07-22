//
//  Projectile.cpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#include "Projectile.hpp"
#include "Constants.h"
#include "Enemy.hpp"

USING_NS_CC;

Projectile* Projectile::create(
    const Vec2& position,
    const Vec2& direction
)
{
    Projectile* projectile = new Projectile();

    if (projectile &&
        projectile->init(position, direction))
    {
        projectile->autorelease();

        return projectile;
    }

    delete projectile;

    return nullptr;
}

bool Projectile::init(
    const Vec2& position,
    const Vec2& direction
)
{
    if (!Node::init())
    {
        return false;
    }

    _damage =
        Constants::PROJECTILE_DAMAGE;

    _direction = direction;

    if (_direction.lengthSquared() <=
        Constants::EPSILON)
    {
        _direction = Vec2::UNIT_X;
    }
    else
    {
        _direction.normalize();
    }

    setPosition(position);

    // -------------------------------------------------------------------------
    // Visual
    // -------------------------------------------------------------------------

    _visual = DrawNode::create();

    if (!_visual)
    {
        return false;
    }

    _visual->drawSolidCircle(
        Vec2::ZERO,
        Constants::PROJECTILE_RADIUS,
        0.0f,
        16,
        Color4F(
            Constants::PROJECTILE_R,
            Constants::PROJECTILE_G,
            Constants::PROJECTILE_B,
            1.0f
        )
    );

    addChild(_visual);

    return true;
}

void Projectile::updateProjectile(float deltaTime)
{
    const float movementDistance =
        Constants::PROJECTILE_SPEED *
        deltaTime;

    setPosition(
        getPosition() +
        _direction * movementDistance
    );
}

bool Projectile::isOutsideScreen() const
{
    const Vec2 position =
        getPosition();

    const float radius =
        Constants::PROJECTILE_RADIUS;

    return
        position.x + radius < 0.0f ||
        position.x - radius > Constants::SCREEN_WIDTH ||
        position.y + radius < 0.0f ||
        position.y - radius > Constants::SCREEN_HEIGHT;
}

bool Projectile::checkCollision(
    const Enemy* enemy
) const
{
    if (!enemy)
    {
        return false;
    }

    if (enemy->isDead() ||
        enemy->hasReachedEnd())
    {
        return false;
    }

    const Rect enemyBounds =
        enemy->getBounds();

    const Vec2 projectilePosition =
        getPosition();

    // Clamp the projectile center to the
    // closest point inside the enemy rectangle.
    const float closestX =
        std::max(
            enemyBounds.getMinX(),
            std::min(
                projectilePosition.x,
                enemyBounds.getMaxX()
            )
        );

    const float closestY =
        std::max(
            enemyBounds.getMinY(),
            std::min(
                projectilePosition.y,
                enemyBounds.getMaxY()
            )
        );

    const float dx =
        projectilePosition.x -
        closestX;

    const float dy =
        projectilePosition.y -
        closestY;

    const float distanceSquared =
        dx * dx +
        dy * dy;

    const float radius =
        Constants::PROJECTILE_RADIUS;

    return distanceSquared <=
           radius * radius;
}

int Projectile::getDamage() const
{
    return _damage;
}
