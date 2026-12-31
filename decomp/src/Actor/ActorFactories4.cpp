#include "Actor/ActorFactories4.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaCameraOffset.hpp"
#include "Actor/AreaDropBombTree.hpp"
#include "Actor/AreaDropOnSwitch.hpp"
#include "Actor/AreaSwitchSphere.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Enemy/EnemyBigIceGimos.hpp"
#include "Actor/Enemy/EnemyHinoxCharge.hpp"
#include "Actor/Enemy/EnemyIronSoldier.hpp"
#include "Actor/Enemy/EnemySoldierBomb.hpp"
#include "Actor/Enemy/EnemyStalfosBone.hpp"
#include "Actor/Enemy/EnemyWizrobeFire.hpp"
#include "Actor/Npc/NpcBardFluteUra.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBlacksmithUra.hpp"
#include "Actor/Npc/NpcBridgeManUra.hpp"
#include "Actor/Npc/NpcCommanderUra.hpp"
#include "Actor/Npc/NpcDungeonStart.hpp"
#include "Actor/Npc/NpcFairyBigRupee.hpp"
#include "Actor/Npc/NpcGameGiriGiri.hpp"
#include "Actor/Npc/NpcGameRaceGoal.hpp"
#include "Actor/Npc/NpcGameRaceStart.hpp"
#include "Actor/Npc/NpcGameTreasure.hpp"
#include "Actor/Npc/NpcKakarikoGirl.hpp"
#include "Actor/Npc/NpcMiddleLadyUra.hpp"
#include "Actor/Npc/NpcMiddleManUra.hpp"
#include "Actor/Npc/NpcMilkBarMaster.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Npc/NpcShopManMagic.hpp"
#include "Actor/Npc/NpcShopManRental.hpp"
#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Actor/Npc/NpcThiefGirlMask.hpp"
#include "Actor/Npc/NpcTurtleMother.hpp"
#include "Actor/Npc/NpcZoraAttendant.hpp"
#include "Actor/Npc/NpcZoraQueenBig.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassYukaByunHera.hpp"
#include "Actor/Object/MassYukaByunSand.hpp"
#include "Actor/Object/MassYukaPeraDark.hpp"
#include "Actor/Object/MassYukaPeraWind.hpp"
#include "Actor/Object/MojDoorBossGanon.hpp"
#include "Actor/Object/MojDoorHolocaust.hpp"
#include "Actor/Object/MojLoruleBarrier.hpp"
#include "Actor/Object/MojTreasureBoxBase.hpp"
#include "Actor/Object/MojTreasureBoxS.hpp"
#include "Actor/Object/MojVolcanicRock.hpp"
#include "Actor/Object/MojWallBreakBigL.hpp"
#include "Actor/Object/MojWallBreakBigM.hpp"
#include "Actor/Object/MojWallBreakCave.hpp"
#include "Actor/Object/MojWallBreakDark.hpp"
#include "Actor/Object/MojWallBreakO33A.hpp"
#include "Actor/Object/MojWallBreakO33B.hpp"
#include "Actor/Object/MojWallBreakO37.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Actor/Object/ObjTriForceBrave.hpp"
#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Actor/Object/ObjVolcanicBomb.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Actor/TagCameraOffset.hpp"
#include "Actor/TagDisableWallIn.hpp"
#include "Actor/TagRupeeFountain.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagCameraVsGanon.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/MiniGameRSCrowly.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern u8 data_006DC4D4[];
extern u8 data_006DC530[];
extern u8 data_006DC64C[];
extern u8 data_006DC6A0[];
extern u8 data_006DC748[];
extern u8 data_006DC800[];
extern u8 data_006DC870[];
extern u8 data_006DC928[];
extern u8 data_006DC98C[];
extern u8 data_006DCA44[];
extern u8 data_006DCAA8[];
extern u8 data_006DCB60[];
extern u8 data_006DCBC4[];
extern u8 data_006DCC7C[];
extern u8 data_006DCCE0[];
extern u8 data_006DCD98[];
extern u8 data_006DCDFC[];
extern u8 data_006DCEC4[];
extern u8 data_006DCF28[];
extern u8 data_006DCFE0[];
extern u8 data_006DD044[];
extern u8 data_006DD0FC[];
extern u8 data_006DD840[];
extern u8 data_006DD894[];
extern u8 data_006DD9D8[];
extern u8 data_006DDA2C[];
extern u8 data_006DDA90[];
extern u8 data_006DDAE8[];
extern u8 data_006DDC08[];
extern u8 data_006DDC60[];
extern u8 data_006DDCC4[];
extern u8 data_006DDD1C[];
extern u8 data_006DE060[];
extern u8 data_006DE0E4[];
extern u8 data_006DE5D4[];
extern u8 data_006DE658[];
extern u8 data_006DE964[];
extern u8 data_006DE9DC[];
extern u8 data_006DEA40[];
extern u8 data_006DEAB8[];
extern u8 data_006DEB1C[];
extern u8 data_006DEB94[];
extern u8 data_006DEBF8[];
extern u8 data_006DEC70[];
extern u8 data_006DECD4[];
extern u8 data_006DED4C[];
extern u8 data_006DF300[];
extern u8 data_006DF354[];
extern u8 data_006DF3B8[];
extern u8 data_006DF40C[];
extern u8 data_006DF470[];
extern u8 data_006DF4C4[];
extern u8 data_006DF528[];
extern u8 data_006DF57C[];
extern u8 data_006DF5E0[];
extern u8 data_006DF634[];
extern u8 data_006DF698[];
extern u8 data_006DF6EC[];
extern u8 data_006DF81C[];
extern u8 data_006DF8D4[];
extern u8 data_006DFA54[];
extern u8 data_006DFB0C[];
extern u8 data_006DFB70[];
extern u8 data_006DFC28[];
extern u8 data_006DFC8C[];
extern u8 data_006DFD44[];
extern u8 data_006DFFE4[];
extern u8 data_006E009C[];
extern u8 data_006E08F4[];
extern u8 data_006E0948[];
extern u8 data_006E09AC[];

