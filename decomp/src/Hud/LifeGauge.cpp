#include "Hud/LifeGaugeParts.hpp"

#include "Hud/CurrentHeartIcon.hpp"
#include "Hud/HeartEffect.hpp"
#include "Hud/HeartIcon.hpp"
#include "Hud/LifeGauge.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/PaneBatch.hpp"
#include "Layout/PartsPane.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006F7F30[];

void LifeGauge::startIn()
{
    bool v = needsReset();
    if (v) reset();
    initPosition();
    u8 gaugeFlags = mGaugeFlags;
    mGaugeFlags = mLifeMax > 0x28 ? gaugeFlags | 1 : gaugeFlags & ~1;
    void** ptrs = mHearts.mPtrs;
    s32 restLife = mLifeMax;
    void** end = &ptrs[mHearts.mPtrNum];
    while (ptrs != end) {
        field<u8>(*ptrs, 0xE) = 1;
        s32 heartLayout = field<s32>(*ptrs, 0x1C);
        if (restLife <= 4) {
            if (heartLayout != 0) {
                s32 rootPane = field<s32>(field<s32>(heartLayout, 0x0), 0x10);
                if (rootPane != 0) {
                    u8 paneFlags = field<u8>(rootPane, 0x44);
                    if ((paneFlags & 1) != 0) field<u8>(rootPane, 0x44) = paneFlags & 0xFE;
                }
            }
        } else if (heartLayout != 0) {
            s32 rootPane2 = field<s32>(field<s32>(heartLayout, 0x0), 0x10);
            if (rootPane2 != 0) {
                u8 paneFlags2 = field<u8>(rootPane2, 0x44);
                if ((paneFlags2 & 1) == 0) {
                    field<u8>(rootPane2, 0x44) = paneFlags2 & 0xFE | 1;
                    field<u8>(heartLayout, 0x70) |= 2;
                }
            }
        }
        ptrs = &ptrs[1];
        restLife -= 4;
    }
    mGaugeFlags &= ~2;
    mCurrentHeart->mNextState = 1;
    mCurrentHeart->skipIn();
}

void PaneBatch::addMember(nw::lyt::Pane* pane)
{
    nw::lyt::Pane* member = pane;
    if (member) {
        s32 typeInfo = member->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sPartsPaneTypeInfo) goto L10;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    member = NULL;
L10:;
    if (field<u8>(member, 0xC0) == 0 || (u32)field<s32>(member, 0xB0) != (u32)(s32)this) {
        field<s32>(member, 0xB0) = (s32)this;
        field<u8>(member, 0xC0) = 1;
        field<u8>(member, 0xC1) = 0;
        s32 ptrNum = mMembers.mPtrNum;
        if (mMembers.mPtrNumMax > ptrNum) {
            mMembers.ptrs()[ptrNum] = member;
            mMembers.mPtrNum++;
        }
    }
}

void PaneBatch::clear()
{
    PartsPane* leader = mLeader;
    if (leader) {
        leader->mBatch = NULL;
        leader->mIsBatchLeader = false;
        mLeader = NULL;
    }
    s32 i = 0;
    if (mMembers.mPtrNum > 0) {
        do {
            nw::lyt::Pane* member = mMembers.at(i);
            i++;
            field<s32>(member, 0xB0) = 0;
            field<u8>(member, 0xC0) = 0;
        } while (mMembers.mPtrNum > i);
    }
    mMembers.mPtrNum = 0;
}

void PaneBatch::setLeader(nw::lyt::Pane* pane)
{
    nw::lyt::Pane* leader = pane;
    if (leader) {
        s32 typeInfo = leader->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sPartsPaneTypeInfo) goto L10;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    leader = NULL;
L10:;
    mLeader = (PartsPane*)leader;
    field<s32>(leader, 0xB0) = (s32)this;
    field<u8>(leader, 0xC1) = 1;
    field<u8>(leader, 0xC0) = 0;
}

