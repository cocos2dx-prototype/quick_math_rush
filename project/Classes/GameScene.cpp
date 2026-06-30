//
//  GameScene.cpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 30/6/26.
//
//

#include "GameScene.hpp"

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

}

void GameScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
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
}

#pragma mark - ### Public Methods ###

