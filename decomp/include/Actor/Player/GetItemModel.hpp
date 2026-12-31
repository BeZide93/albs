#pragma once

#include "Actor/Item/GetItem.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class GetItemParam;
class PlayerObject;

// The item that the player holds up, in front of the camera.
// 0x3c bytes
class GetItemModel : public sead::IDisposer
{
public:
    GetItemModel(PlayerObject* player, GetItem item); // 00363888
    ~GetItemModel(); // 00363904
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void load(); // 00362B20 v10
    virtual void update(); // 0036365C v14
    void updateModel(); // 00362860
    void setVisible(bool isVisible); // 00362854
    void startEffect(); // 00363750
    void fadeEffect(); // 00363850

    PlayerObject* mPlayer; // 10
    ActorModel* mModel; // 14
    Animator* mSkeletalAnimator; // 18
    Animator* mMaterialAnimators[2]; // 1C
    s32 mWobbleAngle; // 24
    f32 mWobble; // 28
    GetItem mItem; // 2C
    GetItemParam* mParam; // 30
    xlink::HandleELink mEffect; // 34
};