MojTreasureBoxS* createMojTreasureBoxS(ActorParam* param)
{
    void* p = operator new(0x53C);
    if (p) {
        new (p) MojTreasureBoxBase(param, NULL);
        void* actor = p;
        field<s32>(actor, 0x320) = (s32)data_006DC530;
        field<s32>(actor, 0x0) = (s32)data_006DC4D4;
        Shadow* shadow = ((Actor*)actor)->createShadow(0);
        field<s32>(actor, 0x538) = (s32)shadow;
        if (shadow) {
            shadow->updateScale();
            ((Shadow*)field<s32>(actor, 0x538))->followActor();
            if (field<u8>(actor, 0x48C) == 7) ((Shadow*)field<s32>(actor, 0x538))->setVisible(false);
        }
        p = actor;
    }
    return (MojTreasureBoxS*)p;
}

ActorBase* createMojVolcanicRock(ActorParam* param)
{
    return new MojVolcanicRock(param);
}

MojWallBreakO37* createMojWallBreakO37(ActorParam* param)
{
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakO37(param, 1, true, sead::Vector3f::zero, true, true);
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakO37*)p;
}

NpcBardFluteUra* createNpcBardFluteUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcBardFluteUra(param, 5, &sNpcBardFluteUraAnimTable[0], -1);
        field<u8>(p, 0x911) = 4;
        ((NpcBase*)p)->setParam(&sNpcBardFluteUraParam);
    }
    return (NpcBardFluteUra*)p;
}

NpcBridgeManUra* createNpcBridgeManUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcBridgeManUra(param, 2, &sNpcStandardTalkAnimTable[0], -1);
        field<s32>(p, 0x8AC) |= 16;
        ((NpcBase*)p)->setParam(&sNpcBridgeManUraParam);
    }
    return (NpcBridgeManUra*)p;
}

NpcCommanderUra* createNpcCommanderUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcCommanderUra(param, 4, &sNpcCommanderUraAnimTable[0], -1);
        field<u8>(p, 0x911) = 3;
        ((NpcBase*)p)->setParam(&sNpcCommanderUraParam);
        field<s32>(p, 0x8AC) |= 32;
        field<s32>(p, 0x938) = 0x2222220;
        field<s32>(p, 0x93C) = 0x4FA4FA0;
        field<s32>(p, 0x940) = 0x16C16C0;
        field<s32>(p, 0x944) = 0x2D82D80;
    }
    return (NpcCommanderUra*)p;
}

NpcDungeonStart* createNpcDungeonStart(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcDungeonStart(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcDungeonStartParam);
    }
    return (NpcDungeonStart*)p;
}

ActorBase* createNpcGameGiriGiri(ActorParam* param)
{
    void* p = operator new(0x9D4);
    if (p) {
        new (p) NpcGameGiriGiri(param);
        ((NpcBase*)p)->setParam(&sNpcGameGiriGiriParam);
    }
    return (ActorBase*)p;
}

