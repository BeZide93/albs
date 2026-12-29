#include "Actor/ActorFactories1C.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Boss/EnemyTogegoma.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBombZako.hpp"
#include "Actor/Enemy/EnemyBuzzBlob.hpp"
#include "Actor/Enemy/EnemyDeadRock.hpp"
#include "Actor/Enemy/EnemyDeviland.hpp"
#include "Actor/Enemy/EnemyGigabari.hpp"
#include "Actor/Enemy/EnemyGueldMan.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyIceHinox.hpp"
#include "Actor/Enemy/EnemyIronBall.hpp"
#include "Actor/Enemy/EnemyKatabari.hpp"
#include "Actor/Enemy/EnemyKatabiri.hpp"
#include "Actor/Enemy/EnemyKyameron.hpp"
#include "Actor/Enemy/EnemyLikeLike.hpp"
#include "Actor/Enemy/EnemyMoldworm.hpp"
#include "Actor/Enemy/EnemyNuranuru.hpp"
#include "Actor/Enemy/EnemyTektight.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameKokko.hpp"
#include "Actor/Npc/NpcGameTower.hpp"
#include "Actor/Npc/NpcGossipMan.hpp"
#include "Actor/Npc/NpcHintGhost.hpp"
#include "Actor/Npc/NpcMaskWoman.hpp"
#include "Actor/Npc/NpcMiddleMan.hpp"
#include "Actor/Npc/NpcMobManUra.hpp"
#include "Actor/Npc/NpcPriestUra.hpp"
#include "Actor/Npc/NpcSahasGirl.hpp"
#include "Actor/Npc/NpcZeldaDemo.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapFloatFloor.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "Actor/Object/MassGrassHole.hpp"
#include "Actor/Object/MojBlockBound.hpp"
#include "Actor/Object/MojCandleWall.hpp"
#include "Actor/Object/MojCrossBoard.hpp"
#include "Actor/Object/MojDoorChurch.hpp"
#include "Actor/Object/MojDoorHyrule.hpp"
#include "Actor/Object/MojDoorSwitch.hpp"
#include "Actor/Object/MojHeartPaint.hpp"
#include "Actor/Object/MojJumpStandL.hpp"
#include "Actor/Object/ObjBoomerang.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjDemonBlue.hpp"
#include "Actor/Object/ObjGrassLift.hpp"
#include "Actor/Object/ObjJewelMask.hpp"
#include "Actor/Object/ObjLynelFire.hpp"
#include "Actor/Object/ObjRupeeGold.hpp"
#include "Actor/Object/ObjScarecrow.hpp"
#include "Actor/Object/ObjShockWave.hpp"
#include "Actor/Object/ObjSwordBeam.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/TagEnvEffect.hpp"
#include "Actor/Object/TagEventTalk.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/AreaEventTalk.hpp"
#include "Event/AreaFirstSave.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSPot.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

extern u8 data_006D0788[];
extern u8 data_006D0840[];
extern u8 data_006D09C0[];
extern u8 data_006D0A78[];
extern u8 data_006D0ADC[];
extern u8 data_006D0B94[];
extern u8 data_006D0BF8[];
extern u8 data_006D0CB0[];
extern u8 data_006D0D14[];
extern u8 data_006D0DCC[];
extern u8 data_006D1068[];
extern u8 data_006D10C0[];
extern u8 data_006D1124[];
extern u8 data_006D11F8[];
extern u8 data_006D125C[];
extern u8 data_006D1B48[];
extern u8 data_006D1B9C[];
extern u8 data_006D1CFC[];
extern u8 data_006D1D50[];
extern u8 data_006D2A1C[];
extern u8 data_006D2AA0[];
extern u8 data_006D2CD4[];
extern u8 data_006D2D58[];
extern u8 data_006D2EA4[];
extern u8 data_006D2F28[];
extern u8 data_006D2F8C[];
extern u8 data_006D3010[];
extern u8 data_006D3C48[];
extern u8 data_006D3C9C[];
extern u8 data_006D3CF8[];
extern u8 data_006D3D5C[];
extern u8 data_006D3DB0[];
extern u8 data_006D400C[];
extern u8 data_006D4084[];
extern u8 data_006D47F8[];
extern u8 data_006D4854[];
extern u8 data_006D4970[];
extern u8 data_006D49C4[];

ActorBase* createNpcGameKokko(ActorParam* param)
{
    return new NpcGameKokko(param);
}

ActorBase* createNpcGameTower(ActorParam* param)
{
    return new NpcGameTower(param);
}

NpcGossipMan* createNpcGossipMan(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcGossipMan(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcGossipManParam);
    }
    return (NpcGossipMan*)actor;
}

ActorBase* createNpcHintGhost(ActorParam* param)
{
    return new NpcHintGhost(param);
}

NpcMaskWoman* createNpcMaskWoman(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcMaskWoman(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcMaskWomanParam);
    }
    return (NpcMaskWoman*)actor;
}

NpcMiddleMan* createNpcMiddleMan(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcMiddleMan(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcMiddleManParam);
    }
    return (NpcMiddleMan*)actor;
}