PaneBatch::PaneBatch(s32 num)
{
    mLeader = NULL;
    mMembers.mPtrNum = 0;
    mMembers.mPtrNumMax = 0;
    mMembers.ptrs() = NULL;
    mOffsetNum = 0;
    mOffsetNumMax = 0;
    mOffsets = NULL;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mMembers, num, NULL, 4);
    if (num > 0) {
        void* offsets = operator new[](num * 0xC, NULL, 4);
        if (offsets) {
            mOffsets = (sead::Vector3f*)offsets;
            mOffsetNumMax = num;
            mOffsetNum = 0;
        }
    }
}

void PartsPane::createVisibleBuffer()
{
    s32 paneNum;
    s32 nextPane;
    s32 v3;
    s32 v4;
    paneNum = 1;
    if ((s32)mChildren.mCount != 0) {
        s32 pane = (s32)((u8*)mChildren.mNode.mNext + -0x4);
        if (pane != 0) {
            for (;;) {
                paneNum++;
                if (field<s32>(pane, 0x10) != 0) {
                    nextPane = field<s32>(pane, 0x14) - 4;
                    if (nextPane != 0) goto L15;
                }
                v3 = field<s32>(pane, 0xC) + 0x14;
                v4 = field<s32>(pane == 0 ? v3 : pane + 4, 0x0);
                if (v4 != v3) {
                    nextPane = v4 - 4;
                    if (nextPane != 0) goto L15;
                }
                for (;;) {
                    pane = field<s32>(pane, 0xC);
                    if ((u32)pane == (u32)(s32)this) break;
                    s32 v6 = field<s32>(pane, 0xC) + 0x14;
                    s32 v7 = field<s32>(pane == 0 ? v6 : pane + 4, 0x0);
                    if (v7 != v6) {
                        nextPane = v7 - 4;
                        if (nextPane != 0) goto L15;
                    }
                }
                if (paneNum == 0) return;
                goto L30;
            L15:;
                pane = nextPane;
            }
            if (paneNum == 0) return;
        }
    }
L30:;
    s32 visibleNum = paneNum;
    if (visibleNum > 0) {
        void* visibles = operator new[](visibleNum, NULL, 4);
        if (visibles) {
            mVisibleNum = 0;
            mVisibleNumMax = visibleNum;
            mVisibles = (bool*)visibles;
        }
    }
}

