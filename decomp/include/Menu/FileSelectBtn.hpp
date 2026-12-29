#pragma once

#include "Input/Pad.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"
#include "System/BitFlag32.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

class FileSelectBtn;
class FileSelectLayoutMgr;
class FileStateOne;
class PadMgr;
struct S_00457510;
struct S_C_006F327C_1F4;
struct S_C_006F327C_1F4_0;
struct S_C_006F327C_C8;
class SaveData;
namespace sead { class Heap; }

// The buttons and the touch screen for each kind of user, so that menus, events and the player don't all see the same press.
// 0xa80 bytes, as far as is known
class PadMgr
{
public:
    PadMgr(); // 0019AF4C
    s32 showKeyboard(u8* outWakeUpState); // 0019AAFC
    void update(s32 index); // 0019ADE8
    void resetPad(s32 pad); // 0019AD50
    static void createInstance(sead::Heap* heap); // 0019AB64
    void setUpKeyboard(sead::Heap* heap); // 0019ACC8
    void pausePad(s32 pad, s32 frames); // 0019AA9C
    void requestKeyboard(const char16* text); // 0019AC24

    u8 unk0[0x10];
    Pad mPads[4]; // 10
    s32 mPauseFrames[4]; // 650
    sead::Random mRandom; // 660
    u8 unk670[0x1];
    bool mIsKeyboardRequested; // 671
    bool mIsKeyboardDone; // 672
    bool mIsKeyboardShown; // 673
    nn::swkbd::Config mKeyboardConfig; // 674
    s32 mKeyboardBufferSize; // A74
    s32 mKeyboardBuffer; // A78
    s32 mKeyboardInitialText; // A7C
};

// 0x64 bytes, as far as is known
struct S_C_006F327C_1F4_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_C_006F327C_C8
{
    u8 unk0[0x4];
};

// 0xf bytes, as far as is known
struct S_00457510
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0x4 bytes, as far as is known
struct S_C_006F327C_1F4
{
    S_C_006F327C_1F4_0* unk0; // 0
};

// The three save files, what belongs to all of them, and which parts still have to be written.
// 0x4420 bytes, as far as is known
class SaveData
{
public:
    SaveData(); // 00293C24
    void reset(); // 0029386C
    void resetFile(s32 file); // 00293AE4
    void deactivateFiles(); // 0029383C
    void setHardMode(s32 file); // 002937AC
    void copyFile(s32 to, s32 from); // 002937C4
    void setPlayerName(s32 file, sead::WSafeString* name); // 002939A4

    SaveFile mFiles[3]; // 0
    s32 mVersion; // 420C
    s32 mLastFile; // 4210
    bool mIsHardModeUnlocked; // 4214
    u8 unk4215[0x1f3];
    s32 mCommonChecksum; // 4408
    sead::BitFlag32 mFileFlags[3]; // 440C
    u16 mFileIds[3]; // 4418
    u8 unk441E[0x2];
};

// One of the three save files on the lower screen of the file selection.
// 0x104 bytes
class FileSelectBtn : public WidgetGroup
{
public:
    enum State {
        cState_Wait = 0,
        cState_KeyOn = 1,
        cState_Decide = 2,
        cState_Selected = 3,
        cState_Cancel = 4,
        cState_DeleteDecide = 5,
        cState_DeleteFinish = 6,
        cState_DeleteToWait = 7,
        cState_CopyMaster = 8,
        cState_CopyCancel = 9,
        cState_CopyChoice = 10,
        cState_KeyOnCopy = 11,
        cState_CopyChoiced = 12,
        cState_CopyDest = 13,
        cState_CopyDecide = 14,
        cState_CopyFinish = 15,
        cState_CopyToWait = 16,
    };

    SEAD_RTTI_OVERRIDE(FileSelectBtn, WidgetGroup);
    FileSelectBtn(u8 file); // 00474FCC
    virtual void startIn(); // 0047F9B0 v14
    virtual void startWait(); // 00474894 v24
    virtual void updateWait(); // 0047481C v28
    void enterWait(); // 004748EC
    void executeWait(); // 00474EB0
    void enterKeyOn(); // 0047490C
    void executeKeyOn(); // 00474818
    void enterDecide(); // 00474AA0
    void executeDecide(); // 004748C0
    void enterSelected(); // 00474B58
    void executeSelected(); // 00474908
    void enterCancel(); // 00474A7C
    void executeCancel(); // 00474898
    void enterDeleteDecide(); // 00474D7C
    void executeDeleteDecide(); // 00474AEC
    void enterDeleteFinish(); // 00474DF0
    void executeDeleteFinish(); // 00474AF0
    void enterDeleteToWait(); // 00474E8C
    void executeDeleteToWait(); // 00474B0C
    void enterCopyMaster(); // 00474CE0
    void executeCopyMaster(); // 00474A50
    void enterCopyCancel(); // 00474B80
    void executeCopyCancel(); // 00474934
    void enterCopyChoice(); // 00474BA4
    void executeCopyChoice(); // 0047495C
    void enterKeyOnCopy(); // 00474B5C
    void executeKeyOnCopy(); // 00474930
    void enterCopyChoiced(); // 00474D58
    void executeCopyChoiced(); // 00474AC4
    void enterCopyDest(); // 00474B34
    void executeCopyDest(); // 004748E8
    void enterCopyDecide(); // 00474BC0
    void executeCopyDecide(); // 00474A20
    void enterCopyFinish(); // 00474C0C
    void executeCopyFinish(); // 00474A24
    void enterCopyToWait(); // 00474D04
    void executeCopyToWait(); // 00474A54

    StateMachine<FileSelectBtn> mStateMachine; // C8
    LayoutAnim mAnim; // EC
    u8 mFile; // F8
    u8 unkF9[0x3];
    FileStateOne* mFileState; // FC
    bool mNeedsUpdate; // 100
    u8 unk101[0x3];
};

extern s32 sFileSelectCheckOnTracks[3];
extern sead::SafeString sFileSelectBName;
extern sead::SafeString sFileSelectBtnName;
extern sead::SafeString sUserNamePaneName;
extern sead::SafeString sNewFileLabel;
extern sead::SafeString sHeadLineSelectedLabel;
extern sead::SafeString sCopyFileOnePaneName;
extern sead::SafeString sFileSelectButtonFramePaneName;
extern FileSelectLayoutMgr* sFileSelectLayoutMgr;
extern sead::SafeString sFileSelectBPaneNames[3];
