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
    enum ChildTag {
        None = 0,
        kChildTagDrawNode
    };
    
public:
    CREATE_FUNC(Enemy);
    
private:
    bool init() override;
    
private:
    cocos2d::DrawNode* _visual = nullptr;
    int _health = 0;
    int _currentWaypointIndex = 0;
    bool _dead = false;
    bool _reachedEnd = false;
    
private:
    void _initValues();
    void _initObjects();
    void moveTowardsNextWaypoint(float deltaTime);
    
public:
    void updateEnemy(float deltaTime);
    bool takeDamage(int damage);
    bool isDead() const;
    bool hasReachedEnd() const;
    cocos2d::Rect getBounds() const;
};

#endif /* Enemy_hpp */
