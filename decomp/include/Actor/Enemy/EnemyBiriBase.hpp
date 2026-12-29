#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriDelegate.hpp"
#include "Actor/Enemy/EnemyBiriType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyBiriBase;
class EnemyDamage;
class EnemyParam;
class HitAttr;
class HitInfo;
struct S_00202014_;
struct S_00202014_1C;
struct S_00276890;
struct S_00276890__328;
struct S_00276890__32C;
struct S_C_006D24AC_8BC;
struct S_C_006D24AC_8C8;
struct S_C_006D24AC_8DC;
struct S_C_006D24AC_8F4;
struct S_C_006D24AC_8FC;
struct S_C_006D24AC_918;

// 0x4 bytes, as far as is known
struct S_C_006D24AC_8DC
{
    u8 unk0[0x4];
};

// 0x5a bytes, as far as is known
struct S_00276890
{
    u8 unk0[0x54];
    s16 unk54; // 54
    u8 unk56[0x2];
    u8 unk58; // 58
    u8 unk59[0x1];
};

// 0x4 bytes, as far as is known
struct S_00276890__328
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_00202014_1C
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x4 bytes, as far as is known
struct S_C_006D24AC_8C8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D24AC_918
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006D24AC_8FC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006D24AC_8F4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006D24AC_8BC
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00276890__32C
{
    S_00276890__32C* unk0; // 0
    sead::ListNode unk4; // 4
};

// What a kind of enemy tells the constructor of EnemyBase.
// 0x48 bytes, as far as is known
class EnemyParam
{
public:
    EnemyParam(const sead::SafeString& resourceName, s32 flags, s32 modelFlags, s32 modelIndex, EnemyShapeIndices* shapes, s32 partFlags); // 004FC5F8
    EnemyParam(s32 flags, s32 modelFlags, s32 modelIndex, s32 resourceIndex, EnemyShapeIndices* shapes, s32 partFlags); // 004FC6FC

    s32 mFlags; // 0
    s32 mModelFlags; // 4
    s32 mModelIndex; // 8
    s32 mResourceIndex; // C
    EnemyShapeIndices mShapes; // 10
    u8 unk15[0x3];
    sead::FixedSafeString<32> mResourceName; // 18
    s32 mPartFlags; // 44
};

// 0x30 bytes, as far as is known
struct S_00202014_
{
    u8 unk0[0x2c];
    u16 unk2C; // 2C
    u16 unk2E; // 2E
};

// All kinds of Biri and Bari; a Bari splits into two Biri when it dies, the Gigabari into 16 Katabiri.
// 0x940 bytes
class EnemyBiriBase : public EnemyBiriType
{
public:
    enum State {
        cState_Walk = 0,
        cState_Appear = 1,
        cState_Appear2 = 2,
        cState_Ready = 3,
        cState_Spark = 4,
        cState_After = 5,
        cState_Reaction = 6,
        cState_Die = 7,
        cState_Check = 8,
        cState_PreAppeal = 9,
        cState_PostAppeal = 10,
    };

    EnemyBiriBase(ActorParam* param, EnemyParam* enemyParam); // 00202014
    ~EnemyBiriBase(); // 00202C08
    virtual void calc(); // 002015EC v1C
    virtual f32 getAttackRate(bool isFirst); // 00530874 v50
    virtual f32 getDamageRate(HitInfo* hit); // 00200E34 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00201388 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0020120C v60
    virtual void onFocusStart(); // 004FC158 v6C
    virtual void onFocusEnd(); // 004FB3F8 v70
    virtual EnemyBase* onFocusPrepare(); // 004FB038 v74
    void enterWalk(); // 002009A8
    void updateWobble(); // 00200D84
    bool onCollide(ContactInfo* contact); // 00201D4C
    void executeWalk(); // 00201DD8
    void enterAppear(); // 00200EBC
    void executeAppear(); // 002007F0
    void enterAppear2(); // 0020105C
    void executeAppear2(); // 00200978
    void enterReady(); // 00200B8C
    void executeReady(); // 0020055C
    void enterSpark(); // 00200C28
    void executeSpark(); // 0020062C
    void enterAfter(); // 00200A94
    void executeAfter(); // 00200370
    void enterReaction(); // 002010A8
    void executeReaction(); // 00200A3C
    void enterDie(); // 002009A0
    void executeDie(); // 00201838
    void enterCheck(); // 00200B60
    void executeCheck(); // 0020045C
    void enterPreAppeal(); // 00201150
    void executePreAppeal(); // 00200D44
    void enterPostAppeal(); // 002011B4
    void executePostAppeal(); // 00201018

    Timer mWalkTimer; // 8BC
    Timer mStateTimer; // 8C8
    s32 mTargetMoveAngle; // 8D4
    s32 mMoveAngle; // 8D8
    StateMachine<EnemyBiriBase> mStateMachine; // 8DC
    EnemyBiriDelegate mOwnCollisionDelegate; // 900
    HitAttr* mSparkHitAttr; // 910
    bool mIsReturning; // 914
    u8 unk915[0x3];
    Timer mAppearTimer; // 918
    sead::Vector3f mAppearVelocity; // 924
    bool mIsSplit; // 930
    u8 unk931[0x3];
    s32 mRemainingNum; // 934
    s32 mWobbleFrames; // 938
    bool mIsFocused; // 93C
    bool mNeedsFocus; // 93D
    u8 unk93E[0x2];
};

inline EnemyBiriBase::~EnemyBiriBase()
{

}

extern s32 cActorId_EnemyBiri;
extern s32 cActorId_EnemyBari;
extern s32 cActorId_EnemyKatabiri;
extern s32 cActorId_EnemyKatabari;
extern s32 cActorId_EnemyGigabari;
extern sead::SafeString sEnemyBiriAnimNames[9];
extern sead::Vector3f sEnemyBariExtraOffset;
extern sead::Vector3f sEnemyGigabariExtraOffset;
