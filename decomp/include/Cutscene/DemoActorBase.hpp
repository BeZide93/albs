#pragma once

#include "Actor/EventPlayer.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class DemoAnimList;
class ModelResource;

// What the models, actors and paintings of a cutscene have in common; its table is the one of Link's painting.
// 0x34 bytes, as far as is known
class DemoActorBase
{
public:
    DemoActorBase() : mResource(NULL), mModel(NULL), mBaseAnimator(NULL), mVisibilityAnimator(NULL), mMaterialAnimator(NULL), mNextBaseAnim(-1), mNextBaseAnimBlend(0), mNextMaterialAnim(-1), mCenterNode(-1), mFrontTilt(0), mBackTilt(0), mIsBasePlaying(false), mIsVisibilityPlaying(false), mIsMaterialPlaying(false) {}
    virtual void loadModel(const sead::SafeString& name); // 001FEFBC v00
    virtual void playAnim(s32 index, s32 blendFrame); // 001FE9E4 v04
    virtual bool createAnimators(DemoAnimList* anims); // 001FEA80 v08
    virtual EventPlayer* getEventPlayer(); // 001FF224 v0C
    bool createModel(const sead::SafeString& name); // 001FE834
    void setBaseAnimSpeed(f32 speed); // 001FE928
    void playMaterialAnim(s32 index, s32 frame); // 001FE944
    void playVisibilityAnim(s32 index); // 001FEA20
    void setVisible(bool isVisible); // 001FEA74

    ModelResource* mResource; // 4
    ActorModel* mModel; // 8
    Animator* mBaseAnimator; // C
    Animator* mVisibilityAnimator; // 10
    Animator* mMaterialAnimator; // 14
    s32 mNextBaseAnim; // 18
    s32 mNextBaseAnimBlend; // 1C
    s32 mNextMaterialAnim; // 20
    s32 mCenterNode; // 24
    s32 mFrontTilt; // 28
    s32 mBackTilt; // 2C
    bool mIsBasePlaying; // 30
    bool mIsVisibilityPlaying; // 31
    bool mIsMaterialPlaying; // 32
    u8 unk33[0x1];
};
