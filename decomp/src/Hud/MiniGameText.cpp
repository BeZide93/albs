#include "Hud/MiniGameTextParts.hpp"

#include "Hud/MiniGameText.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Types.hpp"

extern s32 data_006F1B2C;

void MiniGameText::updateWait()
{
    requestOut();
}

// Start, time up, finish, start of the battle for points, or a miss in the game with the cuccos.
void MiniGameText::show(s32 kind)
{
    if ((u8)mState != 0 || (u8)mNextState != 0) return;
    AnimLayout* layout = mLayout;
    for (s32 i = 0; i != 5; i++) {
        nw::lyt::Pane* textPane = mTextPanes[i];
        if (textPane) {
            u8 flags = textPane->mFlags;
            s32 isShown = i == kind ? 1 : 0;
            s32 wasShown = flags & 1;
            if (wasShown != 0) wasShown = 1;
            if (wasShown != isShown) {
                textPane->mFlags = flags & 0xFE | isShown;
                if (isShown != 0) layout->mFlags |= 2;
            }
        }
    }
    mNextState = 1;
}

MiniGameText::MiniGameText()
    : LayoutWindow(0)
{
    ((void (*)(s32, s32, s32))data_006F1B2C)((s32)this, (s32)&sMiniGameTextLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    s32 i = 0;
    mInLayout = layout;
    mInAnim = i;
    mInMode = i;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    do {
        mTextPanes[i] = layout->findPane(sMGCommonTextPaneNames[i]);
        nw::lyt::Pane* textPane = mTextPanes[i];
        if (textPane) {
            u8 flags = textPane->mFlags;
            if ((flags & 1) != 0) textPane->mFlags = flags & 0xFE;
        }
        i++;
    } while (i != 5);
    addToDrawList(2);
}
