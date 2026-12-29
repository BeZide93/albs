#pragma once

#include "Actor/ActorBase.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorModel;
class ActorParam;
class ActorProfile;
class Animator;
class Collider;
class CollisionShape;
class CommandWriter;
class ContactFlags;
class ContactInfo;
class EffectCreateArg;
class HitAttr;
class HitInfo;
class ModelCreateArg;
class RotationTracker;
struct S_0014E138;
struct S_0014E2A0_;
struct S_0014E76C;
struct S_0014E76C_9B8;
struct S_001501C8_0;
struct S_001501C8_20;
struct S_001501C8_50;
struct S_001501C8_50_4;
struct S_001501C8_50_4_30;
struct S_001501C8_50_4_30_24;
struct S_0036D100;
struct S_0036D100_;
struct S_0036D100_0;
struct S_004CFF28;
struct S_00521080;
struct S_0052782C;
struct S_0054DD54;
class Shadow;
class SoundHandle;
class SoundSource;
class SoundSourceFactory;

// 0x4 bytes, as far as is known
class ContactFlags
{
public:
    s32 mFlags; // 0
};

// 0x18 bytes, as far as is known
class EffectCreateArg
{
public:
    sead::SafeString mName; // 0
    sead::Vector3f* mPosition; // 8
    sead::Vector3f* mScale; // C
    s32 mMaterial; // 10
    s32 mStateNum; // 14
};

// 0x14 bytes, as far as is known
struct S_001501C8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xa34 bytes, as far as is known
struct S_0014E76C
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x14];
    s32 unk3FC; // 3FC
    s32 unk400; // 400
    s32 unk404; // 404
    u8 unk408[0x194];
    s32 unk59C; // 59C
    u8 unk5A0[0x344];
    s32 unk8E4; // 8E4
    u8 unk8E8[0x21];
    u8 unk909; // 909
    u8 unk90A[0x7];
    u8 unk911; // 911
    u8 unk912[0xa6];
    S_0014E76C_9B8* unk9B8; // 9B8
    u8 unk9BC[0x74];
    u8 unkA30; // A30
    u8 unkA31[0x3];
};

