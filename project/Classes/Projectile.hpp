//
//  Projectile.hpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#ifndef Projectile_hpp
#define Projectile_hpp

#include "cocos2d.h"

class Enemy;

class Projectile : public cocos2d::Node
{
public:
    enum ChildTag {
        None = 0,
        kChildTagVisual
    };
    
public:
    static Projectile* create(
        const cocos2d::Vec2& position,
        const cocos2d::Vec2& direction
    );

private:
    bool init(
        const cocos2d::Vec2& position,
        const cocos2d::Vec2& direction
    );

private:
    cocos2d::DrawNode* _visual = nullptr;
    cocos2d::Vec2 _direction;
    int _damage = 0;
    
private:
    void _render(const cocos2d::Vec2& position,
                 const cocos2d::Vec2& direction);
    
public:
    void updateProjectile(float deltaTime);
    bool isOutsideScreen() const;
    bool checkCollision(const Enemy* enemy) const;
    int getDamage() const;
};

#endif /* Projectile_hpp */
