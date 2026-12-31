#pragma once

#include "Actor/ActorShapeTableGet.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ModelResource;

// mSpawnKind: 0 made with the map, 1 each time its room is entered, 2 the same but kept in neighboring rooms. mGroundMaterialMode, the model taking on the ground's material: 0 at every collision, 1 once at the start, 2 never.
// 0x248 bytes, as far as is known
class ActorProfile
{
public:
    virtual void vf00();
    ActorProfile(s32 create, s32 id, const sead::SafeString& name, sead::PtrArrayImpl* actionSlotNames, const sead::SafeString& label, f32* baseScale); // 0019B51C
    ~ActorProfile(); // 0019B5EC
    static ActorProfile* get(s32 id); // 0019B04C
    void loadModels(bool isAtOnce, s32 a2); // 0019B064
    static void unloadModels(s32 kind); // 0026110C
    void clearModels(); // 0019B4D4
    s32 findModelResource(const sead::SafeString& name); // 00527A04
    ModelResource* findModelResource_00527934(const sead::SafeString& name); // 00527934
    bool isMap(); // 00527AC0
    bool isMapVR(); // 00527B5C

    s32 mCreate; // 4
    s32 mId; // 8
    sead::SafeString mName; // C
    f32* mBaseScale; // 14
    ActorShapeTable mShapeTable; // 18
    ModelResource* mModelResources[32]; // 1C8
};
