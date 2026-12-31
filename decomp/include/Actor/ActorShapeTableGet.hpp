#pragma once

#include "Collision/HitAttr.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticArrays9.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class ArchiveResource;
class ByamlIter;
class CollisionShape;
class MessageInfo;
class Shadow;

// The shapes, shadows and hit attributes (four each) of a kind of actor.
// 0x1b0 bytes, as far as is known
class ActorShapeTable
{
public:
    CollisionShape* createShape(ActorParam* param, s32 index); // 0054D978
    Shadow* createShadow(ActorBase* actor, s32 index); // 0054D8B0
    HitAttr* getHitAttr(s32 index); // 0054DE00
    bool hasHitAttr(s32 index); // 0054DE18
    f32 getShapeHalfSize(ActorParam* param, s32 index, s32 axis); // 0054DE54
    ActorShadowParam* getShadow(s32 index); // 0054DD3C
    ActorShapeParam* getShape(s32 index); // 0054D884
    bool hasShadow(s32 index); // 0054DD54
    void load(ByamlIter* iter); // 00324AC4
    void loadFromArchive(ArchiveResource* archive); // 00325004
    ActorShapeTable* init(const sead::SafeString& name); // 00325094
    bool getExtraName(MessageInfo* out); // 0054DD78

    sead::SafeString mName; // 0
    bool mIsValid; // 8
    u8 mSpawnKind; // 9
    u8 mLightType; // A
    u8 mGroundMaterialMode; // B
    s32 mExtraName; // C
    s32 mMassByteSize; // 10
    f32 mTiltBackRate; // 14
    f32 mTiltFrontRate; // 18
    f32 mExecutableDistance; // 1C
    ActorShapeParam mShapes[4]; // 20
    ActorShadowParam mShadows[4]; // 60
    HitAttr mHitAttrs[4]; // D0
};
