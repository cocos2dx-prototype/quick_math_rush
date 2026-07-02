//
//  MultiplicationMode.hpp
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef MultiplicationMode_hpp
#define MultiplicationMode_hpp

#include "IMathMode.h"

#include <random>
#include <vector>
#include <array>

class MultiplicationMode : public IMathMode
{
public:
    MultiplicationMode();

    Question getNewQuestion() override;

    bool submitAnswer(int selectedAnswer) override;
    
    Question getCurrentQuestion() override;
    
    void reset() override;

private:
    int randomInt(int min, int max);

    std::vector<int> generateWrongAnswers(
        int A,
        int B,
        int correctAnswer);

private:
    int _correctCount = 0;

    Question _currentQuestion;

    std::mt19937 _rng;
};

#endif /* MultiplicationMode_hpp */
