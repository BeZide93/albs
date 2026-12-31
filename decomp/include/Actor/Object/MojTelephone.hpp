#pragma once

#include "Actor/Object/MojTelephoneDelegate.hpp"
#include "Actor/Object/TelephoneAnim.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ModelResource;
class MojTelephone;
struct S_001C51C8;
struct S_001C52B0;
struct S_MojTelephone_788;

// 0x28 bytes, as far as is known
struct S_001C51C8
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x9];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x28 bytes, as far as is known
struct S_001C52B0
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x9];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x4 bytes, as far as is known
struct S_MojTelephone_788
{
    u8 unk0[0x4];
};

// Weather vane: the player saves here, and it becomes a point to warp to.
// 0x7e4 bytes
class MojTelephone : public TalkActor
{
public:
    enum State {
        cState_Before = 0,
        cState_Change = 1,
        cState_Save = 2,
        cState_After = 3,
    };

    SEAD_RTTI_OVERRIDE(MojTelephone, TalkActor);
    MojTelephone(ActorParam* param); // 001C57A0
    ~MojTelephone(); // 001C6018
    virtual void calc(); // 001C552C v1C
    virtual void postCalc(s32 result); // 001C50F0 v20
    virtual s32 startAction(ActionInfo* info); // 001E68EC v50
    virtual bool updateTalkAction(s32 action); // 001C4D54 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 001C505C v58
    void executeBefore(); // 001C50C4
    void playMaterialAnim(u8 anim, s32 blendFrames); // 001C51C8
    void playAnim(TelephoneAnim anim, s32 blendFrames); // 001C52B0
    void enterBefore(); // 001C5444
    bool onHit(ContactInfo* contact); // 001C5648
    void enterChange(); // 001C5448
    void executeChange(); // 001C50C8
    void enterSave(); // 001C5398
    void executeSave(); // 001C5664
    void enterAfter(); // 001C53F4
    void executeAfter(); // 001C4E78
    bool updateAnims(); // 001C5470

    StateMachine<MojTelephone> mStateMachine; // 788
    ModelResource* mModelResource; // 7AC
    ActorModel* mModel; // 7B0
    Animator* mAnimator; // 7B4
    Animator* mMaterialAnimator; // 7B8
    CollisionShape* mShape; // 7BC
    HitInfo* mHitInfo; // 7C0
    CollisionBody* mCollisionBody; // 7C4
    MojTelephoneDelegate mHitDelegate; // 7C8
    f32 mShapeHeight; // 7D8
    s32 mSavePoint; // 7DC
    TelephoneAnim mAnim; // 7E0
    u8 mMaterialAnim; // 7E1
    u8 mSaveStep; // 7E2
    bool mIsSaving; // 7E3
};