// Lets the current heart appear in its new place as soon as it has shrunk in the old one.
void LifeGauge::updateMove()
{
    f32 x;
    s32 y;
    bool isAnimDone = mCurrentHeart->mActiveAnim.isDone();
    if (isAnimDone) {
        s32 currentIndex = mCurrentIndex;
        s32 nextIndex = mNextIndex;
        if (nextIndex <= currentIndex) {
            if (nextIndex < currentIndex) {
                if (nextIndex >= 0) {
                    void* heart = (u32)mHearts.mPtrNum > (u32)nextIndex ? mHearts.mPtrs[nextIndex] : NULL;
                    sead::Vector3f* heartPosition = &mHeartPositions[safeIndex(currentIndex, 0x14)];
                    s32 x3 = bits(heartPosition->x);
                    y = bits(heartPosition->y);
                    s32 heartPane = field<s32>(field<s32>(field<s32>(heart, 0x1C), 0x0), 0x10);
                    field<s32>(heartPane, 0x24) = bits(heartPosition->z);
                    field<s32>(heartPane, 0x1C) = x3;
                    field<s32>(heartPane, 0x20) = y;
                    field<u8>(heartPane, 0x44) = field<u8>(heartPane, 0x44) & 0xEF | 16;
                    s32 heartLayout = field<s32>(heart, 0x1C);
                    field<u8>(heartLayout, 0x70) |= 2;
                    s32 nextIndex2 = mNextIndex;
                    void* nextHeart = (u32)mHearts.mPtrNum > (u32)nextIndex2 ? mHearts.mPtrs[nextIndex2] : NULL;
                    field<u8>(nextHeart, 0x30) = 0;
                    ((LayoutAnim*)((u8*)nextHeart + 0x24))->setFrame(0.0f);
                    s32 nextIndex3 = mNextIndex;
                    ((u32)mHearts.mPtrNum > (u32)nextIndex3 ? (HeartIcon*)mHearts.mPtrs[nextIndex3] : NULL)->setVisible(true);
                    s32 nextIndex4 = mNextIndex;
                    nw::lyt::Pane* rootPane = mCurrentHeart->mLayout->mLayout->mRootPane;
                    rootPane->mTranslate = mHeartPositions[safeIndex(nextIndex4, 0x14)];
                    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
                    mCurrentHeart->setLife(4, false, false);
                    mCurrentHeart->setActive(true, mAnimRate);
                    mCurrentIndex = mNextIndex;
                } else {
                    s32 life = getLife();
                    if (life == 0) return;
                    mCurrentHeart->setActive(true, mAnimRate);
                    mNextIndex = 0;
                }
            }
        } else {
            void* fullHeart = (u32)mHearts.mPtrNum > (u32)currentIndex ? mHearts.mPtrs[currentIndex] : NULL;
            sead::Vector3f* fullPosition = &mHeartPositions[safeIndex(currentIndex, 0x14)];
            s32 x20 = bits(fullPosition->x);
            s32 y2 = bits(fullPosition->y);
            s32 fullPane = field<s32>(field<s32>(field<s32>(fullHeart, 0x1C), 0x0), 0x10);
            field<s32>(fullPane, 0x24) = bits(fullPosition->z);
            field<s32>(fullPane, 0x1C) = x20;
            field<s32>(fullPane, 0x20) = y2;
            field<u8>(fullPane, 0x44) = field<u8>(fullPane, 0x44) & 0xEF | 16;
            s32 fullLayout = field<s32>(fullHeart, 0x1C);
            field<u8>(fullLayout, 0x70) |= 2;
            s32 currentIndex2 = mCurrentIndex;
            void* fullHeart2 = (u32)mHearts.mPtrNum > (u32)currentIndex2 ? mHearts.mPtrs[currentIndex2] : NULL;
            field<u8>(fullHeart2, 0x30) = 1;
            ((LayoutAnim*)((u8*)fullHeart2 + 0x24))->setFrame(1.0f);
            s32 currentIndex3 = mCurrentIndex;
            ((u32)mHearts.mPtrNum > (u32)currentIndex3 ? (HeartIcon*)mHearts.mPtrs[currentIndex3] : NULL)->setVisible(true);
            s32 nextIndex5 = mNextIndex;
            nw::lyt::Pane* rootPane2 = mCurrentHeart->mLayout->mLayout->mRootPane;
            rootPane2->mTranslate = mHeartPositions[safeIndex(nextIndex5, 0x14)];
            rootPane2->mFlags = rootPane2->mFlags & 0xEF | 16;
            s32 nextIndex6 = mNextIndex;
            mCurrentIndex = nextIndex6;
            s32 lifeMax = mLifeMax;
            if (nextIndex6 < (s32)((s32)(lifeMax + ((u32)(lifeMax >> 0x1F) >> 0x1E)) >> 2)) {
                mCurrentHeart->setLife(0, false, false);
                mCurrentHeart->setActive(true, mAnimRate);
                s32 lifeMax2 = getLifeMax();
                if (mLifeMax >= lifeMax2) goto LD2;
            } else {
                CurrentHeartIcon* currentHeart = mCurrentHeart;
                currentHeart->onHidden();
                currentHeart->mNextState = 0;
                currentHeart->mState = 0;
                mCurrentHeart->setLife(4, true, true);
                mCurrentHeart->mNextState = 1;
                mLife += 4;
                mLifeMax += 4;
            }
            startHeartEffect(mCurrentIndex);
        }
    LD2:;
        mGaugeFlags &= ~2;
    }
}

