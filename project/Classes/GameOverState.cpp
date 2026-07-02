//
//  GameOverState.cpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 2/7/26.
//
//

#include "GameOverState.hpp"
#include "GameConfig.h"
#include "ui/CocosGUI.h"

USING_NS_CC;

GameOverState::GameOverState() {

}

GameOverState::~GameOverState() {

}

GameOverState* GameOverState::createGameOverState() {
	auto pRet = new GameOverState();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool GameOverState::init() {
	if (!Node::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}
    
	return true;
}

void GameOverState::update(float delta) {
	Node::update(delta);
}

void GameOverState::onEnter() {
	Node::onEnter();

}

void GameOverState::onExit() {
	Node::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameOverState::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;

}

void GameOverState::initObjects() {
    
    // Background
    {
        auto pPanel = LayerColor::create(Color4B(0, 0, 0, 255), 500, 300);
        this->addChild(pPanel, kChildTagPanel);
        pPanel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pPanel->setPosition(Vec2(640.0f - pPanel->getBoundingBox().size.width * 0.5f, 560.0f - pPanel->getBoundingBox().size.height * 0.5f));
        
        // Label GAME OVER
        {
            auto pLabel = Label::createWithTTF("Game Over", "fonts/arial.ttf", 80.0f);
            pPanel->addChild(pLabel, kChildTagGameOver);
            pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
            pLabel->setPosition(Vec2(300.0f, 400 - 100.0f));
            pLabel->enableBold();
        }
        
        // Label Score
        {
            auto pLabel = Label::createWithTTF("Score: 0", "fonts/arial.ttf", 50.0f);
            pPanel->addChild(pLabel, kChildTagEndScore);
            pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
            pLabel->enableBold();
            pLabel->setPosition(Vec2(300.0f, 400 - 200.0f));
            _pLblEndScore = pLabel;
        }
        
        // Button Restart
        {
            auto button = ui::Layout::create();
            button->setContentSize(Size(200, 60));

            button->setBackGroundColorType(
                ui::Layout::BackGroundColorType::SOLID);

            button->setBackGroundColor(Color3B(52, 152, 219));

            button->setTouchEnabled(true);

            button->addClickEventListener([this](Ref*) {
                CCLOG("Clicked!");
                _callback();
                auto pAction = RemoveSelf::create();
                this->runAction(pAction);
            });

            pPanel->addChild(button, kChildTagBtnRestart);

            auto label = Label::createWithTTF("ReStart", "fonts/arial.ttf", 28.0f);

            label->setPosition(button->getContentSize() / 2);
            label->enableBold();

            button->addChild(label);
            button->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            button->setPosition(Vec2(300.0f, 100.0f));
        }
    }
}

#pragma mark - ### Public Methods ###
void GameOverState::setEndScore(int score) {
    
}

void GameOverState::registerCB(std::function<void ()> callback) {
    _callback = callback;
}
