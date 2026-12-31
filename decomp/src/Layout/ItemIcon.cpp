#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/DisposerBase.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void LayoutMgr::removeDirtyLayout(AnimLayout* layout, s32 isOverlay)
{
    s32 oddNum;
    s32 i;
    s32 v5;
    sead::PtrArrayImpl* arrays = &mDirtyLayouts;
    s32 array = (s32)((u8*)arrays + safeIndex(isOverlay, 2) * 652);
    s32 num = field<s32>(array, 0x0);
    if (num <= 0) {
        oddNum = 0;
    } else {
        oddNum = num & 1;
        i = 0;
        if (oddNum > 0) {
            s32 v4 = field<s32>(array, 0x8);
            do {
                if ((u32)field<s32>(v4, i * 4) == (u32)(s32)layout) goto L26;
                i++;
            } while (oddNum > i);
        }
    }
    i = oddNum;
    if (oddNum >= num) return;
    v5 = field<s32>(array, 0x8);
    for (;;) {
        if ((u32)field<s32>(v5, i * 4) == (u32)(s32)layout) goto L26;
        if ((u32)field<s32>(v5, i * 4 + 0x4) == (u32)(s32)layout) break;
        i += 2;
        if (num <= i) return;
    }
    i++;
L26:;
    if (i >= 0) {
        if ((u32)isOverlay < 2) arrays = (sead::PtrArrayImpl*)((u8*)arrays + isOverlay * 652);
        arrays->erase(i, 1);
    }
}

void ItemIcon::create(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* p2;
    if (!LayoutWidget::mLayout) {
        p2 = new AnimLayout();
        (p2)->createPart(parent, name);
        LayoutWidget::mLayout = p2;
        LayoutWidget::mFlags |= 16;
        (p2)->createTracks(2);
        (p2)->addTrack(0, "OnOff", NULL);
        (p2)->addTrack(1, "Item", NULL);
        mOnOffAnim.mLayout = p2;
        mOnOffAnim.mIndex = 0;
        mOnOffAnim.mMode = 0;
        mItemAnim.mLayout = p2;
        mItemAnim.mIndex = 1;
        mItemAnim.mMode = 5;
        s32 v9 = field<s32>(p2, 0xC);
        if ((u32)field<s32>(p2, 0x8) > 1) v9 += 0x38;
        field<u8>(v9, 0x28) = 1;
        mItemPane = (p2)->findPane("Item_00");
        field<u8>(p2, 0x70) |= 8;
    }
}

ItemIcon::ItemIcon(AnimLayout* a1, const sead::SafeString& a2)
    : DisposerBase(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mItemAnim.mMode = 0;
    mItemAnim.mIndex = -1;
    mItemAnim.mFrame = 0.0f;
    mItemAnim.mLayout = NULL;
    mOnOffAnim.mMode = 0;
    mOnOffAnim.mIndex = -1;
    mOnOffAnim.mFrame = 0.0f;
    mOnOffAnim.mLayout = NULL;
    mItemPane = NULL;
    mItemFrame = -1;
    create(a1, a2);
}

ItemIcon::ItemIcon()
    : DisposerBase(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mItemAnim.mMode = 0;
    mItemAnim.mIndex = -1;
    mItemAnim.mFrame = 0.0f;
    mItemAnim.mLayout = NULL;
    mOnOffAnim.mMode = 0;
    mOnOffAnim.mIndex = -1;
    mOnOffAnim.mFrame = 0.0f;
    mOnOffAnim.mLayout = NULL;
    mItemPane = NULL;
    mItemFrame = -1;
}

ItemIcon::~ItemIcon()
{
    LayoutWindow* p = LayoutWidget::mWindow;
    s32 v = 0;
    if (p && (p->mDrawLayer & 0x18) != 0) v = 1;
    sLayoutMgr->removeDirtyLayout(LayoutWidget::mLayout, v);
}
