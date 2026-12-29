#include "Menu/ShadowLinkItemButtonCreate.hpp"

#include "Layout/ItemIconTypes.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/Applet.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ShadowLinkItemButton.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "Types.hpp"

void ShadowLinkItemButton::create(AnimLayout* parent, const sead::SafeString& name, bool isShoulderButton, u8 priority)
{
    if (mLayout != NULL) return;
    AnimLayout* layout = new AnimLayout();
    layout->createPart(parent, name);
    mLayout = layout;
    mFlags |= 0x10;
    s32 animNum = isShoulderButton ? 4 : 7;
    layout->createTracks(animNum);
    for (s32 i = 0; i < animNum; i++) layout->addTrack(i, sItemSlotAnimNames[i], NULL);
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 0;
    mLoopAnim.mMode = 0;
    if (!isShoulderButton) mItemIcon = new ItemIcon(layout, "L_Item_00");
    mIsItemChangeable = !isShoulderButton;
    mTouchArea = new TouchArea();
    mTouchArea->connect(this, NULL);
    mTouchArea->mPriority = priority;
    mTouchArea->mFlags &= ~1;
    mTouchArea->mButtons = 1;
}
