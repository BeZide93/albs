#include "Layout/DemoAButton.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_006F2D50;

void DemoAButton::updateWait()
{
    u8 padIndex = mPadIndex;
    if ((s32)(sPadMgr->mPads[padIndex].mBase.mPadTrig & 1) == 0) return;
    requestOut();
}

void DemoAButton::startWait()
{
    LayoutWidget::startWait();
    mWaitAnim.play(1.0f);
}

DemoAButton::DemoAButton()
    : LayoutWindow(0)
{
    MessageInfo message;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    ((void (*)(s32, s32, s32))data_006F2D50)((s32)this, (s32)&sDemoAButtonLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Wait", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 2;
    mWaitAnim.mMode = 0;
    nw::lyt::Pane* pane = layout->findPane(sDemoAButtonActionPaneName);
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        while ((u32)runtimeTypeInfo != (u32)(s32)&sGameTextBoxTypeInfo) {
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
            if (runtimeTypeInfo == 0) return;
        }
        if (pane) {
            message.mFile = NULL;
            message.mText = NULL;
            message.mSize = 0;
            message.mIndex = -1;
            if (sMessageMgr->getMessage(&message, "Action", "cmn_action_leave")) {
                sead::WFixedSafeString<32> text;
                s32 length = message.copyText(&text);
                const char16* string = text.cstr();
                vcall<void>(pane, 0x60, (s32)string, 0, (u16)length);
            }
        }
    }
}
