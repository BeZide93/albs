#include "Message/GetWindow.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageWindow.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sGetWindowLayoutNames[3];
extern const char* data_00713C64;

void GetWindow::startWait()
{
    MessageWindow::startWait();
    mLoopAnim.play(1.0f);
}

void GetWindow::startIn()
{
    MessageWindow::startIn();
    u16* flags = &sMenuMgr->mFlags;
    *flags |= 2;
}

void GetWindow::startOut()
{
    MessageWindow::startOut();
    mLoopAnim.stop();
}

void MessageWindow::setGetItemMessage(const sead::SafeString& label)
{
    MessageInfo message;
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    message.mIndex = -1;
    sMessageMgr->getMessage(&message, "EventItemGet", label);
    setMessage(&message);
}

// 0: at the bottom of the screen, 2: at the top.
void GetWindow::setPositionKind(u8 kind)
{
    nw::lyt::Pane* pane2;
    nw::lyt::Pane* pane = mLayout->findPane("N_Window_00");
    if (pane) {
        if (kind == 0) {
            pane2 = mLayout->findPane("N_PosB_00");
        } else {
            if (kind != 2) return;
            pane2 = mLayout->findPane("N_PosT_00");
        }
        if (pane2) {
            nw::lyt::Pane* parent = pane->mParent;
            if (parent) parent->removeChild(pane);
            pane2->appendChild(pane);
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
            mPositionKind = kind;
        }
    }
}

void GetWindow::onHidden()
{
    sMenuMgr->mFlags &= ~0x12;
    MessageWindow::onHidden();
}

GetWindow::GetWindow(s32 kind)
    : MessageWindow((u32)kind < 3 ? sGetWindowLayoutNames[kind] : data_00713C64, "T_ItemGetMessage_00", "L_ArrowIcon_00")
{
    nw::lyt::Pane* pane3;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Loop", NULL);
    layout->addTrack(2, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
    nw::lyt::Pane* pane = mLayout->findPane("N_Window_00");
    if (pane) {
        pane->mTranslate.y = 0.0f;
        pane->mFlags = pane->mFlags & 0xEF | 16;
    }
    u8 positionKind = mPositionKind;
    nw::lyt::Pane* pane2 = mLayout->findPane("N_Window_00");
    if (pane2) {
        if (positionKind == 0) {
            pane3 = mLayout->findPane("N_PosB_00");
        } else {
            if (positionKind != 2) goto L82;
            pane3 = mLayout->findPane("N_PosT_00");
        }
        if (pane3) {
            nw::lyt::Pane* parent = pane2->mParent;
            if (parent) parent->removeChild(pane2);
            pane3->appendChild(pane2);
            AnimLayout* layout2 = mLayout;
            layout2->mFlags |= 2;
            mPositionKind = positionKind;
        }
    }
L82:;
    mWritesAtOnce = true;
    mClosesAtEnd = true;
}
