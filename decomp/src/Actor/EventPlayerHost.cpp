#include "Actor/EventPlayerHost.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AreaSwitchBase.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

void EventPlayerHost::playBreak()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sBreakActionName);
}

s32 EventPlayerHost::playValley()
{
    s32 v;
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sValleyActionName);
    return v;
}

s32 EventPlayerHost::sf58(s32 a1)
{
    field<u8>(this, 0x3E) = a1;
    return (s32)this;
}

s32 EventPlayerHost::playIceBreak()
{
    s32 v;
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sIceBreakActionName);
    return v;
}

void EventPlayerHost::playLavaFall()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sLavaFallActionName);
}

// The first flag of the actor's placement was set.
void EventPlayerHost::playOnSw0()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sOnSw0ActionName);
}

// The second flag of the actor's placement was set.
void EventPlayerHost::playOnSw1()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sOnSw1ActionName);
}

void EventPlayerHost::playWaterFall()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sWaterFallActionName);
}

// The first flag of the actor's placement was cleared.
void EventPlayerHost::playOffSw0()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sOffSw0ActionName);
}

// The second flag of the actor's placement was cleared.
void EventPlayerHost::playOffSw1()
{
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sOffSw1ActionName);
}

s32 EventPlayerHost::playHammerBreak()
{
    s32 v;
    ((EventPlayer*)((u8*)this + 0x4))->playNamed(sHammerBreakActionName);
    return v;
}

sead::Vector3f* EventPlayerHost::getScale()
{
    s32 v = field<s32>(this, 0x2C);
    if (v != 0) {
        field<s32>(v, 0x164) |= 0x40000000;
        v += 0x74;
    }
    return (sead::Vector3f*)v;
}

// Name of the event player's data; empty if there is none.
sead::SafeString* EventPlayerHost::getEventPlayerName()
{
    return &sEmptyString;
}

f32* EventPlayerHost::getJointMatrix(const char* name)
{
    s32 v2;
    s32 v = field<s32>(this, 0x2C);
    if (v != 0) {
        if (field<u8>(v, 0x16B) == 0) {
            v2 = v + 0x104;
        } else {
            s32 v3 = ((ActorModel*)field<s32>(this, 0x2C))->findJoint(name);
            if (v3 - 0xFF00 == 0xFF) return NULL;
            v2 = field<s32>(field<s32>(field<s32>(this, 0x2C), 0x24), 0x14) + v3 * 0x30;
        }
        return (f32*)v2;
    }
    return NULL;
}

f32* EventPlayerHost::getMatrix()
{
    s32 v = field<s32>(this, 0x2C);
    if (v != 0) v += 0xB0;
    return (f32*)v;
}

s32 MassBase::sf58(s32 a1)
{
    s32 ptrNum = mBlockEvents.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* p = (u32)ptrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL;
        vcall<void>(p, 0x58, a1);
        ptrNum = mBlockEvents.mPtrNum;
    }
    return ptrNum;
}

void func_0058F264()
{
}

void func_0058F268()
{
}

void func_0058F26C()
{
}

void func_0058F270()
{
}

sead::SafeString* Actor::getEventPlayerName()
{
    ActorProfile* profile = mProfile;
    return profile ? &profile->mName : &sEmptyString;
}

sead::SafeString* MassBase::getEventPlayerName()
{
    return &sEmptyString;
}

sead::SafeString* AreaSwitchBase::getEventPlayerName()
{
    return &sEmptyString;
}

sead::Vector3f* ObjEnemyFireBall::getScale()
{
    return &mScale;
}

f32* ObjEnemyFireBall::getMatrix()
{
    return (f32*)&mMatrix;
}
