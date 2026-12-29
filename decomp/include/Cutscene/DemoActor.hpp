#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Cutscene/DemoActorBase.hpp"
#include "Cutscene/DemoActor_34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class DemoAnimList;
class ModelResource;
class ShadowVolume;
class SoundSource;

// An actor of a cutscene; when the camera is steep it is tilted, by one angle when it faces the viewer and by another when it faces away.
// 0x138 bytes, as far as is known
class DemoActor : public DemoActorBase, public DemoActor_34
{
public:
    DemoActor(); // 004F17F8
    ~DemoActor(); // 004F196C
    virtual sead::Matrix34f* getJointMatrix(const char* name); // v10
    virtual sead::Matrix34f* getEventMatrix(); // 00589F18 v14
    virtual sead::Vector3f* getEventScale(); // 00589EF8 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    bool createBaseAnimator(DemoAnimList* anims); // 001FEC30
    bool createVisibilityAnimator(DemoAnimList* anims); // 001FEE18
    bool createTransAnimator(DemoAnimList* anims); // 004F0B30
    void createEventPlayer(const sead::SafeString& demoName, const sead::SafeString& actorName); // 004F0678
    void updateFade(); // 004F076C
    void update(); // 004F1310
    void updateAfterImage(const sead::Vector3f& position, const sead::Vector3f& direction); // 004F1164
    sead::Matrix34f* getNodeMatrix(s32 node); // 0053085C
    void setShadowVisible(bool isVisible); // 002C349C
    void createShadowVolume(s32 shape, sead::Vector3f* size); // 004F0810
    bool createTransModel(ModelResource* resource); // 004F0930
    void fadeAfterImage(); // 004F1108
    void startFade(s32 frameNum, f32 start, f32 end); // 004F0AD4
    virtual void playAnim(s32 index, s32 blendFrame); // 004F0864
    virtual EventPlayer* getEventPlayer(); // 004F1308

    ShadowVolume* mShadowVolume; // 38
    SoundSource* mSoundSource; // 3C
    ActorModel* mTransModel; // 40
    Animator* mTransAnimator; // 44
    sead::Vector3f mPosition; // 48
    sead::FixedSafeString<30> mEventPlayerName; // 54
    sead::FixedSafeString<30> mSoundPrefix; // 80
    EventPlayer mEventPlayer; // AC
    xlink::HandleELink mAfterImage; // EC
    SoundSourceFactory mSoundSourceFactory; // F4
    u32 mTransAnimMask; // 110
    s32 mTransNode; // 114
    f32 mScale; // 118
    bool mIsTransPlaying; // 11C
    bool mFollowsTransNode; // 11D
    u8 unk11E[0x2];
    f32 mFadeStart; // 120
    f32 mFadeEnd; // 124
    f32 mFade; // 128
    s32 mFadeFrameNum; // 12C
    s32 mFadeFrame; // 130
    bool mIsFading; // 134
    u8 unk135[0x3];
};
