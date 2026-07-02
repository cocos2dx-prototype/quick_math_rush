//
//  SelectionMode.hpp
//  QuickMathRush
//
//  Created by hoangbui-fe on 3/7/26.
//
//

#ifndef SelectionMode_hpp
#define SelectionMode_hpp

#include "cocos2d.h"
#include "GameDefine.h"

class SelectionMode : public cocos2d::Node {
public:
	SelectionMode();
	~SelectionMode();

public:
	enum ChildTag {
        None = 0,
        kChildTagBG,
        kChildTagBtnAdditionMode,
        kChildTagBtnMultiplicationMode
	};

public:
	static SelectionMode* createSelectionMode();

private:
	virtual bool init();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
    
    std::function<void (MathModeType)> _callback;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
public:
    void registerCB(std::function<void (MathModeType)> callback);
};

#endif /* SelectionMode_hpp */
