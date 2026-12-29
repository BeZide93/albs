#pragma once

#include "Actor/AreaLoad.hpp"
#include "Event/EventReceiver.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CameraAnimPlayer;
class Event;
class ModelResource;
class StaffrollPicture;
namespace sead { class TaskConstructArg; }

// The staff roll: the camera goes through twelve places of the game, shown on a picture that turns around for each new one.
// 0x150 bytes
class TaskStaffroll : public TaskMainGame
{
public:
    enum State {
        cState_Wait = 0,
        cState_Fadein = 1,
        cState_Picture = 2,
        cState_FadeoutWait = 3,
        cState_Fadeout = 4,
        cState_Copyright = 5,
        cState_EndWait = 6,
        cState_End = 7,
    };

    SEAD_RTTI_OVERRIDE(TaskStaffroll, TaskMainGame);
    TaskStaffroll(sead::TaskConstructArg* a1); // 0025E6C0
    ~TaskStaffroll(); // 0025ECE0
    virtual void enterScene(); // 0025DB38 v60
    virtual void calcScene(); // 0025DA04 v64
    virtual void exitScene(); // 0025DAA8 v68
    virtual void prepareGame(); // 0025E3B0 v6C
    void enterWait(); // 0025E25C
    void executeWait(); // 0025E63C
    void enterFadein(); // 0025E2F8
    void executeFadein(); // 0025DB78
    void enterPicture(); // 0025E36C
    void executePicture(); // 0025E0E8
    void executeFadeoutWait(); // 0025E308
    void enterFadeout(); // 0025E344
    void executeFadeout(); // 0025DFEC
    void executeCopyright(); // 0025E2C4
    void executeEndWait(); // 0025DFA8
    void enterEnd(); // 0025E01C
    void executeEnd(); // 0025E638
    bool turnPicture(); // 0031D8C4
    void startCameraAnim(); // 0025DCF8
    void onEventCalc(Event* event); // 0025E370

    StageLocation mStageLocation; // BC
    StateMachine<TaskStaffroll> mStateMachine; // C8
    ModelResource* mCameraAnimResource; // EC
    CameraAnimPlayer* mCameraAnimPlayer; // F0
    StaffrollPicture* mPicture; // F4
    EventReceiver mEventReceiver; // F8
    s32 mStageIndex; // 134
    bool mNeedsStageChange; // 138
    u8 unk139[0x7];
    sead::TickTime mStartTime; // 140
    s32 unk148; // 148
    u8 unk14C[0x4];
};