NpcMobManUra* createNpcMobManUra(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcMobManUra(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcMobManUraParam);
    }
    return (NpcMobManUra*)actor;
}

NpcPriestUra* createNpcPriestUra(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcPriestUra(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcPriestUraParam);
    }
    return (NpcPriestUra*)actor;
}

ActorBase* createNpcSahasGirl(ActorParam* param)
{
    return new NpcSahasGirl(param);
}

ActorBase* createNpcZeldaDemo(ActorParam* param)
{
    return new NpcZeldaDemo(param);
}

ActorBase* createObjBoomerang(ActorParam* param)
{
    return new ObjBoomerang(param);
}

ObjDemonBlue* createObjDemonBlue(ActorParam* param)
{
    void* memory = operator new(0x510);
    if (memory) {
        new (memory) ObjDemonBase(param);
        void* actor = memory;
        field<s32>(actor, 0x0) = (s32)data_006D11F8;
        field<u8>(actor, 0x4F9) = 1;
        field<s32>(actor, 0x320) = (s32)data_006D125C;
        if (((ObjDemonBase*)actor)->isFirst()) ((ActorBase*)actor)->registerEventReceiver();
        memory = actor;
    }
    return (ObjDemonBlue*)memory;
}

ActorBase* createObjGrassLift(ActorParam* param)
{
    return new ObjGrassLift(param);
}

ActorBase* createObjJewelMask(ActorParam* param)
{
    return new ObjJewelMask(param);
}

ActorBase* createObjLynelFire(ActorParam* param)
{
    return new ObjLynelFire(param);
}

ActorBase* createObjRupeeGold(ActorParam* param)
{
    return new ObjRupeeGold(param);
}

ActorBase* createObjScarecrow(ActorParam* param)
{
    return new ObjScarecrow(param);
}

ActorBase* createObjShockWave(ActorParam* param)
{
    return new ObjShockWave(param);
}

ActorBase* createObjSwordBeam(ActorParam* param)
{
    return new ObjSwordBeam(param);
}

ActorBase* createPlayerObject(ActorParam* param)
{
    return new PlayerObject(param);
}

TagEnvEffect* createTagEnvEffect(ActorParam* param)
{
    s32 arg[9];
    s32 isPlayerScaled;
    void* memory = operator new(0x40C);
    if (memory) {
        new (memory) Actor(param);
        void* actor_ = memory;
        field<s32>(actor_, 0x0) = (s32)data_006D1B48;
        field<s32>(actor_, 0x320) = (s32)data_006D1B9C;
        new (arg) EventPlayerArg(((sead::SafeString*)(field<s32>(actor_, 0x2D0) + 0xC))->cstr(), (EventPlayerHost*)((u8*)actor_ + 0x320));
        field<s32>(arg, 0xC) = (s32)((u8*)actor_ + 0x3D0);
        field<s32>(arg, 0x1C) = param->mArgs[0];
        PlayerMgr* playerMgr = sPlayerMgr;
        if (playerMgr && playerMgr->isPlayerScaled()) {
            isPlayerScaled = 1;
        } else {
            isPlayerScaled = 0;
        }
        field<s32>(arg, 0x18) = isPlayerScaled;
        ((EventPlayerHost*)((u8*)actor_ + 0x320))->createEventPlayerFromArg((EventPlayerArg*)arg, (Actor*)actor_);
        memory = actor_;
    }
    return (TagEnvEffect*)memory;
}

ActorBase* createTagEventTalk(ActorParam* param)
{
    return new TagEventTalk(param);
}

ActorBase* createTagItemEvent(ActorParam* param)
{
    void* actor_ = operator new(0x720);
    if (actor_) {
        new (actor_) Actor(param);
        field<s32>(actor_, 0x0) = (s32)data_006D1CFC;
        field<s32>(actor_, 0x320) = (s32)data_006D1D50;
        new ((u8*)actor_ + 0x40C) ActorTalker((Actor*)actor_);
        new ((u8*)actor_ + 0x434) TalkEvent();
        field<s32>(actor_, 0x718) = 0;
        field<s32>(actor_, 0x434) = (s32)data_006D3C48;
        field<u16>(actor_, 0x71C) = 0;
        field<u8>(actor_, 0x71F) = 0;
        s32 kind = (u8)field<u16>(actor_, 0x2C);
        field<u8>(actor_, 0x71E) = kind;
        if ((u32)kind >= 3) field<u8>(actor_, 0x71E) = 0;
        field<s32>(actor_, 0x718) = field<s32>(actor_, 0x2CC);
    }
    return (ActorBase*)actor_;
}

ActorBase* createAreaEventTalk(ActorParam* param)
{
    return new AreaEventTalk(param);
}

ActorBase* createAreaFirstSave(ActorParam* param)
{
    return new AreaFirstSave(param);
}

ActorBase* createEnemyBombZako(ActorParam* param)
{
    return new EnemyBombZako(param);
}

ActorBase* createEnemyBuzzBlob(ActorParam* param)
{
    return new EnemyBuzzBlob(param);
}

ActorBase* createEnemyDeadRock(ActorParam* param)
{
    return new EnemyDeadRock(param);
}