void LifeGauge::updateLife()
{
    s32 newLife;
    if ((u32)mCurrentIndex < 0x14) {
        CurrentHeartIcon* currentHeart = mCurrentHeart;
        if ((u8)currentHeart->mState == 3 && (u8)currentHeart->mNextState == 3 && (u8)currentHeart->mStateMachine.mState == 0) {
            s32 life_ = getLife();
            s32 lifeMax = getLifeMax();
            s32 shownLifeMax = mLifeMax;
            if (shownLifeMax < lifeMax) {
                life_ = lifeMax;
            } else if (shownLifeMax > lifeMax) {
                reset();
                return;
            }
            s32 shownLife = mLife;
            s32 targetLife = life_;
            if (shownLife != targetLife) {
                if (shownLife >= targetLife) {
                    CurrentHeartIcon* currentHeart2 = mCurrentHeart;
                    if (currentHeart2->mLife == 0) {
                        moveCurrentHeart(mCurrentIndex - 1);
                        return;
                    }
                    currentHeart2->mLifeAnimRate = 1.0f;
                    currentHeart2->setActive(true, 1.0f);
                    currentHeart2->mStateMachine.change(CurrentHeartIcon::cState_Down);
                    newLife = mLife - 1;
                } else {
                    if (shownLife + 4 < life_) mAnimRate = 2.0f;
                    CurrentHeartIcon* currentHeart3 = mCurrentHeart;
                    if (currentHeart3->mLife >= 4) {
                        u8 gaugeFlags = mGaugeFlags;
                        if ((gaugeFlags & 1) != 0 || mCurrentIndex != 9 || !mPositionAnim.mLayout || mPositionAnim.mIndex < 0) {
                            moveCurrentHeart(mCurrentIndex + 1);
                            return;
                        }
                        mGaugeFlags = gaugeFlags | 1;
                        mPositionAnim.play(1.0f);
                        return;
                    }
                    currentHeart3->mLifeAnimRate = mAnimRate;
                    currentHeart3->setActive(true, 1.0f);
                    currentHeart3->mStateMachine.change(CurrentHeartIcon::cState_Up);
                    newLife = mLife + 1;
                }
                mLife = newLife;
                return;
            }
            if (mCurrentHeart->mLife == 0) moveCurrentHeart(mCurrentIndex - 1);
            mAnimRate = 1.0f;
        }
    }
}

void LifeGauge::startHeartEffect(s32 index)
{
    s32 i;
    HeartEffect* effects = mEffects;
    if (effects) {
        for (i = 0; i != 3; i++) {
            bool v = effects[i].mAnim.isPlaying();
            if (!v) break;
        }
        if (i != 3) {
            HeartEffect* heartEffect = &effects[i];
            AnimLayout* layout = heartEffect->mLayout;
            if (layout) {
                nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
                rootPane->mTranslate = mHeartPositions[safeIndex(index, 0x14)];
                rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
                AnimLayout* layout2 = heartEffect->mLayout;
                nw::lyt::Pane* rootPane2 = layout2->mLayout->mRootPane;
                if (rootPane2) {
                    u8 flags = rootPane2->mFlags;
                    if ((flags & 1) == 0) {
                        rootPane2->mFlags = flags & 0xFE | 1;
                        layout2->mFlags |= 2;
                    }
                }
            }
            effects[i].mAnim.play(1.0f);
        }
    }
}

void LifeGauge::updateLayout()
{
    if (!isActive()) return;
    void** ptrs = mHearts.mPtrs;
    void** end = &ptrs[mHearts.mPtrNum];
    while (ptrs != end) {
        void* heart = *ptrs;
        vcall<void>(heart, 0x8);
        ptrs = &ptrs[1];
    }
    CurrentHeartIcon* currentHeart = mCurrentHeart;
    currentHeart->updateLayout();
}

void LifeGauge::updateWait()
{
    if (mPositionAnim.getRate() == 0.0f) {
        if ((mGaugeFlags & 2) != 0) goto L10;
    } else {
        if (mPositionAnim.isPlaying()) return;
        if ((mGaugeFlags & 2) != 0) goto L10;
    }
    updateLife();
    return;
L10:;
    updateMove();
}

