#pragma once

#include "Raw.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TaskConstructArg; }

// What the tasks of all scenes have in common.
// 0xbc bytes, as far as is known
class TaskScene : public sead::CalculateTask
{
public:
    SEAD_RTTI_OVERRIDE(TaskScene, sead::CalculateTask);
    TaskScene(sead::TaskConstructArg* arg, const char* name); // 0025D9E8
    ~TaskScene(); // 0025DA00
    virtual void prepare(); // 0025D9A0 v28
    virtual void enter(); // 0025D994 v30
    virtual void exit(); // 0025D92C v34
    virtual void calc(); // 0025D920 v58
    virtual void prepareScene(); // 0025D91C v5C
    virtual void enterScene(); // 0025D918 v60
    virtual void calcScene(); // 0025D910 v64
    virtual void exitScene(); // 0025D914 v68

};

inline TaskScene::~TaskScene()
{

}
