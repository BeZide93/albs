#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageWriter;
namespace nw { namespace lyt { class Pane; } }

// The upper screen of the file selection: the chosen file's place, rupees and equipment, and the running text about Hero Mode.
// 0x16c bytes
class FileSelectT : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(FileSelectT, LayoutWindow);
    FileSelectT(); // 0045E644
    virtual void startWait(); // 0045DBB0 v24
    virtual void updateWait(); // 0045D9A8 v28
    void enterWait(); // 0045E288
    void placeNextAttention(); // 0045E340
    void executeWait(); // 0045E640
    void showFile(u8 file); // 0045E4B4
    void hideFile(); // 0045E5CC
    void enterChangeStart(); // 0045E49C
    void executeChangeStart(); // 0045E308
    void enterChangeEnd(); // 0045E3D8
    void executeChangeEnd(); // 0045E28C
    void enterOutWait(); // 0045E328
    void executeOutWait(); // 0045E284
    void enterIn(); // 0045DBFC
    void executeIn(); // 0045E5F0
    void enterInWait(); // 0045E2DC
    void executeInWait(); // 0045DBF8
    void enterOut(); // 0045E248
    void executeOut(); // 0045E618
    void enterScrollWait(); // 0045E438
    void executeScrollWait(); // 0045E2E8
    void enterScroll(); // 0045E2E0
    void executeScroll(); // 0045DC34
    void enterScrollOut(); // 0045E408
    void executeScrollOut(); // 0045E2B4
    void enterScrollNone(); // 0045E424
    void executeScrollNone(); // 0045E2E4
    void updateFile(); // 0045DCB0

    StateMachine<FileSelectT> mStateMachine; // 74
    StateMachine<FileSelectT> mInOutStateMachine; // 98
    StateMachine<FileSelectT> mTelopStateMachine; // BC
    LayoutAnim mInOutAnim; // E0
    LayoutAnim mSwordAnim; // EC
    LayoutAnim mClothesAnim; // F8
    LayoutAnim mShieldAnim; // 104
    LayoutAnim mChangeAnim; // 110
    LayoutAnim mSavePointAnim; // 11C
    LayoutAnim mAttentionAnim; // 128
    LayoutAnim mAttentionTextAnim; // 134
    MessageWriter* mWriter; // 140
    GameTextBox* mFileNumberText; // 144
    GameTextBox* mRupeeText; // 148
    GameTextBox* mSavePlaceText; // 14C
    nw::lyt::Pane* mAttentionTextPane; // 150
    GameTextBox* mAttentionText; // 154
    nw::lyt::Pane* mNextAttentionText; // 158
    nw::lyt::Pane* mNextAttentionIcon; // 15C
    f32 mScroll; // 160
    f32 mAttentionWidth; // 164
    u8 mFile; // 168
    u8 unk169[0x3];
};
