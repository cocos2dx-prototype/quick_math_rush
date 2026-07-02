//
//  IMathMode.h
//  QuickMathRush-desktop
//
//  Created by hoangbui-fe on 1/7/26.
//

#ifndef IMathMode_h
#define IMathMode_h

#include "GameDefine.h"

class IMathMode
{
public:

    using ResultCallback =
        std::function<void(bool isCorrect, int correctCount)>;

    virtual ~IMathMode() = default;

    virtual Question getNewQuestion() = 0;

    virtual bool submitAnswer(int selectedAnswer) = 0;
    
    virtual Question getCurrentQuestion() = 0;

    virtual void reset() = 0;
    
    void setResultCallback(ResultCallback callback) {
        _callback = std::move(callback);
    }
    

protected:

    ResultCallback _callback;
};

#endif /* IMathMode_h */
