//
//  GameScene.cpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 30/6/26.
//
//

#include "GameScene.hpp"
#include "StyleGuide.h"
#include "GameConfig.h"
#include "GameOverState.hpp"

USING_NS_CC;

GameScene::GameScene() {

}

GameScene::~GameScene() {

}

Scene* GameScene::createGameScene() {
	auto pRet = new GameScene();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool GameScene::init() {
	if (!Scene::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}

	return true;
}

void GameScene::update(float delta) {
	Scene::update(delta);
}

void GameScene::onEnter() {
	Scene::onEnter();
    _startRound();
}

void GameScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
    
    _maxTimeCountDown = MATCH_MAX_TIME;
}

void GameScene::initObjects() {
    // Score
    {
        auto pLabel = Label::createWithTTF("Score: 0", "fonts/arial.ttf", 25.0f);
        this->addChild(pLabel, kChildTagLblScore);
        pLabel->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
        pLabel->setHorizontalAlignment(TextHAlignment::LEFT);
        pLabel->setPosition(Vec2(140.0f, 670.0f));
        pLabel->enableBold();
        _pLblScore = pLabel;
    }
    
    // Timer
    {
        auto pLabel = Label::createWithTTF("Timer: 10.0", "fonts/arial.ttf", 25.0f);
        this->addChild(pLabel, kChildTagLblTimer);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE_TOP);
        pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
        pLabel->setPosition(Vec2(640.0f, 670.0f));
        pLabel->enableBold();
        _pLblTimer = pLabel;
    }
    
    // Label Equation
    {
        auto pLabel = Label::createWithTTF("A + B", "fonts/arial.ttf", 100.0f);
        this->addChild(pLabel, kChildTagLblEquation);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
        pLabel->setPosition(Vec2(640.0f, 480.0f));
        pLabel->enableBold();
        _pLblEquation = pLabel;
    }
    
    // 4 Cell Answers
    {
        for (size_t i = 0; i < CELL_POSITIONS.size(); i++) {
            Vec2 position = CELL_POSITIONS[i];
            auto cellAnswer = CellAnswer::createCellAnswer();
            this->addChild(cellAnswer, kChildTagCellAnswer);
            cellAnswer->showDefaultAnswer();
            cellAnswer->setNumber(static_cast<int>(i));
            cellAnswer->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            cellAnswer->setPosition(position);
            cellAnswer->registerCB([this, i](int number){
                _handleAnswer(static_cast<int>(i), number);
            });
            
            std::pair<int, CellAnswer*> pair = { i, cellAnswer };
            _mapCellAnswerByIndex.insert(pair);
        }
    }
    
    {
        _manager = std::make_unique<MathGameManager>();
        _manager->setMode(MathModeType::Multiplication);
        _manager->setResultCallback([](bool correct, int streak) {
            if (correct) {
                CCLOG("Correct! streak = %d", streak);
            } else {
                CCLOG("Wrong!");
            }
        });
    }
}

void GameScene::_startRound() {
    _gameState = GameState::START_ROUND;
    _newQuestion();
    _startCountdown();
}

void GameScene::_newQuestion() {
    Question q = _manager->getNewQuestion();
    for (int i = 0; i < q.answers.size(); i++) {
        int answer = q.answers[i];
        auto cellAnswer = _mapCellAnswerByIndex.at(i);
        cellAnswer->showDefaultAnswer();
        cellAnswer->setNumber(answer);
    }
    
    std::string strEquation = StringUtils::format(ADDITION_EQUATION.c_str(), q.A, q.op, q.B);
    _pLblEquation->setString(strEquation);
}

void GameScene::_startCountdown() {
    auto countdown = ActionFloat::create(
        _maxTimeCountDown,          // Duration
        _maxTimeCountDown,          // From
        0.0f,           // To
        [this](float value)
        {
            _timeRemaining = value;

            _pLblTimer->setString(StringUtils::format("Time: %.1f", value));
        });

    auto finish = CallFunc::create([this](){
        _endGame();
    });

    _pLblTimer->stopAllActions();
    _pLblTimer->runAction(Sequence::create(countdown, finish, nullptr));
}

void GameScene::_blockAllAnswers() {
    for (const auto& pair : _mapCellAnswerByIndex) {
        auto cellAnswer = pair.second;
        if (cellAnswer) {
            cellAnswer->setTouchEnable(false);
        }
    }
}

void GameScene::_handleAnswer(int answerIdx, int answerNumber) {
    _blockAllAnswers();
    _gameState = GameState::CHECKING_RESULT;
    _pLblTimer->stopAllActions();
    _addScore();
    auto cellAnswer = _mapCellAnswerByIndex.at(answerIdx);
    if (_manager->submitAnswer(answerNumber)) {
        cellAnswer->showCorrectAnswer(false);
        Vector<FiniteTimeAction*> listActions;
        listActions.pushBack(DelayTime::create(TIME_WAITING_NEW_ROUND));
        listActions.pushBack(CallFunc::create([this](){
            _reduceCountdown();
            _startRound();
        }));
        this->stopAllActions();
        this->runAction(Sequence::create(listActions));
    } else {
        cellAnswer->showWrongAnswer();
        _endGame();
    }
}

void GameScene::_addScore() {
    _score++;
    _pLblScore->setString(StringUtils::format("Score: %d", _score));
}

void GameScene::_reduceCountdown() {
    _maxTimeCountDown -= TIME_REDUCE_STEP;
    _maxTimeCountDown = std::max(MATCH_MIN_TIME, _maxTimeCountDown);
}

void GameScene::_endGame() {
    Question currentQuestion = _manager->getCurrentQuestion();
    int correctIdx = currentQuestion.correctIndex;
    auto cellAnswer = _mapCellAnswerByIndex.at(correctIdx);
    cellAnswer->showCorrectAnswer(true);
    
    auto pGameOverState = GameOverState::createGameOverState();
    this->addChild(pGameOverState, kChildTagGameOverState);
    pGameOverState->setEndScore(_score);
    pGameOverState->registerCB([this](){
        _resetGame();
        _startRound();
    });
}

void GameScene::_resetGame() {
    _score = 0;
    _pLblScore->setString(StringUtils::format("Score: %d", _score));
    _manager->mathReset();
    _maxTimeCountDown = MATCH_MAX_TIME;
}

#pragma mark - ### Public Methods ###

