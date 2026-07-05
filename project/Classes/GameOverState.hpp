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

#pragma mark - ### Class Attributes ###
private:
    cocos2d::Label* _pLblEndScore = nullptr;
    std::function<void()> _callback;
public:

#pragma mark - ### Class Methods ###
private:
	void initObjects();

public:
    void setEndScore(int score);
    void registerCB(std::function<void ()> callback);
};

#endif /* GameOverState_hpp */
