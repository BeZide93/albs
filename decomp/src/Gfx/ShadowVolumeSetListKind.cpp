#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void ShadowVolume::setListKind(s8 kind)
{
    s8 listKind = mListKind;
    if (listKind != kind) {
        ShadowMgr* sShadowMgr2 = sShadowMgr;
        sead::OffsetListHead* offsetListHead = &sShadowMgr2->mVolumeLists[safeIndex(listKind, 2)];
        ((sead::ListNode*)((u8*)this + offsetListHead->mOffset))->erase();
        offsetListHead->mCount--;
        sead::OffsetListHead* offsetListHead2 = &sShadowMgr2->mVolumeLists[safeIndex(kind, 2)];
        mListKind = kind;
        offsetListHead2->mStartEnd.insertFront((sead::ListNode*)((u8*)this + offsetListHead2->mOffset));
        offsetListHead2->mCount++;
    }
}
