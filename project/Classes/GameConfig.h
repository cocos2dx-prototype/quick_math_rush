//
//  GameConfig.h
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef GameConfig_h
#define GameConfig_h

#include "cocos2d.h"

static const float MATCH_MAX_TIME = 10.0f;
static const float MATCH_MIN_TIME = 3.0f;
static const float TIME_REDUCE_STEP = 0.2f;

static const int TOTAL_ANSWER = 4;

static const float TIME_WAITING_NEW_ROUND = 1.0f;
static const int CLAMP_MIN_ANSWER = 2;

// Addition Mode Config
static const std::array<int, 6> OFFSETS_WRONG_ANSWER = { -3, -2, -1, 1, 2, 3 };
static const int ADDITIONMODE_MIN_VALUE = 1;
static const int ADDITIONMODE_MAX_VALUE = 5;
static const int ADDITIONMODE_INCREASE_MIN_VALUE = 3;
static const int ADDITIONMODE_INCREASE_MAX_VALUE = 6;

// Multiplication Mode Config
static const int FIX_ANSWER_MULTIPLE_VALUE = 2;

#endif /* GameConfig_h */
