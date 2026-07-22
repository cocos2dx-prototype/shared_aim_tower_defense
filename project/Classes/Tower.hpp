//
//  Tower.hpp
//  SharedAimTowerDefense-desktop
//
//  Created by hoangbui-fe on 22/7/26.
//

#ifndef Tower_hpp
#define Tower_hpp

#include "cocos2d.h"

class Tower : public cocos2d::Node
{
public:
    static Tower* create();

    bool init() override;

    void updateTower(float deltaTime);

    void setAimPosition(const cocos2d::Vec2& aimPosition);

    bool tryFire();

    cocos2d::Vec2 getProjectileSpawnPosition() const;

    cocos2d::Vec2 getFireDirection() const;

    cocos2d::Vec2 getAimPosition() const;

private:
    void updateAim();

private:
    cocos2d::DrawNode* _body = nullptr;
    cocos2d::DrawNode* _barrel = nullptr;

    cocos2d::Vec2 _aimPosition;

    cocos2d::Vec2 _fireDirection;

    float _fireTimer = 0.0f;
};

#endif /* Tower_hpp */
