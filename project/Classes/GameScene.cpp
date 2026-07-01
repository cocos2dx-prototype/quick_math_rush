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
    _startGame();
}

void GameScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
    
    _manager = std::make_unique<MathGameManager>();
    _manager->setMode(MathModeType::Addition);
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
            
            std::pair<int, CellAnswer*> pair = { i, cellAnswer };
            _mapCellAnswerByIndex.insert(pair);
        }
    }
}

void GameScene::_startGame() {
    Question q = _manager->getQuestion();
    for (int i = 0; i < q.answers.size(); i++) {
        int answer = q.answers[i];
        auto cellAnswer = _mapCellAnswerByIndex.at(i);
        cellAnswer->setNumber(answer);
    }
    
    std::string strEquation = StringUtils::format(ADDITION_EQUATION.c_str(), q.A, q.op, q.B);
    _pLblEquation->setString(strEquation);
}

#pragma mark - ### Public Methods ###

