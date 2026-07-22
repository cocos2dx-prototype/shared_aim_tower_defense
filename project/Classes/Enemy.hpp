//
//  Enemy.hpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#ifndef Enemy_hpp
#define Enemy_hpp

#include "cocos2d.h"

class Enemy : public cocos2d::Node
{
public:
    static Enemy* create();

    bool init() override;

    void updateEnemy(float deltaTime);

    bool takeDamage(int damage);

    bool isDead() const;

    bool hasReachedEnd() const;


    cocos2d::Rect getBounds() const;

private:
    void moveTowardsNextWaypoint(float deltaTime);

private:
    cocos2d::DrawNode* _visual = nullptr;

    int _health = 0;

    int _currentWaypointIndex = 0;

    bool _dead = false;
    bool _reachedEnd = false;
};

#endif /* Enemy_hpp */
