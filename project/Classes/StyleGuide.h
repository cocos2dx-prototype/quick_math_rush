//
//  StyleGuide.h
//  QuickMathRush
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef StyleGuide_h
#define StyleGuide_h

#include "cocos2d.h"

static const cocos2d::Size BUTTON_SELECTION_MODE_SIZE = cocos2d::Size(250, 60);
static const cocos2d::Color3B BUTTON_SELECTION_MODE_COLOR = cocos2d::Color3B(52, 152, 219);
static const std::string ADDITION_MODE_TEXT = "ADDITION";
static const std::string MULTIPLICATION_MODE_TEXT = "MULTIPLICATION";

static const float MODE_TEXT_FONT_SIZE = 28.0f;

static const float CELL_WIDTH  = 260.0f;
static const float CELL_HEIGHT = 120.0f;
static const float LABEL_NUMBER_FONT_SIZE = 50.0f;

static const cocos2d::Color4F DEFAULT_ANSWER_COLOR    = cocos2d::Color4F(cocos2d::Color4B(34, 35, 39 , 255));   // GRAY
static const cocos2d::Color4F WRONG_ANSWER_COLOR  = cocos2d::Color4F(cocos2d::Color4B(251, 48, 48 , 255));  // RED
static const cocos2d::Color4F MANUAL_CORRECT_ANSWER_COLOR = cocos2d::Color4F(cocos2d::Color4B(81, 207, 61 , 255));  // GREEN
static const cocos2d::Color4F AUTO_CORRECT_ANSWER_COLOR = cocos2d::Color4F(cocos2d::Color4B(48, 48, 207 , 255));  // BLUE

static const std::array<cocos2d::Vec2, 4> CELL_POSITIONS= {
    cocos2d::Vec2(470.0f, 300.0f),
    cocos2d::Vec2(810.0f, 300.0f),
    cocos2d::Vec2(470.0f, 160.0f),
    cocos2d::Vec2(810.0f, 160.0f)
};

static const std::string LABEL_SCORE_TEXT = "Score: %d";
static const float LABEL_SCORE_FONT_SIZE = 25.0f;
static cocos2d::Vec2 LABEL_SCORE_POS = cocos2d::Vec2(140.0f, 670.0f);

static const std::string TIMER_SCORE_TEXT = "Timer: %.1f";
static const float LABEL_TIMER_FONT_SIZE = 25.0f;
static cocos2d::Vec2 LABEL_TIMER_POS = cocos2d::Vec2(640.0f, 670.0f);

static const std::string EQUATION_TEXT = "%d %c %d";
static const float EQUATION_FONT_SIZE = 100.0f;
static cocos2d::Vec2 EQUATION_POS = cocos2d::Vec2(640.0f, 480.0f);

// Game Over State
static const cocos2d::Size PANEL_SIZE = cocos2d::Size(500, 300);
static const cocos2d::Vec2 PANEL_POS = cocos2d::Vec2(640.0f - PANEL_SIZE.width * 0.5f, 560.0f - PANEL_SIZE.height * 0.5f);

static const cocos2d::Size BUTTON_RESTART_SIZE = cocos2d::Size(200, 60);
static const cocos2d::Color3B BUTTON_RESTART_COLOR = cocos2d::Color3B(52, 152, 219);
static const cocos2d::Vec2 BUTTON_RESTART_POS = cocos2d::Vec2(PANEL_SIZE.width * 0.5f, 50.0f);
static const std::string BUTTON_RESTART_TEXT = "ReStart";
static const float BUTTON_RESTART_TEXT_FONT_SIZE = 28.0f;

static const std::string PANEL_GAMEOVER_LABEL_GAMEOVER_TEXT = "Game Over";
static const float PANEL_GAMEOVER_LABEL_GAMEOVER_FONT_SIZE = 80.0f;
static const cocos2d::Vec2 PANEL_GAMEOVER_LABEL_GAMEOVER_POS = cocos2d::Vec2(PANEL_SIZE.width * 0.5f, PANEL_SIZE.height - 60.0f);

static const std::string PANEL_GAMEOVER_LABEL_SCORE_TEXT = "Score: %d";
static const float PANEL_GAMEOVER_LABEL_SCORE_FONT_SIZE = 50.0f;
static const cocos2d::Vec2 PANEL_GAMEOVER_LABEL_SCORE_POS = cocos2d::Vec2(PANEL_SIZE.width * 0.5f, PANEL_SIZE.height - 140.0f);;

#endif /* StyleGuide_h */