void LifeGauge::reset()
{
    LayoutAnim* lifeAnim;
    mCurrentIndex = 0;
    mLifeMax = getLifeMax();
    s32 life = getLife();
    s32 restLifeMax = mLifeMax;
    if (life >= restLifeMax) life = restLifeMax;
    mLife = life;
    void** ptrs = mHearts.mPtrs;
    s32 restLife = life;
    s32 i = 0;
    do {
        if (restLifeMax > 0) {
            if ((u32)(restLife - 1) <= 3 || (mLife | i) == 0) {
                s32 v2 = restLife;
                CurrentHeartIcon* currentHeart = mCurrentHeart;
                if ((u32)restLife > 4) v2 = 4;
                s32 heartLife = (u8)v2;
                currentHeart->mStateMachine.change(CurrentHeartIcon::cState_Wait);
                currentHeart->mHeartFlags = (currentHeart->mHeartFlags | 1) & ~2;
                currentHeart->mLifeAnim.stop();
                AnimLayout* layout = currentHeart->mLayout;
                if ((u32)heartLife >= 4) {
                    currentHeart->mLifeAnim.mLayout = layout;
                    currentHeart->mLifeAnim.mIndex = 7;
                    lifeAnim = &currentHeart->mLifeAnim;
                    currentHeart->mLifeAnim.mMode = 0;
                } else {
                    currentHeart->mLifeAnim.mLayout = layout;
                    currentHeart->mLifeAnim.mIndex = heartLife << 1;
                    lifeAnim = &currentHeart->mLifeAnim;
                    currentHeart->mLifeAnim.mMode = 2;
                }
                lifeAnim->play(0.0f);
                currentHeart->mLife = heartLife;
                mCurrentIndex = i;
                nw::lyt::Pane* rootPane = mCurrentHeart->mLayout->mLayout->mRootPane;
                rootPane->mTranslate = mHeartPositions[safeIndex(i, 0x14)];
                rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
            } else {
                void* heart = *ptrs;
                s32 isFull = restLife <= 0 ? 0 : 1;
                field<u8>(heart, 0x30) = isFull;
                ((LayoutAnim*)((u8*)heart + 0x24))->setFrame(isFull != 0 ? 1.0f : 0.0f);
                void* heart2 = *ptrs;
                ptrs = &ptrs[1];
                s32 heartPane = field<s32>(field<s32>(field<s32>(heart2, 0x1C), 0x0), 0x10);
                copy<3>((void*)(heartPane + 0x1C), &mHeartPositions[safeIndex(i, 0x14)]);
                field<u8>(heartPane, 0x44) = field<u8>(heartPane, 0x44) & 0xEF | 16;
                s32 heartLayout = field<s32>(heart2, 0x1C);
                field<u8>(heartLayout, 0x70) |= 2;
            }
        }
        i++;
        restLife -= 4;
        restLifeMax -= 4;
    } while (i < 0x14);
}

void LifeGauge::moveCurrentHeart(s32 index)
{
    s32 currentIndex = mCurrentIndex;
    mNextIndex = index;
    if (currentIndex == index) return;
    mGaugeFlags |= 2;
    mCurrentHeart->setActive(false, mAnimRate);
}

void LifeGauge::startOut()
{
    void** ptrs = mHearts.mPtrs;
    void** end = &ptrs[mHearts.mPtrNum];
    while (ptrs != end) {
        void* heart = *ptrs;
        s8 state = field<s8>(heart, 0xD);
        if (state == 1 || (state == 3 && field<u8>(heart, 0xE) == 3)) ((LayoutWidget*)heart)->requestOut();
        ptrs = &ptrs[1];
    }
    mCurrentHeart->requestOut();
}

void LifeGauge::initPosition()
{
    if (!mPositionAnim.mLayout || mPositionAnim.mIndex < 0) return;
    if (mLifeMax <= 0x28) {
        mPositionAnim.showFirstFrame();
        return;
    }
    mPositionAnim.showLastFrame();
}

