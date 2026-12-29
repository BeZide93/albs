#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class EnemyBase;
class ModelResource;
namespace sead { class Heap; }

// A further model of an enemy with animations of its own, such as a weapon, a shield or a mask.
// 0x28 bytes
class EnemySubModel : public sead::IDisposer
{
public:
    EnemySubModel(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    EnemySubModel(EnemyBase* owner, s32 resourceIndex, const sead::SafeString& modelName, f32 alpha, s32 animNum, s32 materialAnimNum, u8 partFlags, bool followsOwnerScale); // 00222B44
    ~EnemySubModel(); // 00222BFC
    void createModel(s32 resourceIndex, s32 modelIndex, s32 animNum, f32 alpha, s32 materialAnimNum, u8 partFlags); // 002228F8
    void playAnim(s32 anim, s32 blendFrames); // 002227F4
    void changeAnim(s32 anim, s32 blendFrames); // 002228D0
    void playMaterialAnim(s32 anim, s32 blendFrames); // 00222718
    void startAnim(); // 002227BC
    void loadAnim(s32 index, const sead::SafeString& name); // 00222898
    void update(); // 00222A80
    sead::Vector3f* getOwnerPosition(); // 00261694
    void hide(); // 002226D8

    EnemyBase* mOwner; // 10
    ModelResource* mModelResource; // 14
    ActorModel* mModel; // 18
    Animator* mAnimator; // 1C
    Animator* mMaterialAnimator; // 20
    bool mFollowsOwnerScale; // 24
    bool mIsShown; // 25
    u8 unk26[0x2];
};

inline EnemySubModel::~EnemySubModel()
{

}
