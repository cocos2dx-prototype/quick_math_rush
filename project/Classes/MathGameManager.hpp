//
//  MathGameManager.hpp
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef MathGameManager_hpp
#define MathGameManager_hpp

#include <memory>
#include <functional>

#include "IMathMode.h"
#include "AdditionMode.hpp"
#include "MultiplicationMode.hpp"
#include "GameDefine.h"

class MathGameManager
{
public:
    using ResultCallback = IMathMode::ResultCallback;

public:
    MathGameManager();

    void setMode(MathModeType type);

    Question getNewQuestion();
    
    Question getCurrentQuestion();

    bool submitAnswer(int answer);

    void setResultCallback(ResultCallback callback);

    MathModeType getCurrentMode() const;
    
    void mathReset();

private:
    std::unique_ptr<IMathMode> _mode;

    MathModeType _currentMode = MathModeType::Addition;
};

#endif /* MathGameManager_hpp */