NpcGameRaceGoal* createNpcGameRaceGoal(ActorParam* param)
{
    void* p = operator new(0x99C);
    if (p) {
        new (p) NpcGameRaceGoal(param);
        field<u8>(p, 0x998) = 3;
        void* actor = p;
        field<u8>(p, 0x999) = 0;
        if (!sMiniGameMgr->mHasStartedRace) {
            field<u8>(actor, 0x2D7) = 1;
        } else {
            ((NpcBase*)actor)->setParam(&sNpcGameRaceGoalParam);
            ((NpcBase*)actor)->createSubModelExtraAnimator(1, &sNpcGameRaceSubModelExtraAnimNames[0], 0, 1.0f);
            field<u8>(actor, 0x998) = sMiniGameMgr->mRaceLevel;
        }
        p = actor;
    }
    return (NpcGameRaceGoal*)p;
}

NpcGameTreasure* createNpcGameTreasure(ActorParam* param)
{
    void* p = operator new(0x9FC);
    if (p) {
        new (p) NpcGameTreasure(param);
        ((NpcBase*)p)->setParam(&sNpcGameTreasureParam);
    }
    return (NpcGameTreasure*)p;
}

NpcKakarikoGirl* createNpcKakarikoGirl(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcKakarikoGirl(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcKakarikoGirlParam);
    }
    return (NpcKakarikoGirl*)p;
}

NpcMiddleManUra* createNpcMiddleManUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMiddleManUra(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcMiddleManUraParam);
    }
    return (NpcMiddleManUra*)p;
}

ActorBase* createNpcShopManMagic(ActorParam* param)
{
    return new NpcShopManMagic(param);
}

ActorBase* createNpcTurtleMother(ActorParam* param)
{
    return new NpcTurtleMother(param);
}

ActorBase* createNpcZoraQueenBig(ActorParam* param)
{
    return new NpcZoraQueenBig(param);
}

ActorBase* createObjPictureZelda(ActorParam* param)
{
    return new ObjPictureZelda(param);
}

ActorBase* createObjVolcanicBomb(ActorParam* param)
{
    return new ObjVolcanicBomb(param);
}

ActorBase* createTagCameraOffset(ActorParam* param)
{
    void* p = operator new(0x41C);
    if (p) {
        new (p) TagCameraOffset(param);
        field<f32>(p, 0x410) = (f32)field<s16>(p, 0x2C) * 0.01f;
        field<f32>(p, 0x414) = 0.0f;
        field<f32>(p, 0x418) = (f32)field<s16>(p, 0x2E) * 0.01f;
        field<u8>(p, 0x40C) = 1;
    }
    return (ActorBase*)p;
}

AreaCameraOffset* createAreaCameraOffset(ActorParam* param)
{
    void* p = operator new(0x420);
    if (p) {
        new (p) Actor(param);
        void* actor_ = p;
        field<s32>(actor_, 0x0) = (s32)data_006DD9D8;
        field<s32>(actor_, 0x320) = (s32)data_006DDA2C;
        field<u8>(actor_, 0x40C) = 0;
        field<s32>(actor_, 0x410) = (s32)((Actor*)actor_)->createShape(0);
        if (field<u8>(actor_, 0x40C) == 0) {
            field<f32>(actor_, 0x414) = (f32)field<s16>(actor_, 0x2C) * 0.01f;
            field<f32>(actor_, 0x418) = 0.0f;
            field<f32>(actor_, 0x41C) = (f32)field<s16>(actor_, 0x2E) * 0.01f;
            field<u8>(actor_, 0x40C) = 1;
            ((CollisionShape*)field<s32>(actor_, 0x410))->update();
        }
        CameraMgr* cameraMgr = sCameraMgr;
        if (cameraMgr) cameraMgr->addOffsetArea(field<s32>(actor_, 0x2CC));
        p = actor_;
    }
    return (AreaCameraOffset*)p;
}

ActorBase* createAreaDropBombTree(ActorParam* param)
{
    return new AreaDropBombTree(param);
}

ActorBase* createAreaDropOnSwitch(ActorParam* param)
{
    return new AreaDropOnSwitch(param);
}

ActorBase* createAreaSwitchSphere(ActorParam* param)
{
    return new AreaSwitchSphere(param);
}

ActorBase* createEnemyBigIceGimos(ActorParam* param)
{
    return new EnemyBigIceGimos(param);
}

ActorBase* createEnemyHinoxCharge(ActorParam* param)
{
    return new EnemyHinoxCharge(param);
}

ActorBase* createEnemyIronSoldier(ActorParam* param)
{
    return new EnemyIronSoldier(param);
}