ActorBase* createEnemyDeguRock(ActorParam* param)
{
    return new EnemyDeguRock(param);
}

ActorBase* createEnemyDeviland(ActorParam* param)
{
    return new EnemyDeviland(param);
}

ActorBase* createEnemyGigabari(ActorParam* param)
{
    return new EnemyGigabari(param, &sEnemyKatabariParam);
}

ActorBase* createEnemyGueldMan(ActorParam* param)
{
    return new EnemyGueldMan(param);
}

ActorBase* createEnemyHockBock(ActorParam* param)
{
    return new EnemyHockBock(param);
}

ActorBase* createEnemyIceHinox(ActorParam* param)
{
    return new EnemyIceHinox(param);
}

ActorBase* createEnemyIronBall(ActorParam* param)
{
    return new EnemyIronBall(param);
}

ActorBase* createEnemyKatabari(ActorParam* param)
{
    return new EnemyKatabari(param, &sEnemyKatabariParam);
}

ActorBase* createEnemyKatabiri(ActorParam* param)
{
    return new EnemyKatabiri(param, &sEnemyKatabiriParam);
}

ActorBase* createEnemyKyameron(ActorParam* param)
{
    return new EnemyKyameron(param);
}

ActorBase* createEnemyLikeLike(ActorParam* param)
{
    return new EnemyLikeLike(param);
}

ActorBase* createEnemyMoldworm(ActorParam* param)
{
    return new EnemyMoldworm(param);
}

ActorBase* createEnemyNuranuru(ActorParam* param)
{
    return new EnemyNuranuru(param);
}

ActorBase* createEnemySandBoss(ActorParam* param)
{
    return new EnemySandBoss(param);
}

ActorBase* createEnemyTektight(ActorParam* param)
{
    return new EnemyTektight(param);
}

ActorBase* createEnemyTogegoma(ActorParam* param)
{
    return new EnemyTogegoma(param);
}

ActorBase* createEnemyWirtBody(ActorParam* param)
{
    return new EnemyWirtBody(param);
}

ActorBase* createMapFloatFloor(ActorParam* param)
{
    void* actor = operator new(0x490);
    if (actor) {
        new (actor) MapFloatFloor(param, true, "MapActor");
        field<s32>(actor, 0x2E0) |= 1;
    }
    return (ActorBase*)actor;
}

ActorBase* createMapPartsFixed(ActorParam* param)
{
    void* actor = operator new(0x54C);
    if (actor) {
        new (actor) MapFixed(param, "MapParts");
        field<s32>(actor, 0x0) = (s32)data_006D3D5C;
        field<s32>(actor, 0x320) = (s32)data_006D3DB0;
    }
    return (ActorBase*)actor;
}

ActorBase* createMapSagesPlace(ActorParam* param)
{
    return new MapSagesPlace(param);
}

MassGrassHole* createMassGrassHole(ActorParam* param)
{
    void* memory = operator new(0x684);
    if (memory) {
        new (memory) MassGrassBase(param);
        void* actor = memory;
        field<s32>(memory, 0x0) = (s32)data_006D400C;
        field<s32>(memory, 0x320) = (s32)data_006D4084;
        field<s32>(memory, 0x64C) = 0;
        field<s32>(memory, 0x650) = 0;
        field<s32>(memory, 0x654) = 0;
        s32 index = 0;
        s32 count = 0;
        field<s32>(actor, 0x680) = 0;
        do {
            field<s32>(actor, index * 4 + 0x658) = 0;
            count += 2;
            field<s32>(actor, index * 4 + 0x65C) = 0;
            index += 2;
        } while (count < 0xA);
        ((MassBase*)actor)->createModels(param, 0, 0, 0);
        ((MassGrassHole*)actor)->createHoleModels();
        ((MassGrassHole*)actor)->createUnits();
        memory = actor;
    }
    return (MassGrassHole*)memory;
}

ActorBase* createMiniGameRSMgr(ActorParam* param)
{
    return new MiniGameRSMgr(param);
}

ActorBase* createMiniGameRSObj(ActorParam* param)
{
    return new MiniGameRSObj(param);
}

ActorBase* createMiniGameRSPot(ActorParam* param)
{
    return new MiniGameRSPot(param);
}

ActorBase* createMojBlockBound(ActorParam* param)
{
    return new MojBlockBound(param);
}

ActorBase* createMojCandleWall(ActorParam* param)
{
    return new MojCandleWall(param);
}

ActorBase* createMojCrossBoard(ActorParam* param)
{
    return new MojCrossBoard(param);
}

ActorBase* createMojDoorChurch(ActorParam* param)
{
    return new MojDoorChurch(param);
}

ActorBase* createMojDoorHyrule(ActorParam* param)
{
    return new MojDoorHyrule(param);
}

ActorBase* createMojDoorSwitch(ActorParam* param)
{
    return new MojDoorSwitch(param);
}

ActorBase* createMojHeartPaint(ActorParam* param)
{
    return new MojHeartPaint(param);
}

ActorBase* createMojJumpStandL(ActorParam* param)
{
    return new MojJumpStandL(param);
}
