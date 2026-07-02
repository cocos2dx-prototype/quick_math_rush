//
//  CellAnswer.hpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 1/7/26.
//
//

#ifndef CellAnswer_hpp
#define CellAnswer_hpp

#include "cocos2d.h"

class CellAnswer : public cocos2d::Node {
public:
	CellAnswer();
	~CellAnswer();

public:
	enum ChildTag {
        None = 0,
        kChildTagDrawNode,
        kChildTagLblNumber,
	};

public:
	static CellAnswer* createCellAnswer();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();
    
    void enableTouch();
    bool onTouchBegan(cocos2d::Touch *touch, cocos2d::Event *unused_event);

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;

    cocos2d::DrawNode* _drawNode = nullptr;
    cocos2d::Label* _pLblNumber = nullptr;
    
    cocos2d::EventListenerTouchOneByOne* _pTouchListener = nullptr;
    std::function<void (int)> _callback;
    int _number = 0;
    bool _touchEnable = false;
    
public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();

    void _drawRectByColor(cocos2d::DrawNode* drawNode, cocos2d::Color4F color);
public:
public:
    void setNumber(int number);
    void setTouchEnable(bool enable);
    void registerCB(std::function<void (int)> callback);
    void showDefaultAnswer();
    void showCorrectAnswer(bool isAuto);
    void showWrongAnswer();
};

#endif /* CellAnswer_hpp */
