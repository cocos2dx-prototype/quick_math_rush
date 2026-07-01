//
//  GameDefine.h
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef GameDefine_h
#define GameDefine_h

#include <array>

enum class MathModeType {
    Addition,
    Multiplication
};

struct Question {
    int A = 0;
    int B = 0;

    char op = '+';          // '+' or '*'

    int correctAnswer = 0;

    std::array<int,4> answers;

    int correctIndex = 0;
};

#endif /* GameDefine_h */
