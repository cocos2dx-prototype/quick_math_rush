//
//  StyleGuide.h
//  QuickMathRush
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef StyleGuide_h
#define StyleGuide_h

#include "cocos2d.h"

static const float CELL_WIDTH  = 260.0f;
static const float CELL_HEIGHT = 120.0f;
static const float LABEL_NUMBER_FONT_SIZE = 50.0f;

static const cocos2d::Color4F DEFAULT_ANSWER_COLOR    = cocos2d::Color4F(cocos2d::Color4B(34, 35, 39 , 255));   // GRAY
static const cocos2d::Color4F WRONG_ANSWER_COLOR  = cocos2d::Color4F(cocos2d::Color4B(251, 48, 48 , 255));  // RED
static const cocos2d::Color4F MANUAL_CORRENT_ANSWER_COLOR = cocos2d::Color4F(cocos2d::Color4B(81, 207, 61 , 255));  // GREEN
static const cocos2d::Color4F AUTO_CORRECT_ANSWER_COLOR = cocos2d::Color4F(cocos2d::Color4B(48, 48, 207 , 255));  // BLUE

static const std::array<cocos2d::Vec2, 4> CELL_POSITIONS= {
    cocos2d::Vec2(470.0f, 300.0f),
    cocos2d::Vec2(810.0f, 300.0f),
    cocos2d::Vec2(470.0f, 160.0f),
    cocos2d::Vec2(810.0f, 160.0f)
};

static const std::string ADDITION_EQUATION = "%d %c %d";

#endif /* StyleGuide_h */