ActorBase* createEnemyMediumGanon(ActorParam* param)
{
    return new EnemyMediumGanon(param);
}

ActorBase* createEnemySoldierBomb(ActorParam* param)
{
    return new EnemySoldierBomb(param);
}

ActorBase* createEnemyStalfosBone(ActorParam* param)
{
    return new EnemyStalfosBone(param);
}

ActorBase* createEnemyWizrobeFire(ActorParam* param)
{
    return new EnemyWizrobeFire(param);
}

ActorBase* createMassYukaByunHera(ActorParam* param)
{
    return new MassYukaByunHera(param);
}

ActorBase* createMassYukaByunSand(ActorParam* param)
{
    return new MassYukaByunSand(param);
}

MassYukaPeraDark* createMassYukaPeraDark(ActorParam* param)
{
    void* p = operator new(0x634);
    if (p) {
        new (p) MassBase(param);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006DEB1C;
        field<s32>(actor, 0x320) = (s32)data_006DEB94;
        field<s32>(actor, 0x61C) = 0;
        field<s32>(actor, 0x620) = 0;
        ((MassBase*)actor)->createModels(param, 1, 0, 0);
        p = actor;
        field<s32>(actor, 0x0) = (s32)data_006DEBF8;
        field<s32>(actor, 0x320) = (s32)data_006DEC70;
    }
    return (MassYukaPeraDark*)p;
}

MassYukaPeraWind* createMassYukaPeraWind(ActorParam* param)
{
    void* p = operator new(0x634);
    if (p) {
        new (p) MassBase(param);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006DEB1C;
        field<s32>(actor, 0x320) = (s32)data_006DEB94;
        field<s32>(actor, 0x61C) = 0;
        field<s32>(actor, 0x620) = 0;
        ((MassBase*)actor)->createModels(param, 1, 0, 0);
        p = actor;
        field<s32>(actor, 0x0) = (s32)data_006DECD4;
        field<s32>(actor, 0x320) = (s32)data_006DED4C;
    }
    return (MassYukaPeraWind*)p;
}

ActorBase* createMiniGameRSCrowly(ActorParam* param)
{
    return new MiniGameRSCrowly(param);
}

ActorBase* createMojDoorBossGanon(ActorParam* param)
{
    return new MojDoorBossGanon(param);
}

ActorBase* createMojDoorHolocaust(ActorParam* param)
{
    return new MojDoorHolocaust(param);
}

ActorBase* createMojLoruleBarrier(ActorParam* param)
{
    return new MojLoruleBarrier(param);
}

MojWallBreakBigL* createMojWallBreakBigL(ActorParam* param)
{
    sead::Vector3f centerOffset;
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakBigL(param, 3, false, sead::Vector3f::zero, true, false);
        field<u8>(p, 0x436) = 0;
        field<u8>(p, 0x437) = 1;
        ((WallBreakBase*)p)->initState();
        makeVector(&centerOffset, field<s32>(p, 0x3E8), field<f32>(field<s32>(p, 0x418), 0x60) * 0.5f);
        centerOffset.y = 0.0f;
        ((sead::Vector3f*)((u8*)p + 0x424))->setAdd(*(sead::Vector3f*)((u8*)p + 0x424), centerOffset);
    }
    return (MojWallBreakBigL*)p;
}

MojWallBreakBigM* createMojWallBreakBigM(ActorParam* param)
{
    sead::Vector3f vector;
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakBigM(param, 3, false, sead::Vector3f::ez, true, false);
        field<u8>(p, 0x436) = 0;
        field<u8>(p, 0x437) = 1;
        ((WallBreakBase*)p)->initState();
        makeVector(&vector, field<s32>(p, 0x3E8), field<f32>(field<s32>(p, 0x418), 0x60));
        vector.y = 0.0f;
        ((sead::Vector3f*)((u8*)p + 0x424))->setAdd(*(sead::Vector3f*)((u8*)p + 0x424), vector);
    }
    return (MojWallBreakBigM*)p;
}

MojWallBreakCave* createMojWallBreakCave(ActorParam* param)
{
    sead::Vector3f offset;
    f32 x;
    void* p = operator new(0x458);
    if (p) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -0.5f;
        new (p) MojWallBreakCave(param, 0, true, offset, false, false);
        field<u8>(p, 0x436) = 0;
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakCave*)p;
}

MojWallBreakDark* createMojWallBreakDark(ActorParam* param)
{
    sead::Vector3f offset;
    f32 x;
    void* p = operator new(0x458);
    if (p) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -0.5f;
        new (p) MojWallBreakDark(param, 0, true, offset, false, false);
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakDark*)p;
}

