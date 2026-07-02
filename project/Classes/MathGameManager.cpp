//
//  MathGameManager.cpp
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#include "MathGameManager.hpp"

MathGameManager::MathGameManager() {
    setMode(MathModeType::Addition);
}

void MathGameManager::setMode(MathModeType type) {
    _currentMode = type;

    switch (_currentMode) {
        case MathModeType::Addition:
            _mode = std::make_unique<AdditionMode>();
            break;

        case MathModeType::Multiplication:
//            _mode = std::make_unique<MultiplicationMode>();
            break;
    }
}

Question MathGameManager::getNewQuestion() {
    if (!_mode) {
        return Question{};
    }

    return _mode->getNewQuestion();
}

Question MathGameManager::getCurrentQuestion() {
    if (!_mode) {
        return Question{};
    }

    return _mode->getCurrentQuestion();
}

bool MathGameManager::submitAnswer(int answer) {
    if (!_mode) {
        return false;
    }

    return _mode->submitAnswer(answer);
}

void MathGameManager::setResultCallback(ResultCallback callback) {
    if (_mode) {
        _mode->setResultCallback(std::move(callback));
    }
}

MathModeType MathGameManager::getCurrentMode() const {
    return _currentMode;
}

void MathGameManager::mathReset() {
    if (_mode) {
        _mode->reset();
    }
}
