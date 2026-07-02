//
//  SelectionMode.cpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 3/7/26.
//
//

#include "SelectionMode.hpp"
#include "StyleGuide.h"
#include "ui/CocosGUI.h"
#include "GameConfig.h"

USING_NS_CC;

SelectionMode::SelectionMode() {

}

SelectionMode::~SelectionMode() {

}

SelectionMode* SelectionMode::createSelectionMode() {
	auto pRet = new SelectionMode();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool SelectionMode::init() {
	if (!Node::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}
    
	return true;
}

#pragma mark - ### Private Methods ###
void SelectionMode::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;

}

void SelectionMode::initObjects() {
    // Layer Color
    {
        auto pLayerColor = LayerColor::create(Color4B::BLACK, _winSize.width, _winSize.height);
        this->addChild(pLayerColor, kChildTagBG);
    }
    
    // Button Addition Mode
    {
        auto button = ui::Layout::create();
        button->setContentSize(BUTTON_SELECTION_MODE_SIZE);

        button->setBackGroundColorType(
            ui::Layout::BackGroundColorType::SOLID);

        button->setBackGroundColor(BUTTON_SELECTION_MODE_COLOR);
        button->setTouchEnabled(true);
        button->addClickEventListener([this](Ref*) {
            CCLOG("On Addition Mode Selection!");
            _callback(MathModeType::Addition);
            this->removeFromParentAndCleanup(true);
        });

        this->addChild(button, kChildTagBtnAdditionMode);

        auto label = Label::createWithTTF(ADDITION_MODE_TEXT, "fonts/arial.ttf", MODE_TEXT_FONT_SIZE);

        label->setPosition(button->getContentSize() * 0.5f);
        label->enableBold();

        button->addChild(label);
        button->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        button->setPosition(Vec2(_center.x, _center.y + BUTTON_SELECTION_MODE_SIZE.height));
    }
    
    // Button Multiplication Mode
    {
        auto button = ui::Layout::create();
        button->setContentSize(BUTTON_SELECTION_MODE_SIZE);

        button->setBackGroundColorType(
            ui::Layout::BackGroundColorType::SOLID);

        button->setBackGroundColor(BUTTON_SELECTION_MODE_COLOR);
        button->setTouchEnabled(true);
        button->addClickEventListener([this](Ref*) {
            CCLOG("On Multiplication Mode Selection!");
            _callback(MathModeType::Multiplication);
            this->removeFromParentAndCleanup(true);
        });

        this->addChild(button, kChildTagBtnMultiplicationMode);

        auto label = Label::createWithTTF(MULTIPLICATION_MODE_TEXT, "fonts/arial.ttf", MODE_TEXT_FONT_SIZE);

        label->setPosition(button->getContentSize() * 0.5f);
        label->enableBold();

        button->addChild(label);
        button->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        button->setPosition(Vec2(_center.x, _center.y - BUTTON_SELECTION_MODE_SIZE.height));
    }
}

#pragma mark - ### Public Methods ###
void SelectionMode::registerCB(std::function<void (MathModeType)> callback) {
    _callback = callback;
}

