//
//  MultiplicationMode.cpp
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#include "MultiplicationMode.hpp"
#include "GameConfig.h"
#include <algorithm>

MultiplicationMode::MultiplicationMode()
    : _rng(std::random_device{}())
{
}

Question MultiplicationMode::getNewQuestion()
{
    // Difficulty progression
    //
    // Round 0 : 2 ~ 4
    // Round 1 : 4 ~ 8
    // Round 2 : 6 ~ 12
    //
    const int minValue = 2 + _correctCount * 2;
    const int maxValue = 4 + _correctCount * 4;

    _currentQuestion.A = randomInt(minValue, maxValue);
    _currentQuestion.B = randomInt(minValue, maxValue);

    _currentQuestion.op = '*';

    _currentQuestion.correctAnswer =
        _currentQuestion.A * _currentQuestion.B;

    auto wrongAnswers = generateWrongAnswers(
        _currentQuestion.A,
        _currentQuestion.B,
        _currentQuestion.correctAnswer);

    std::vector<int> allAnswers = wrongAnswers;
    allAnswers.push_back(_currentQuestion.correctAnswer);

    std::shuffle(allAnswers.begin(), allAnswers.end(), _rng);

    for (size_t i = 0; i < allAnswers.size(); ++i) {
        _currentQuestion.answers[i] = allAnswers[i];

        if (allAnswers[i] == _currentQuestion.correctAnswer) {
            _currentQuestion.correctIndex =
                static_cast<int>(i);
        }
    }

    return _currentQuestion;
}

bool MultiplicationMode::submitAnswer(int selectedAnswer) {
    bool correct =
        selectedAnswer == _currentQuestion.correctAnswer;

    if (correct) {
        ++_correctCount;
    }

    if (_callback) {
        _callback(correct, _correctCount);
    }

    return correct;
}

Question MultiplicationMode::getCurrentQuestion() {
    return _currentQuestion;
}

void MultiplicationMode::reset() {
    _correctCount = 0;
}

int MultiplicationMode::randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);

    return dist(_rng);
}

std::vector<int> MultiplicationMode::generateWrongAnswers(
    int A,
    int B,
    int correctAnswer) {
    std::vector<int> candidates;

    if (A == B) {
        // Rule:
        // correct + A
        // correct - A
        // correct * 2

        candidates.push_back(correctAnswer + A);

        candidates.push_back(std::max(CLAMP_MIN_ANSWER, correctAnswer - A));

        candidates.push_back(correctAnswer * FIX_ANSWER_MULTIPLE_VALUE);
    } else {
        // Rule:
        // correct+A
        // correct+B
        // correct-A
        // correct-B

        candidates.push_back(correctAnswer + A);
        candidates.push_back(correctAnswer + B);
        candidates.push_back(std::max(CLAMP_MIN_ANSWER, correctAnswer - A));
        candidates.push_back(std::max(CLAMP_MIN_ANSWER, correctAnswer - B));

        // Remove duplicates

        std::sort(candidates.begin(), candidates.end());

        candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

        // Remove correct answer if present

        candidates.erase(std::remove(candidates.begin(), candidates.end(), correctAnswer), candidates.end());

        std::shuffle(candidates.begin(), candidates.end(), _rng);

        if (candidates.size() > (TOTAL_ANSWER - 1)) {
            candidates.resize(TOTAL_ANSWER - 1);
        }
    }

    return candidates;
}
