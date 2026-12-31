#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class FileSelectBBackButton;
class FileSelectBButton;
class FileSelectBStartButton;
class FileSelectBtn;
class GameTextBox;
class MessageWriter;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

// The lower screen of the file selection: three files, and the buttons for starting, copying, deleting and naming them.
// 0x238 bytes
class FileSelectB : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(FileSelectB, LayoutWindow);
    FileSelectB(); // 0045BB5C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 0045B450 v10
    virtual void startWait(); // 00456D70 v24
    virtual void updateWait(); // 00456C90 v28
    virtual void onHidden(); // 0045B640 v34
    void unselectButtons(); // 00459280
    void selectFile(s32 file); // 00459A84
    void closeButtons(); // 00457510
    void selectButton(s32 button, bool playsSound); // 004576CC
    void updateTouch(); // 0045918C
    void decideButton(); // 00459388
    void enterWait(); // 00457440
    void executeWait(); // 0045B84C
    void exitWait(s32 next); // 0045737C
    void enterButtonDecideToSelected(); // 0045B3D8
    void executeButtonDecideToSelected(); // 0045B1DC
    void enterAnimToSelected(); // 0045AB40
    void executeAnimToSelected(); // 00459AF0
    void enterModeSelect(); // 0045A1E4
    void executeModeSelect(); // 00458460
    void enterModeSelected(); // 0045A89C
    void executeModeSelected(); // 004596A0
    void enterNewSelected(); // 0045A3F4
    void executeNewSelected(); // 00458E18
    void enterCntSelected(); // 0045A264
    void executeCntSelected(); // 00458694
    void enterAnimToWait(); // 00459BCC
    void executeAnimToWait(); // 0045792C
    void enterEnd(); // 00457080
    void executeEnd(); // 0045B44C
    void enterAnimToDelete(); // 0045A570
    void executeAnimToDelete(); // 0045943C
    void enterDeleteWait(); // 0045A054
    void executeDeleteWait(); // 004580FC
    void enterDeleteCommandDecide(); // 0045B384
    void executeDeleteCommandDecide(); // 0045AEC8
    void enterDeleteDecide(); // 0045A7A4
    void executeDeleteDecide(); // 004594AC
    void enterDeleting(); // 0045969C
    void executeDeleting(); // 00457350
    void enterDeleteFinish(); // 0045A808
    void executeDeleteFinish(); // 00459504
    void enterDeleteFinishToWait(); // 0045B224
    void executeDeleteFinishToWait(); // 0045AAC8
    void enterDeleteCancel(); // 0045A6E4
    void executeDeleteCancel(); // 00459474
    void enterStartCopyFull(); // 0045A918
    void executeStartCopyFull(); // 00459A4C
    void enterCopyFull(); // 00459634
    void executeCopyFull(); // 004570F0
    void enterEndCopyFull(); // 0045A324
    void executeEndCopyFull(); // 00458A3C
    void enterStartCopyChoice(); // 0045AEF0
    void executeStartCopyChoice(); // 0045A538
    void enterCopyChoice(); // 00459E48
    void executeCopyChoice(); // 00457B90
    void enterButtonDecideToStartCopy(); // 0045B400
    void executeButtonDecideToStartCopy(); // 0045B33C
    void enterStartCopy(); // 0045972C
    void executeStartCopy(); // 00457594
    void enterCopyWait(); // 00459668
    void executeCopyWait(); // 004571B0
    void enterCopyDecide(); // 00459ECC
    void executeCopyDecide(); // 00457F88
    void enterCopying(); // 00458AFC
    void executeCopying(); // 00456FD0
    void enterCopyFinish(); // 00459F54
    void executeCopyFinish(); // 00457FC0
    void enterEndCopy(); // 00458B00
    void executeEndCopy(); // 00457008
    void enterCopyCancel(); // 00459CD0
    void executeCopyCancel(); // 00457974
    void enterHeadLineWait(); // 0045A898
    void executeHeadLineWait(); // 00459630
    void enterHeadLineOut(); // 0045A3E4
    void executeHeadLineOut(); // 00458AD4
    void enterHeadLineIn(); // 0045A090
    void executeHeadLineIn(); // 00458438
    s32 getDecidedFile(); // 00576160

    LayoutAnim mIconAnims[11]; // 74
    LayoutAnim mDecideAnim; // F8
    LayoutAnim mTwoButtonsAnim; // 104
    LayoutAnim mThreeButtonsAnim; // 110
    LayoutAnim mDeleteAnim; // 11C
    LayoutAnim mFileFullAnim; // 128
    LayoutAnim mCopyAnim; // 134
    LayoutAnim mHeadLineAnim; // 140
    LayoutAnim mHeadLineTextAnim; // 14C
    LayoutAnim mCommandAnims[3]; // 158
    StateMachine<FileSelectB> mStateMachine; // 17C
    StateMachine<FileSelectB> mHeadLineStateMachine; // 1A0
    FileSelectBButton* mButtons[6]; // 1C4
    FileSelectBStartButton* mStartButton; // 1DC
    FileSelectBBackButton* mBackButton; // 1E0
    FileSelectBtn* mFiles[3]; // 1E4
    MessageWriter* mHeadLineWriter; // 1F0
    GameTextBox* mHeadLineText; // 1F4
    sead::SafeString mHeadLineLabel; // 1F8
    MessageWriter* mFileFullWriter; // 200
    GameTextBox* mFileFullText; // 204
    MessageWriter* mDeleteWriter; // 208
    GameTextBox* mDeleteText; // 20C
    s32 mSelection; // 210
    s32 mSelectedFile; // 214
    bool mIsNaming; // 218
    u8 unk219[0x3];
    sead::WSafeString mPlayerName; // 21C
    bool mIsKeyControl; // 224
    u8 unk225[0x3];
    s32 mCommandFrames; // 228
    s32 mCopyTargetNum; // 22C
    s32 mCopyFile; // 230
    bool mIsHardMode; // 234
    u8 unk235[0x3];
};
