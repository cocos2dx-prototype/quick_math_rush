//
//  GameScene.hpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 30/6/26.
//
//

#ifndef GameScene_hpp
#define GameScene_hpp

#include "cocos2d.h"

class GameScene : public cocos2d::Scene {
public:
	GameScene();
	~GameScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagLblScore,
        kChildTagLblTimer,
        kChildTagLblEquation,
	};

public:
	static cocos2d::Scene* createGameScene();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
	cocos2d::Rect _safeArea;
	float _scaleRatio;

    int _score = 0;
    cocos2d::Label* _pLblScore = nullptr;
    float _timeRemaining = 0.0f;
    cocos2d::Label* _pLblTimer = nullptr;
    
    int numberA = 0;
    int numberB = 0;
    cocos2d::Label* _pLblEquation = nullptr;
public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();

public:

};

#endif /* GameScene_hpp */
