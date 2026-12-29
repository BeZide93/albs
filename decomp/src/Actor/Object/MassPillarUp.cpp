#include "Actor/Object/MassPillarUp.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MojPillarUp.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

void func_001BCC50();

void MassPillarUp::calc()
{
    s32 param[177];
    s32 i = 0;
    MassPillarUpUnit* buffer = mUnits.mBuffer;
    s32 size = mUnits.mSize;
    if (mBlocks.mPtrNum > 0 && (mFlagNums[0] == 0 || !isFlagOn(0))) {
        s32 actorId = getActorId();
        f32 range = actorId == cActorId_MassPillarUpL ? 3.8f : 3.0f;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 playerX = playerPosition->x;
        f32 playerZ = playerPosition->z;
        s32 j = 0;
        while (i != size) {
            MassPillarUpUnit* unit = &buffer[i];
            if (unit->mIsUp != 1) {
                sead::Vector3f* blockPosition = &(mBlocks.at(j))->mPosition;
                f32 offsetX = blockPosition->x - playerX;
                f32 offsetZ = blockPosition->z - playerZ;
                if (__builtin_sqrtf(offsetX * offsetX + offsetZ * offsetZ) <= range) {
                    unit->mIsUp = true;
                    ((ActorParam*)param)->mAngleY = 0;
                    ((ActorParam*)param)->mAngleZ = 0;
                    ((ActorParam*)param)->mAngleX = 0;
                    ((ActorParam*)param)->mPlacementType = 0;
                    ((ActorParam*)param)->mParentId = 0;
                    field<s32>(((ActorParam*)param), 0x2C0) = 0;
                    ((ActorParam*)param)->reset();
                    s32 actorId2 = getActorId();
                    if (actorId2 != cActorId_MassPillarUpL) {
                        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MojPillarUp);
                    } else {
                        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MojPillarUpL);
                    }
                    MassPillarUpUnit* unit2 = &buffer[i];
                    ((ActorParam*)param)->mScale = unit2->mScale;
                    ((ActorParam*)param)->mPosition = unit2->mPosition;
                    ((ActorParam*)param)->mRoom = (u16)mRoom;
                    ((ActorParam*)param)->mArgs[0] = j;
                    ((ActorParam*)param)->mFlagKinds[0] = mFlagKinds[0];
                    ((ActorParam*)param)->mFlagNums[0] = mFlagNums[0];
                    ((ActorParam*)param)->mParentId = mId;
                    sActorMgr->spawn(((ActorParam*)param), 0);
                }
            }
            i++;
            j++;
        }
    }
}

MassPillarUp::MassPillarUp(ActorParam* param)
    : MassBase(param)
{
    f32 x;
    s32 i = 0;
    mUnits.mSize = i;
    mUnits.mBuffer = (MassPillarUpUnit*)i;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* unitsMemory = operator new[](ptrNum * 7 << 2, NULL, 4);
        if (unitsMemory) __aeabi_vec_ctor_nocookie_nodtor(unitsMemory, (void*)&func_001BCC50, 0x1C, ptrNum);
        if (ptrNum > 0 && unitsMemory) {
            mUnits.mBuffer = (MassPillarUpUnit*)unitsMemory;
            mUnits.mSize = ptrNum;
        }
        MassBlock** p3 = mBlocks.ptrs();
        MassPillarUpUnit* buffer = mUnits.mBuffer;
        MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
        while (p3 != blocksEnd) {
            sead::Vector3f* blockPosition = &(*p3)->mPosition;
            sead::Vector3f* unitPosition = &buffer[i].mPosition;
            MassPillarUpUnit* unit = &buffer[i];
            unitPosition->x = blockPosition->x;
            i++;
            unitPosition->y = blockPosition->y;
            unitPosition->z = blockPosition->z;
            MassBlock* block = *p3;
            p3 = &p3[1];
            unit->mScale = block->mScale;
        }
    }
}

MassPillarUp::~MassPillarUp()
{

}