void LifeGauge::update()
{
    PaneBatch* batch;
    nw::lyt::Pane* leader;
    CurrentHeartIcon* currentHeart = mCurrentHeart;
    if (currentHeart->isActive()) currentHeart->update();
    Widget::update();
    s32 fullLeader = 0;
    s32 emptyLeader = fullLeader;
    mFullBatch->clear();
    mEmptyBatch->clear();
    void** ptrs = mHearts.mPtrs;
    void** end = &ptrs[mHearts.mPtrNum];
    while (ptrs != end) {
        void* heart = *ptrs;
        if (((Widget*)heart)->isActive()) vcall<void>(heart, 0xC);
        void* heart2 = *ptrs;
        if (field<u8>(heart2, 0xD) != 0 || field<u8>(heart2, 0xE) != 0) {
            s32 heartLayout = field<s32>(heart2, 0x1C);
            if (heartLayout != 0) {
                s32 rootPane = field<s32>(field<s32>(heartLayout, 0x0), 0x10);
                if (rootPane != 0 && (field<u8>(rootPane, 0x44) & 1) != 0) {
                    nw::lyt::Pane* member = (nw::lyt::Pane*)field<u8>(heart2, 0x30);
                    if (!member) {
                        s32 v15 = emptyLeader;
                        if (v15 == 0) {
                            emptyLeader = field<s32>(heart2, 0x20);
                        } else {
                            member = (nw::lyt::Pane*)field<s32>(heart2, 0x20);
                        }
                        batch = mEmptyBatch;
                        if (v15 != 0) goto L3B;
                        leader = (nw::lyt::Pane*)emptyLeader;
                    } else {
                        s32 v16 = fullLeader;
                        if (v16 == 0) {
                            fullLeader = field<s32>(heart2, 0x20);
                        } else {
                            member = (nw::lyt::Pane*)field<s32>(heart2, 0x20);
                        }
                        batch = mFullBatch;
                        if (v16 != 0) goto L3B;
                        leader = (nw::lyt::Pane*)fullLeader;
                    }
                    batch->setLeader(leader);
                    goto L3C;
                L3B:;
                    batch->addMember(member);
                }
            }
        }
    L3C:;
        ptrs = &ptrs[1];
    }
}

void LifeGauge::onHidden()
{
    reset();
    void** ptrs = mHearts.mPtrs;
    void** end = &ptrs[mHearts.mPtrNum];
    while (ptrs != end) {
        void* heart = *ptrs;
        vcall<void>(heart, 0x8);
        void* heart2 = *ptrs;
        vcall<void>(heart2, 0x34);
        ptrs = &ptrs[1];
        field<u8>(heart2, 0xE) = 0;
        field<u8>(heart2, 0xD) = 0;
    }
    CurrentHeartIcon* currentHeart = mCurrentHeart;
    currentHeart->updateLayout();
    CurrentHeartIcon* currentHeart2 = mCurrentHeart;
    currentHeart2->onHidden();
    currentHeart2->mNextState = 0;
    currentHeart2->mState = 0;
}

