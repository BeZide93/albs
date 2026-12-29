#pragma once

#include "Scene/TaskScene.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

struct S_C_006E5B40_C0;
class ShadowLinkList;
class TaskFileFormatCheck;
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_C_006E5B40_C0
{
    u8 unk0[0x4];
};

// Runs after the start: prepares the save data, or deletes all of it when the player holds the buttons for that.
// 0xe4 bytes
class TaskFileFormatCheck : public TaskScene
{
public:
    enum State {
        cState_Wait = 0,
        cState_Preparing = 1,
        cState_Prepared = 2,
        cState_Ask = 3,
        cState_Confirm = 4,
        cState_DeleteStart = 5,
        cState_Deleting = 6,
        cState_Deleted = 7,
        cState_DeleteEnd = 8,
    };

    SEAD_RTTI_OVERRIDE(TaskFileFormatCheck, TaskScene);
    TaskFileFormatCheck(sead::TaskConstructArg* a1); // 0037B310
    ~TaskFileFormatCheck(); // 0037B814
    virtual void prepareScene(); // 0037AFFC v5C
    virtual void enterScene(); // 0037AED4 v60
    virtual void calcScene(); // 0037AE48 v64
    virtual void exitScene(); // 0037AED0 v68
    void enterWait(); // 0037B080
    void executeWait(); // 0037B2B8
    void enterPreparing(); // 0037B224
    void executePreparing(); // 0037B124
    void enterPrepared(); // 0037B1F4
    void executePrepared(); // 0037B0AC
    void enterAsk(); // 0037AFC4
    void executeAsk(); // 0037B254
    void enterConfirm(); // 0037B1C0
    void executeConfirm(); // 0037AF34
    void enterDeleteStart(); // 0037B234
    void executeDeleteStart(); // 0037B174
    void enterDeleting(); // 0037B1F0
    void executeDeleting(); // 0037B054
    void enterDeleted(); // 0037B1E0
    void executeDeleted(); // 0037AF94
    void enterDeleteEnd(); // 0037B214
    void executeDeleteEnd(); // 0037B0E8

    s16 mWaitFrames; // BC
    u16 unkBE; // BE
    StateMachine<TaskFileFormatCheck> mStateMachine; // C0
};

extern ShadowLinkList* sFileSelectShadowLinks;
extern sead::IDisposer* sFileFormatLayoutMgrDisposer;
extern sead::SafeString sFileFormatAskLabel;
