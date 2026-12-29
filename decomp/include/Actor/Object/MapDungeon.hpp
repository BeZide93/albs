#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class MapAnim;

// A piece of the map of a dungeon.
// 0x55c bytes, as far as is known
class MapDungeon : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MapDungeon, Actor);
    MapDungeon(ActorParam* param); // 001349D4
    ~MapDungeon(); // 00135480
    virtual void postCalc(s32 result); // 0014E024 v20
    virtual void createEventPlayer(); // 00134988 v3C
    void setVisible(bool isVisible); // 004CEAC0

    MapEffects mEffects; // 40C
    ActorModel* mModel; // 530
    CollisionBody* mBody; // 534
    sead::PtrArrayImpl mAnimators; // 538
    sead::PtrArray<MapAnim> mMapAnims; // 544
    ActorHeap mMaterialHeap; // 550
    ActorHeap unk554; // 554
    bool unk558; // 558
    u8 unk559[0x3];
};
