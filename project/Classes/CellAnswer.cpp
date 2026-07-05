//
//  CellAnswer.cpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 1/7/26.
//
//

#include "CellAnswer.hpp"
#include "StyleGuide.h"

USING_NS_CC;

CellAnswer::CellAnswer() {

}

CellAnswer::~CellAnswer() {

}

CellAnswer* CellAnswer::createCellAnswer() {
	auto pRet = new CellAnswer();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool CellAnswer::init() {
	if (!Node::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}
    
	return true;
}

void CellAnswer::update(float delta) {
    Node::update(delta);
}

void CellAnswer::onEnter() {
    Node::onEnter();
    enableTouch();
}

void CellAnswer::onExit() {
    _eventDispatcher->removeEventListener(_pTouchListener);
    Node::onExit();
}

void CellAnswer::enableTouch() {
    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = CC_CALLBACK_2(CellAnswer::onTouchBegan, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    
    _pTouchListener = listener;
}

bool CellAnswer::onTouchBegan(Touch *touch, Event *unused_event) {
    if (!_touchEnable) {
        return false;
    }
    
    auto touchPos = touch->getLocation();
    Vec2 local = this->convertToNodeSpace(touchPos);
    Rect rect(0, 0, this->getContentSize().width, this->getContentSize().height);
    if (rect.containsPoint(local)) {
        if (_callback) {
            _callback(_number);
        }
        
        return true;
    }
    
    return false;
}

#pragma mark - ### Private Methods ###
void CellAnswer::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;

}

void CellAnswer::initObjects() {
    // DrawNode
    {
        auto drawNode = DrawNode::create();
        this->addChild(drawNode, kChildTagDrawNode);
        _drawNode = drawNode;
        this->setContentSize(Size(CELL_WIDTH, CELL_HEIGHT));
    }
    
    // Label Number
    {
        auto pLabel = Label::createWithTTF("0", "fonts/arial.ttf", LABEL_NUMBER_FONT_SIZE);
        this->addChild(pLabel, kChildTagLblNumber);
        pLabel->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pLabel->setHorizontalAlignment(TextHAlignment::CENTER);
        pLabel->setPosition(Vec2(this->getContentSize() * 0.5f));
        pLabel->setColor(Color3B::WHITE);
        pLabel->enableBold();
        _pLblNumber = pLabel;
    }
    
    this->setCascadeOpacityEnabled(true);
}

void CellAnswer::_drawRectByColor(DrawNode* drawNode, Color4F color) {
    drawNode->clear();
    const float w = CELL_WIDTH;
    const float h = CELL_HEIGHT;
    const float borderWidth = 4.0f;

    Vec2 bl(0, 0);
    Vec2 br(w, 0);
    Vec2 tr(w, h);
    Vec2 tl(0, h);

    // Fill color
    Color4F fillColor = color;

    // Border color
    Color4F borderColor = Color4F::WHITE;
    
    // Fill
    drawNode->drawSolidRect(bl, tr, fillColor);

    // Border
    drawNode->drawSegment(bl, br, borderWidth * 0.5f, borderColor);
    drawNode->drawSegment(br, tr, borderWidth * 0.5f, borderColor);
    drawNode->drawSegment(tr, tl, borderWidth * 0.5f, borderColor);
    drawNode->drawSegment(tl, bl, borderWidth * 0.5f, borderColor);
}

#pragma mark - ### Public Methods ###
void CellAnswer::setNumber(int number) {
    _number = number;
    if (_pLblNumber != nullptr) {
        _pLblNumber->setString(std::to_string(number));
    }
}

void CellAnswer::setTouchEnable(bool enable) {
    _touchEnable = enable;
}

void CellAnswer::registerCB(std::function<void (int)> callback) {
    _callback = callback;
}

void CellAnswer::showDefaultAnswer() {
    _touchEnable = true;
    _drawRectByColor(_drawNode, DEFAULT_ANSWER_COLOR);
    _pLblNumber->setColor(Color3B::WHITE);
}

void CellAnswer::showCorrectAnswer(bool isAuto) {
    _touchEnable = false;
    
    Color4F answerColor = isAuto ? AUTO_CORRECT_ANSWER_COLOR : MANUAL_CORRECT_ANSWER_COLOR;
    _drawRectByColor(_drawNode, answerColor);
    _pLblNumber->setColor(Color3B::BLACK);
    this->stopAllActions();
    this->setOpacity(0);
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(FadeTo::create(0.15f, 255));
    this->runAction(Sequence::create(listActions));
}

void CellAnswer::showWrongAnswer() {
    _touchEnable = false;
    _drawRectByColor(_drawNode, WRONG_ANSWER_COLOR);
    _pLblNumber->setColor(Color3B::BLACK);
    this->stopAllActions();
    this->setOpacity(0);
    Vector<FiniteTimeAction*> listActions;
    listActions.pushBack(FadeTo::create(0.15f, 255));
    this->runAction(Sequence::create(listActions));
}
