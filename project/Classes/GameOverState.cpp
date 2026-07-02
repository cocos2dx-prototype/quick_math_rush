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
#include "StyleGuide.h"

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
        auto pPanel = LayerColor::create(Color4B::GRAY, PANEL_SIZE.width, PANEL_SIZE.height);
        this->addChild(pPanel, kChildTagPanel);
        pPanel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pPanel->setPosition(PANEL_POS);
        
        // Label GAME OVER
        {
            auto pLabel = Label::createWithTTF(PANEL_GAMEOVER_LABEL_GAMEOVER_TEXT, "fonts/arial.ttf", PANEL_GAMEOVER_LABEL_GAMEOVER_FONT_SIZE);
            pPanel->addChild(pLabel, kChildTagGameOver);
            pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
            pLabel->setPosition(PANEL_GAMEOVER_LABEL_GAMEOVER_POS);
            pLabel->enableBold();
        }
        
        // Label Score
        {
            auto str = StringUtils::format(PANEL_GAMEOVER_LABEL_SCORE_TEXT.c_str(), 0);
            auto pLabel = Label::createWithTTF(str, "fonts/arial.ttf", PANEL_GAMEOVER_LABEL_SCORE_FONT_SIZE);
            pPanel->addChild(pLabel, kChildTagEndScore);
            pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
            pLabel->enableBold();
            pLabel->setPosition(PANEL_GAMEOVER_LABEL_SCORE_POS);
            _pLblEndScore = pLabel;
        }
        
        // Button Restart
        {
            auto button = ui::Layout::create();
            button->setContentSize(BUTTON_RESTART_SIZE);

            button->setBackGroundColorType(
                ui::Layout::BackGroundColorType::SOLID);

            button->setBackGroundColor(BUTTON_RESTART_COLOR);
            button->setTouchEnabled(true);
            button->addClickEventListener([this](Ref*) {
                CCLOG("Clicked!");
                _callback();
                auto pAction = RemoveSelf::create();
                this->runAction(pAction);
            });

            pPanel->addChild(button, kChildTagBtnRestart);

            auto label = Label::createWithTTF(BUTTON_RESTART_TEXT, "fonts/arial.ttf", BUTTON_RESTART_TEXT_FONT_SIZE);

            label->setPosition(button->getContentSize() * 0.5f);
            label->enableBold();

            button->addChild(label);
            button->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            button->setPosition(BUTTON_RESTART_POS);
        }
    }
}

#pragma mark - ### Public Methods ###
void GameOverState::setEndScore(int score) {
    if (_pLblEndScore != nullptr) {
        _pLblEndScore->setString(StringUtils::format(PANEL_GAMEOVER_LABEL_SCORE_TEXT.c_str(), score));
    }
}

void GameOverState::registerCB(std::function<void ()> callback) {
    _callback = callback;
}
