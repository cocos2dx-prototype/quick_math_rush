//
//  AdditionMode.cpp
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#include "AdditionMode.hpp"
#include "GameConfig.h"

#include <algorithm>

AdditionMode::AdditionMode()
    : _rng(std::random_device{}())
{
}

Question AdditionMode::getNewQuestion()
{
    const int minValue = ADDITIONMODE_MIN_VALUE + _correctCount * ADDITIONMODE_INCREASE_MIN_VALUE;
    const int maxValue = ADDITIONMODE_MAX_VALUE + _correctCount * ADDITIONMODE_INCREASE_MAX_VALUE;

    _currentQuestion.A = randomInt(minValue, maxValue);
    _currentQuestion.B = randomInt(minValue, maxValue);
    _currentQuestion.op = '+';
    _currentQuestion.correctAnswer =
        _currentQuestion.A + _currentQuestion.B;

    auto wrongAnswers = generateWrongAnswers(
        _currentQuestion.correctAnswer);

    std::vector<int> allAnswers = wrongAnswers;
    allAnswers.push_back(_currentQuestion.correctAnswer);

    std::shuffle( allAnswers.begin(), allAnswers.end(), _rng);

    for (size_t i = 0; i < allAnswers.size(); ++i) {
        _currentQuestion.answers[i] = allAnswers[i];

        if (allAnswers[i] == _currentQuestion.correctAnswer){
            _currentQuestion.correctIndex = static_cast<int>(i);
        }
    }

    return _currentQuestion;
}

bool AdditionMode::submitAnswer(int selectedAnswer) {
    bool correct = (selectedAnswer == _currentQuestion.correctAnswer);

    if (correct) {
//        ++_correctCount;
    }

    if (_callback) {
        _callback(correct, _correctCount);
    }

    return correct;
}

Question AdditionMode::getCurrentQuestion() {
    return _currentQuestion;
}

void AdditionMode::reset() {
    _correctCount = 0;
}

int AdditionMode::randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(_rng);
}

std::vector<int> AdditionMode::generateWrongAnswers(
    int correctAnswer) {
    auto offsets = OFFSETS_WRONG_ANSWER;

    std::vector<int> candidates;

    for (int offset : offsets) {
        int value = std::max(CLAMP_MIN_ANSWER, correctAnswer + offset);

        if (value != correctAnswer) {
            candidates.push_back(value);
        }
    }

    std::sort(candidates.begin(), candidates.end());
    candidates.erase(
        std::unique(candidates.begin(), candidates.end()),
        candidates.end());

    std::shuffle(candidates.begin(), candidates.end(), _rng);

    if (candidates.size() > (TOTAL_ANSWER - 1)) {
        candidates.resize(TOTAL_ANSWER - 1);
    }

    return candidates;
}
