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
#include "CellAnswer.hpp"
#include "MathGameManager.hpp"

class GameScene : public cocos2d::Scene {
public:
	GameScene();
	~GameScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagSelectionMode,
        kChildTagLblScore,
        kChildTagLblTimer,
        kChildTagLblEquation,
        kChildTagCellAnswer,
        kChildTagGameOverState,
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
    float _maxTimeCountDown = 0.0f;
    cocos2d::Label* _pLblTimer = nullptr;
    
    int numberA = 0;
    int numberB = 0;
    cocos2d::Label* _pLblEquation = nullptr;
    
    std::map<int, CellAnswer*> _mapCellAnswerByIndex;
    
    std::unique_ptr<MathGameManager> _manager;
    
    GameState _gameState = GameState::NONE;
public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
    void _renderGameMode(MathModeType mode);
    
    void _startRound();
    void _newQuestion();
    void _startCountdown();
    void _blockAllAnswers();
    void _handleAnswer(int answerIdx, int answerNumber);
    void _addScore();
    void _reduceCountdown();
    void _endGame();
    void _resetGame();
};

#endif /* GameScene_hpp */
