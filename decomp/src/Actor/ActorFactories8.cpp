#include "Actor/ActorFactories8.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBugBoy.hpp"
#include "Actor/Npc/NpcClimber.hpp"
#include "Actor/Npc/NpcDanpei.hpp"
#include "Actor/Npc/NpcKinSta.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Npc/NpcMobman.hpp"
#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/Npc/NpcPriest.hpp"
#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Actor/Object/MojSeesaw.hpp"
#include "Actor/Object/ObjIceRod.hpp"
#include "Actor/Object/ObjIcicle.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjMedusa.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionShape.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

extern u8 data_006EEAB0[];
extern u8 data_006EEB68[];
extern u8 data_006EF03C[];
extern u8 data_006EF0F4[];

ActorBase* createMojSeesaw(ActorParam* param)
{
    return new MojSeesaw(param);
}

NpcBugBoy* createNpcBugBoy(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcBugBoy(param, 4, &sNpcBugBoyAnimTable[0], -1);
        field<u8>(p, 0x911) = 3;
        ((NpcBase*)p)->setParam(&sNpcBugBoyParam);
    }
    return (NpcBugBoy*)p;
}

ActorBase* createNpcDanpei(ActorParam* param)
{
    return new NpcDanpei(param);
}

ActorBase* createNpcKinSta(ActorParam* param)
{
    return new NpcKinSta(param);
}

ActorBase* createNpcMedium(ActorParam* param)
{
    return new NpcMedium(param);
}

ActorBase* createNpcMobman(ActorParam* param)
{
    return new NpcMobman(param);
}

NpcPriest* createNpcPriest(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcStandard(param, 4, &sNpcPriestAnimTable[0], -1);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006EF03C;
        s16 arg = field<s16>(actor, 0x32);
        field<s32>(actor, 0x320) = (s32)data_006EF0F4;
        ((NpcBase*)actor)->setParam(&sNpcPriestParam);
        if (arg == 1) {
            field<u8>(actor, 0x853) = 3;
            field<u8>(actor, 0x855) = 3;
            field<s32>(actor, 0x8AC) |= 0x14;
            ((NpcBase*)actor)->NpcBase::playAnim(3, 0);
            ((Animator*)field<s32>(actor, 0x7AC))->update();
            ((Animator*)field<s32>(actor, 0x7AC))->apply((ActorModel*)field<s32>(actor, 0x7A0), 0);
            ((NpcBase*)actor)->setShapeRadius((CollisionShape*)field<s32>(actor, 0x788), 1.0f);
            field<f32>(field<s32>(actor, 0x7A0), 0x134) = 0.0f;
        }
        p = actor;
    }
    return (NpcPriest*)p;
}

ActorBase* createObjIceRod(ActorParam* param)
{
    return new ObjIceRod(param);
}

ActorBase* createObjIcicle(ActorParam* param)
{
    return new ObjIcicle(param);
}

ActorBase* createObjKinSta(ActorParam* param)
{
    return new ObjKinSta(param);
}

ActorBase* createObjMedusa(ActorParam* param)
{
    return new ObjMedusa(param);
}

ActorBase* createObjWinder(ActorParam* param)
{
    return new ObjWinder(param);
}

s32 compareWindowPriority(LayoutWindow* a, LayoutWindow* b)
{
    return b->mPriority - a->mPriority;
}

s32 compareWidgetPriority(LayoutWidget* a, LayoutWidget* b)
{
    return b->mPriority - a->mPriority;
}

void NpcClimber::executeEvent()
{
    u8 talkPhase = mTalkPhase;
    if (talkPhase == 0) {
        if ((mNpcFlags & 16) == 0 && mMoveState != cNpcMoveState_OnRail && mAnim != mNextAnim) {
            bool isTurned = chaseRate(&mAngle, mTargetAngle, mTalkTurnSpeedMin, mTalkTurnSpeedMax, 0.1f);
            if (isTurned) {
                mTalkPhase++;
                playAnim(mTalkAnim, -1);
            }
        } else {
            if (mAnim == mTurnAnim) playAnim(mTalkAnim, -1);
            mTalkPhase++;
        }
    } else if (talkPhase == 1 || talkPhase == 2) {
        updateMove(talkPhase == 1 ? 1 : 0);
        playNextAnim();
        updateTalkTarget();
    }
}
