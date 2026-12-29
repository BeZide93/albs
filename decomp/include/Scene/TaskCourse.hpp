#pragma once

#include "System/CalculateTaskTypes.hpp"
#include "Types.hpp"

class TaskStage;
namespace sead { class TaskConstructArg; }

// 0xc0 bytes
class TaskCourse : public sead::CalculateTask
{
public:
    TaskCourse(sead::TaskConstructArg* a1); // 0014B148
    ~TaskCourse(); // 0048D1AC
    virtual void prepare(); // 0014B0D0 v28
    virtual void enter(); // 0014B0C0 v30
    virtual void exit(); // 0014B08C v34
    bool requestStage(s32 fader); // 0014AFE8
    bool requestCourse(TaskCourse** outTask, s32 fader); // 0014B00C

    TaskStage* mStage; // BC
};
