#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class FieldAreaInfo;

// A piece of the overworld's map: one area with its model, animations, effects and collision. One whose name has "low" in it is the simple model of an area that is seen from the one beside it.
// 0x568 bytes, as far as is known
class MapField : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MapField, Actor);
    MapField(ActorParam* param); // 004D1E9C
    ~MapField(); // 004D2CD0
    virtual void postCalc(s32 result); // 004D14BC v20
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 004D1448 v24
    virtual void createEventPlayer(); // 004D1630 v3C
    void playMapAnim(const sead::SafeString& name); // 004D1C40
    void stopMapAnim(const sead::SafeString& name); // 004D1D84
    void updateLowVisibility(); // 004D15E8
    static void updateAllLowVisibilities(); // 004AD5F0
    void setVisible(bool isVisible); // 004D1884
    void resetMaterialAlphas(); // 004D1BE0

    MapEffects mEffects; // 40C
    ActorModel* mModel; // 530
    CollisionBody* mBody; // 534
    sead::PtrArrayImpl mAnimators; // 538
    sead::PtrArrayImpl mMapAnims; // 544
    ActorHeap mMaterialHeap; // 550
    ActorHeap unk554; // 554
    ActorHeap unk558; // 558
    ActorHeap mCommandHeap; // 55C
    FieldAreaInfo* mAreaInfo; // 560
    bool mIsLow; // 564
    u8 unk565[0x1];
    bool mIsVisibilitySet; // 566
    u8 unk567[0x1];
};

inline MapField::~MapField()
{

}
