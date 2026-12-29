#include "Menu/PauseButton.hpp"

#include "Layout/AutoScaleTextBox.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

PauseButton::PauseButton(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* layout;
    mSelectAnim.mMode = 0;
    mSelectAnim.mIndex = -1;
    mSelectAnim.mFrame = 0.0f;
    mSelectAnim.mLayout = NULL;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mTextPane = NULL;
    mIsSelected = false;
    mIsDecided = false;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(3);
    (layout)->addTrack(0, "OnOff", NULL);
    (layout)->addTrack(1, "Loop", NULL);
    (layout)->addTrack(2, "Decide", NULL);
    mSelectAnim.mLayout = layout;
    mSelectAnim.mIndex = 0;
    mSelectAnim.mMode = 0;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 2;
    mDecideAnim.mMode = 0;
    nw::lyt::Pane* textPane = (layout)->findPane("T_GmOvr_00");
    if (textPane) {
        s32 runtimeTypeInfo = textPane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L64;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    textPane = NULL;
L64:;
    mTextPane = (GameTextBox*)textPane;
}
