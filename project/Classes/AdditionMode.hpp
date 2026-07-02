//
//  AdditionMode.hpp
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef AdditionMode_hpp
#define AdditionMode_hpp

#include "IMathMode.h"
#include <random>

class AdditionMode : public IMathMode
{
public:
    AdditionMode();

    Question getNewQuestion() override;

    bool submitAnswer(int selectedAnswer) override;
    
    Question getCurrentQuestion() override;
    
    void reset() override;

private:
    int randomInt(int min, int max);

    std::vector<int> generateWrongAnswers(int correctAnswer);

    void shuffleAnswers(Question& question);

private:
    int _correctCount = 0;

    Question _currentQuestion;

    std::mt19937 _rng;
};

#endif /* AdditionMode_hpp */