// 0x8 bytes, as far as is known
struct S_0014E76C_9B8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0036D100_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x38 bytes, as far as is known
struct S_0036D100
{
    S_0036D100_0* unk0; // 0
    s32 unk4; // 4
    sead::Matrix34f unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001501C8_20
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0036D100_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001501C8_50
{
    u8 unk0[0x4];
    S_001501C8_50_4* unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_001501C8_50_4
{
    u8 unk0[0x30];
    S_001501C8_50_4_30* unk30; // 30
};

// 0x28 bytes, as far as is known
struct S_001501C8_50_4_30
{
    u8 unk0[0x24];
    S_001501C8_50_4_30_24* unk24; // 24
};

// 0x8 bytes, as far as is known
struct S_001501C8_50_4_30_24
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_004CFF28
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00521080
{
    s32 unk0; // 0
};

// 0x63 bytes, as far as is known
struct S_0054DD54
{
    u8 unk0[0x62];
    u8 unk62; // 62
};

// 0x5f bytes, as far as is known
struct S_0014E138
{
    u8 unk0[0x5e];
    u8 unk5E; // 5E
};

// 0x10 bytes, as far as is known
struct S_0014E2A0_
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x38 bytes, as far as is known
struct S_0052782C
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// Everything the game places in a room and that has a position: movement, collision, sounds, model and animations.
// 0x40c bytes
class Actor : public ActorBase, public EventPlayerHost
{
public:
    SEAD_RTTI_OVERRIDE(Actor, ActorBase);
    Actor(ActorParam* param); // 00150E40
    ~Actor(); // 001510A4
    virtual void onReady(); // 0014E5FC v08
    virtual bool preCalc(); // 0014DDEC v18
    virtual void postCalc(s32 result); // 0014E138 v20
    virtual bool isInRange(); // 0014F794 v34
    virtual bool calcOutOfRange(); // 0014E8FC v38
    virtual void createEventPlayer(); // 002C40D8 v3C
    virtual void initModelMaterial(); // 0014FD48 v40
    virtual void setModelMaterial(s32 material, s32 kind); // 0014E818 v44
    virtual sead::SafeString* getEventPlayerName(); // 00521028 v48
    void recordContact(ContactFlags* flags, ContactInfo* contact); // 0014D9D8
    s32 playSEAt(const sead::SafeString& name, sead::Vector3f* position, SoundHandle* handle); // 0014DBF4
    void resumeSounds(); // 0014DD84
    bool checkHitInRoom(CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr); // 0014E2A0
    ActorModel* createModel(ModelCreateArg* arg, bool isMain); // 0014E398
    ActorModel* createModel(s32 type, s32 resourceKind, s32 index, bool isMain, u8 a5, u8 a6); // 0014E428
    void pauseSounds(); // 0014E460
    void setDirections(s32 angle); // 0014E4B0
    bool playOnSoundSource(const sead::SafeString& name, const sead::SafeString& baseName, bool isChanged, SoundHandle* handle); // 0014E670
    Animator* createAnimator(s32 num, bool isMain); // 0014E904
    void updateDirections(); // 0014EB3C
    void dropItem(sead::Vector3f* position, s32 a2, s32 table); // 0014EC00
    s32 moveAndCollide(sead::Vector3f* offset, s32 codeMask, f32 radius); // 0014EEB8
    s32 moveAndCollide(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius); // 0014EEC8
    void clearContacts(); // 0014F0B0
    s32 resolveSEName(const sead::SafeString& name, bool* isChanged); // 0014F0F8
    void checkHit(CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr); // 0014F510
    bool checkHitInRoom(sead::Vector3f* correction, CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr); // 0014FA44
    void setVelocity(s32 angle, f32 speed); // 0014FAFC
    void setHitAttr(Collider* collider); // 0014FC94
    void dropItemAt(sead::Vector3f* offset, s32 a2); // 0014FD6C
    void checkGroundMaterial(ActorModel* model); // 001501C8
    void setHitAttr(Collider* collider, HitAttr* hitAttr); // 00150688
    bool onContact(ContactInfo* contact); // 001507A8
    bool playSE2(const sead::SafeString& name, SoundHandle* handle); // 001507D8
    void stopSE(const sead::SafeString& name, s32 fadeFrames); // 001509A4
    bool playSE(const sead::SafeString& name, SoundHandle* handle); // 00150A84
    bool playSENum(const sead::SafeString& name, sead::Vector3f* position, s32 num, SoundHandle* handle); // 00150CD0
    bool hasCameraFocusOnFlag(); // 0029822C
    void createReactInvalidEffect(sead::Vector3f* position); // 002AE72C
    void createReactCutEffect_002B1510(sead::Vector3f* position, f32 distance); // 002B1510
    void createReactCutEffect(sead::Vector3f* position, f32 distance); // 002B1514
    bool touchesWater(); // 00520ED8
    bool touchesValley(); // 00520EE4
    bool isPlayingSE(const sead::SafeString& name); // 00520EF0
    void getMove(sead::Vector3f* out, sead::Vector3f* position); // 00520F54
    void getTurn(s32* angle); // 00520FA8
    bool isInWater(); // 00520FF8
    bool isRoomActive(); // 00521004
    bool isOnWall(); // 00521018
    bool isOnGround(); // 00521064
    bool touchesLava(); // 00521074
    bool isPlayerId(s32* id); // 00521080
    s32 getAngleToPlayer(); // 00521184
    bool isFallenOut(); // 005211A0
    bool isPlayerInRange(f32 distance, f32 offsetY); // 005211BC
    Shadow* createShadow(s32 index); // 0054D89C
    CollisionShape* createShape(s32 index); // 0054D964
    HitAttr* getHitAttr(s32 index); // 0054DDF4
    f32 getShapeHalfSize(s32 index, s32 axis); // 0054DE3C
    s32 getActorId(); // 00588BE4
    bool playSEFollowing(const sead::SafeString& name, SoundHandle* handle); // 0014E500
    bool playSE2(s32 soundId, SoundHandle* handle); // 001508C0
    bool playSE(s32 soundId, SoundHandle* handle); // 00150C80
    void reflectWeapon(ContactInfo* contact, s32 hitFlags); // 0014E9A0
    void createSoundSourceFactory(bool isForced); // 0014E868
    bool turnTo(sead::Vector3f* target, s32 maxTurn, f32 rate); // 0014FB58
    s32 getFreezeFrames(); // 002ACDFC
    s32 moveAndCollide2(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius); // 0014F5A8
    s32 moveAndCollideMore(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius); // 0014FFEC
    s32 moveAndCollideMore2(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius); // 001503F4
    F3 getShapeHalfSizes(s32 index); // 004F93D8
    static sead::Vector3f* getPlayerPosition(); // 00520FC0
    static bool isPlayerScaled(); // 00520FD4
    f32 getPlayerDistanceSq(); // 00521298
    ActorModel* createModelByName(const sead::SafeString& name, s32 a2, s32 a3, bool isEventModel, u8 a5, u8 a6); // 0014E338
    void addSoundSource(SoundSource* source); // 0014E640
    s32 getModelGroundMaterial(); // 001505D0
    s32 getModelGroundKind(); // 001506F8
    void stopSE(s32 soundId, s32 fadeFrames); // 00150A20
    f32 getStartDistanceSqXZ(); // 00521274
    f32 getPlayerDistanceSq_00521238(); // 00521238
    void playDamageEffects(HitInfo* hit, sead::Vector3f* position); // 002B1740

    EventPlayer mEventPlayer; // 324
    Actor* unk364; // 364
    sead::Vector3f mPrevPosition; // 368
    sead::Vector3f mForward; // 374
    sead::Vector3f mSide; // 380
    bool mTouchesValley; // 38C
    bool mTouchesWater; // 38D
    bool mTouchesLava; // 38E
    bool mIsInWater; // 38F
    s8 unk390; // 390
    bool mCalcsOutOfRange; // 391
    u8 mGroundMaterial; // 392
    u8 mWallMaterial; // 393
    u8 mGroundKind; // 394
    u8 mReflectCooldown; // 395
    u8 mShieldCooldown; // 396
    u8 mContactOptions; // 397
    s32 mTouchedCodes; // 398
    ContactFlags mContactFlags; // 39C
    HitAttr* mHitAttr; // 3A0
    HitAttr* mDefaultHitAttr; // 3A4
    RotationTracker* mRotationTracker; // 3A8
    f32 mViewDistanceSq; // 3AC
    f32 mMinHeightDiff; // 3B0
    f32 mMaxHeightDiff; // 3B4
    s32 mCollisionMask; // 3B8
    ContactDelegate mDefaultContactDelegate; // 3BC
    u8 unk3CC; // 3CC
    bool mIsSoundPaused; // 3CD
    u8 unk3CE; // 3CE
    u8 unk3CF[0x1];
    sead::Vector3f mPosition; // 3D0
    sead::Vector3f mVelocity; // 3DC
    s32 mAngle; // 3E8
    ContactDelegate* mContactDelegate; // 3EC
    SoundSource* mFrameSoundSource; // 3F0
    SoundSource* mSoundSource; // 3F4
    sead::ListImpl mSoundSources; // 3F8
    s32 mSoundSourcesOffset; // 404
    SoundSourceFactory* mSoundSourceFactory; // 408
};

ActorModel* createActorModel(ActorProfile* profile, s32 type, s32 resourceKind, s32 index, u8 a5, u8 a6); // 0014DF18
s32 func_0014E76C(S_0014E76C* a0, const sead::SafeString& a1, SoundHandle* a2); // 0014E76C
bool initCollider(Collider* collider, CollisionShape* shape, HitAttr* hitAttr, s32* ownerId, s16 room, ContactDelegate* delegate, u16 a6); // 0014EB8C
void setModelFrozen(ActorModel* model); // 0014ED58
void resetModelFrozen(ActorModel* model); // 0014F4EC
void createStampHitLight(sead::Vector3f* position); // 0014FAE0
void createSwordHitLight(sead::Vector3f* position, s32 variant); // 0014FC2C
void createMagicBottle(sead::Vector3f* position, s32 a2, s16 room); // 00288224
u8* getIceColor0(); // 002AF830
u8* getIceColor(); // 002AF840
void func_004CFFA4(ActorModel* a0, CommandWriter* a1); // 004CFFA4
Actor* createHeart(sead::Vector3f* position, s16 room); // 004E87D4
s32 selectSpecialDrop(s32 actorId); // 004F059C
s32 selectDrop(u16* rates); // 0055C01C

extern s32 cActorId_ObjHeart;
extern u8 data_006F5C98[];
extern u8 data_006F6C44[];
