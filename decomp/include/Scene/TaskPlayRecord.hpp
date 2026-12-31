#pragma once

#include "Actor/Player/PlayerObject.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveState.hpp"
#include "Scene/TaskScene.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

struct S_004C403C_14;
struct S_005415F4;
struct S_C_006DAA8C_BC;
class SaveMgr;
class SaveThread;
class TaskPlayRecord;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// The save data and the thread that reads and writes it. In states 0 and 1 nothing is going on.
// 0x4dec bytes, as far as is known
class SaveMgr
{
public:
    SaveMgr(); // 004C4268
    void unmount(); // 00101BC8
    static void createInstance(sead::Heap* heap); // 004C3914
    void savePlayerForEnding(); // 004C40E8
    void selectFile(s32 file); // 004C38B0
    bool load(); // 004C3DF4
    bool requestSave(); // 004C3F88
    bool applyFile(); // 004C3A70
    bool update(); // 004C4110
    bool requestFormat(); // 004C4218
    void getPlayerName(sead::WBufferedSafeString* out); // 00584084
    bool saveShadowLinks(); // 004C397C
    bool save(s32 entrance); // 004C3E44
    bool copyFile(s32 to, s32 from); // 004C3798
    bool deleteFile(s32 file); // 004C3824
    bool setHardModeUnlocked(bool isUnlocked); // 004C403C
    void start(SaveThread* thread); // 004C36DC
    bool storeFile(s32 entrance); // 004C3BB8

    u8 unk0[0x10];
    SaveThread* mThread; // 10
    SaveFile* mFile; // 14
    CourseFlagsSaveData mMapFlags[32]; // 18
    PlayerSaveData mEndingPlayer; // 818
    bool mWasCreated; // 9B8
    bool mIsMounted; // 9B9
    bool mNeedsLoad; // 9BA
    u8 mSavedLifeMax; // 9BB
    s32 mFileNum; // 9BC
    SaveState mState; // 9C0
    bool mKeepsLastFile; // 9C4
    u8 unk9C5[0x3];
    s32 mLastSaveFrame; // 9C8
    SaveData mSaveData; // 9CC
};

// 0x4 bytes, as far as is known
struct S_C_006DAA8C_BC
{
    u8 unk0[0x4];
};

// 0x1601 bytes, as far as is known
struct S_004C403C_14
{
    u8 unk0[0x1600];
    u8 unk1600; // 1600
};

// 0xae bytes, as far as is known
struct S_005415F4
{
    u8 unk0[0xad];
    s8 unkAD; // AD
};

// After the staff roll: shows the player's record, then once whether the hard mode is open, and goes to the file select.
// 0xe0 bytes
class TaskPlayRecord : public TaskScene
{
public:
    enum State {
        cState_Sleep = 0,
        cState_DispRecord = 1,
        cState_DispInfo = 2,
        cState_End = 3,
    };

    SEAD_RTTI_OVERRIDE(TaskPlayRecord, TaskScene);
    TaskPlayRecord(sead::TaskConstructArg* arg); // 0029DC7C
    ~TaskPlayRecord(); // 0029E188
    virtual void prepareScene(); // 0029DAF4 v5C
    virtual void enterScene(); // 0029DAEC v60
    virtual void calcScene(); // 0029D9FC v64
    virtual void exitScene(); // 0029DA84 v68
    void executeSleep(); // 0029DACC
    void enterSleep(); // 0029DB68
    void enterDispRecord(); // 0029DC30
    void executeDispRecord(); // 0029DB6C
    void enterDispInfo(); // 0029DBBC
    void executeDispInfo(); // 0029DB38
    void enterEnd(); // 0029DAF0
    void executeEnd(); // 0029DC40

    StateMachine<TaskPlayRecord> mStateMachine; // BC
};

extern sead::IDisposer* sStaffCreditMgrDisposer;