LifeGauge::LifeGauge(AnimLayout* layout, sead::FixedSafeString<32>* names)
{
    s32 b40[5];
    f32 x;
    AnimLayout* heartLayout;
    void* fullBatch;
    CurrentHeartIcon* currentHeart;
    void* heart;
    s32 i = 0;
    mHearts.mPtrNum = i;
    mHearts.mPtrNumMax = i;
    mHearts.mPtrs = (void**)i;
    mHearts.setBuffer(0x13, (void*)mHeartBuffer);
    mCurrentHeart = (CurrentHeartIcon*)i;
    mCurrentIndex = i;
    mNextIndex = i;
    void* fullBatchMemory = operator new(0x1C);
    if (fullBatchMemory) {
        new (fullBatchMemory) PaneBatch(0x14);
        fullBatch = fullBatchMemory;
    } else {
        fullBatch = NULL;
    }
    mFullBatch = (PaneBatch*)fullBatch;
    void* emptyBatch = operator new(0x1C);
    if (emptyBatch) new (emptyBatch) PaneBatch(0x14);
    mEmptyBatch = (PaneBatch*)emptyBatch;
    mEffects = (HeartEffect*)i;
    mPositionAnim.mMode = i;
    mPositionAnim.mIndex = -1;
    mPositionAnim.mFrame = 0.0f;
    mPositionAnim.mLayout = (AnimLayout*)i;
    mLifeMax = i;
    mLife = i;
    mAnimRate = 1.0f;
    mGaugeFlags = i;
    field<s32>(b40, 0x8) = (s32)data_006F7F30;
    s32 v4 = i;
    do {
        if (mHearts.mPtrNum < mHearts.mPtrNumMax) {
            void* heartMemory = operator new(0x34);
            if (!heartMemory) {
                heart = NULL;
            } else {
                field<s32>(b40, 0x10) = (s32)&names[i];
                new (heartMemory) LayoutWidget();
                heart = heartMemory;
                field<s32>(heartMemory, 0x0) = field<s32>(b40, 0x8);
                field<s32>(heartMemory, 0x20) = v4;
                field<u16>(heartMemory, 0x24) = v4;
                field<u16>(heartMemory, 0x26) = -1;
                field<f32>(heartMemory, 0x28) = 0.0f;
                field<s32>(heartMemory, 0x2C) = v4;
                field<u8>(heart, 0x30) = v4;
                heartLayout = new AnimLayout();
                field<s32>(heart, 0x20) = (s32)(heartLayout)->createPart(layout, *(sead::SafeString*)field<s32>(b40, 0x10));
                field<s32>(heart, 0x1C) = (s32)heartLayout;
                field<s32>(heart, 0x18) |= 16;
                field<u8>(heartLayout, 0x70) |= 8;
                ((PartsPane*)field<s32>(heart, 0x20))->createVisibleBuffer();
                (heartLayout)->createTracks(1);
                (heartLayout)->addTrack(0, "State", NULL);
                field<s32>(heart, 0x2C) = (s32)heartLayout;
                field<u16>(heart, 0x26) = v4;
                field<u16>(heart, 0x24) = 5;
            }
            s32 ptrNum = mHearts.mPtrNum;
            if (ptrNum < mHearts.mPtrNumMax) {
                mHearts.mPtrs[ptrNum] = heart;
                mHearts.mPtrNum++;
            }
            sead::Vector3f* heartPosition = &mHeartPositions[safeIndex(i, 0x14)];
            s32 heartPane = field<s32>(field<s32>(field<s32>(heart, 0x1C), 0x0), 0x10);
            heartPosition->x = field<f32>(heartPane, 0x1C);
            heartPosition->y = field<f32>(heartPane, 0x20);
            heartPosition->z = field<f32>(heartPane, 0x24);
        } else {
            sead::FixedSafeString<32>* heartName = &names[i];
            currentHeart = new CurrentHeartIcon(layout, *heartName);
            mCurrentHeart = currentHeart;
            sead::Vector3f* currentPosition = &mHeartPositions[safeIndex(i, 0x14)];
            s32 currentPane = field<s32>(field<s32>(field<s32>(currentHeart, 0x1C), 0x0), 0x10);
            currentPosition->x = field<f32>(currentPane, 0x1C);
            currentPosition->y = field<f32>(currentPane, 0x20);
            currentPosition->z = field<f32>(currentPane, 0x24);
        }
        i++;
    } while (i != 0x14);
}

void CurrentHeartIcon::setLife(u8 life, bool isActive, bool playsSE)
{
    LayoutAnim* lifeAnim;
    mStateMachine.change(cState_Wait);
    u8 heartFlags = mHeartFlags;
    s32 newFlags = isActive ? heartFlags | 1 : heartFlags & ~1;
    mHeartFlags = newFlags;
    mHeartFlags = playsSE ? (u8)newFlags | 2 : (u8)newFlags & ~2;
    mLifeAnim.stop();
    AnimLayout* layout = mLayout;
    if (life >= 4) {
        mLifeAnim.mLayout = layout;
        mLifeAnim.mIndex = 7;
        lifeAnim = &mLifeAnim;
        mLifeAnim.mMode = 0;
    } else {
        mLifeAnim.mLayout = layout;
        mLifeAnim.mIndex = life << 1;
        lifeAnim = &mLifeAnim;
        mLifeAnim.mMode = 2;
    }
    lifeAnim->play(0.0f);
    mLife = life;
}

void HeartIcon::setVisible(bool isVisible)
{
    AnimLayout* layout = mLayout;
    if (layout) {
        nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
        if (rootPane) {
            u8 flags = rootPane->mFlags;
            s32 wasVisible = flags & 1;
            if (wasVisible != 0) wasVisible = 1;
            if (wasVisible != isVisible) {
                rootPane->mFlags = flags & 0xFE | isVisible;
                if (isVisible) layout->mFlags |= 2;
            }
        }
    }
}

bool LifeGauge::needsReset()
{
    return true;
}