MojWallBreakO33A* createMojWallBreakO33A(ActorParam* param)
{
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakO33A(param, 1, true, sead::Vector3f::zero, true, true);
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakO33A*)p;
}

MojWallBreakO33B* createMojWallBreakO33B(ActorParam* param)
{
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakO33B(param, 1, true, sead::Vector3f::zero, true, true);
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakO33B*)p;
}

NpcBlacksmithUra* createNpcBlacksmithUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcStandard(param, 5, &sNpcBlacksmithUraAnimTable[0], -1);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006DF81C;
        s16 arg = field<s16>(actor, 0x32);
        field<s32>(actor, 0x320) = (s32)data_006DF8D4;
        ((NpcBase*)actor)->setParam(&sNpcBlacksmithUraParam);
        ((NpcBase*)actor)->followRootJoint();
        ((NpcBase*)actor)->updateModel();
        if (arg != 1 && !((ActorBase*)actor)->isFlagOn(0)) {
            field<u8>(actor, 0x853) = 4;
            ((NpcBase*)actor)->NpcBase::playAnim(4, 0);
            ((Animator*)field<s32>(actor, 0x7AC))->update();
            ((Animator*)field<s32>(actor, 0x7AC))->apply((ActorModel*)field<s32>(actor, 0x7A0), 0);
            field<f32>(field<s32>(actor, 0x7A0), 0x134) = 0.0f;
            field<s32>(actor, 0x828) = (s32)(s32)0xEAAAAAC0;
        }
        p = actor;
    }
    return (NpcBlacksmithUra*)p;
}

ActorBase* createNpcFairyBigRupee(ActorParam* param)
{
    return new NpcFairyBigRupee(param);
}

NpcGameRaceStart* createNpcGameRaceStart(ActorParam* param)
{
    void* p = operator new(0x99C);
    if (p) {
        new (p) NpcGameRaceStart(param);
        field<u8>(p, 0x998) = 0;
        ((NpcBase*)p)->setParam(&sNpcGameRaceStartParam);
        ((NpcBase*)p)->createSubModelExtraAnimator(1, &sNpcGameRaceSubModelExtraAnimNames[0], 0, 0.0f);
    }
    return (NpcGameRaceStart*)p;
}

NpcMiddleLadyUra* createNpcMiddleLadyUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMiddleLadyUra(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcMiddleLadyUraParam);
    }
    return (NpcMiddleLadyUra*)p;
}

NpcMilkBarMaster* createNpcMilkBarMaster(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMilkBarMaster(param);
        ((NpcBase*)p)->setParam(&sNpcMilkBarMasterParam);
    }
    return (NpcMilkBarMaster*)p;
}

ActorBase* createNpcShopManKinSta(ActorParam* param)
{
    return new NpcShopManKinSta(param);
}

ActorBase* createNpcShopManRental(ActorParam* param)
{
    return new NpcShopManRental(param);
}

NpcThiefGirlMask* createNpcThiefGirlMask(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcThiefGirlMask(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcThiefGirlMaskParam);
    }
    return (NpcThiefGirlMask*)p;
}

ActorBase* createNpcZoraAttendant(ActorParam* param)
{
    return new NpcZoraAttendant(param);
}

ActorBase* createObjEnemyFireBall(ActorParam* param)
{
    return new ObjEnemyFireBall(param);
}

ActorBase* createObjMediumSummons(ActorParam* param)
{
    return new ObjMediumSummons(param);
}

ActorBase* createObjMediumThunder(ActorParam* param)
{
    return new ObjMediumThunder(param);
}

ActorBase* createObjTriForceBrave(ActorParam* param)
{
    return new ObjTriForceBrave(param);
}

ActorBase* createObjTurtleBullied(ActorParam* param)
{
    return new ObjTurtleBullied(param);
}

ActorBase* createTagCameraVsGanon(ActorParam* param)
{
    void* p = operator new(0x410);
    if (p) {
        new (p) TagCameraVsGanon(param);
        field<u16>(p, 0x40C) = field<u16>(p, 0x2C);
    }
    return (ActorBase*)p;
}

TagDisableWallIn* createTagDisableWallIn(ActorParam* param)
{
    void* p = operator new(0x320);
    if (p) {
        new (p) TagDisableWallIn(param);
        sPlayerMgr->setWallInDisabled(true);
    }
    return (TagDisableWallIn*)p;
}

ActorBase* createTagRupeeFountain(ActorParam* param)
{
    return new TagRupeeFountain(param);
}
