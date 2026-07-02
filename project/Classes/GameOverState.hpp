//
//  GameOverState.hpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 2/7/26.
//
//

#ifndef GameOverState_hpp
#define GameOverState_hpp

#include "cocos2d.h"

class GameOverState : public cocos2d::Node {
public:
	GameOverState();
	~GameOverState();

public:
	enum ChildTag {
        None = 0,
        kChildTagPanel,
        kChildTagGameOver,
        kChildTagEndScore,
        kChildTagBtnRestart
	};

public:
	static GameOverState* createGameOverState();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;

    cocos2d::Label* _pLblEndScore = nullptr;
    std::function<void()> _callback;
public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();

public:
    void setEndScore(int score);
    void registerCB(std::function<void ()> callback);
};

#endif /* GameOverState_hpp */
