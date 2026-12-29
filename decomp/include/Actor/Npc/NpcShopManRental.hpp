#pragma once

#include "Actor/Npc/NpcShopManRentalBase.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "Scene/FilterFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcBirdLift;
class NpcShopManRental;
struct S_0047A72C_1F4;
struct S_0047A72C_1F4_1C;
struct S_0047A72C_1F4_1C_0;
struct S_0047A72C_1F4_1C_0_10;
struct S_0047A72C_1F8;
struct S_0047A72C_1F8_1C;
struct S_0047A72C_1F8_1C_0;
struct S_0047A72C_1F8_1C_0_10;
struct S_0047A72C_218;

// 0x20 bytes, as far as is known
struct S_0047A72C_1F8
{
    u8 unk0[0x1c];
    S_0047A72C_1F8_1C* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0047A72C_1F8_1C
{
    S_0047A72C_1F8_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0047A72C_1F8_1C_0
{
    u8 unk0[0x10];
    S_0047A72C_1F8_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_0047A72C_1F8_1C_0_10
{
    u8 unk0[0x48];
};

// 0x20 bytes, as far as is known
struct S_0047A72C_1F4
{
    u8 unk0[0x1c];
    S_0047A72C_1F4_1C* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0047A72C_1F4_1C
{
    S_0047A72C_1F4_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0047A72C_1F4_1C_0
{
    u8 unk0[0x10];
    S_0047A72C_1F4_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_0047A72C_1F4_1C_0_10
{
    u8 unk0[0x48];
};

// 0x81 bytes, as far as is known
struct S_0047A72C_218
{
    u8 unk0[0x80];
    u8 unk80; // 80
};

// Ravio, who rents out and later sells the items in Link's house.
// 0xa88 bytes
class NpcShopManRental : public NpcShopManRentalBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_ShopBaseWait = 5,
        cState_EvOpenStart = 6,
        cState_EvOpenSurprise = 7,
        cState_EvOpenApproachPlayer = 8,
        cState_EvOpenLookAtPlayer = 9,
        cState_EvAppearStart = 10,
        cState_ItemSaleWait = 11,
        cState_ItemSaleMove = 12,
    };

    SEAD_RTTI_OVERRIDE(NpcShopManRental, NpcShopManRentalBase);
    NpcShopManRental(ActorParam* param); // 003137A4
    ~NpcShopManRental(); // 003141FC
    virtual void init(); // 00311C60 v14
    virtual void onEventCalc(Event* event); // 00312714 v28
    virtual bool updateTalkAction(s32 action); // 00311B84 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00311C94 v58
    virtual void onSpeakStart(); // 006530C8 v64
    virtual void warpToRail(s32 rail, s32 isAtEnd); // 00311BBC v78
    virtual void updateNpc(); // 00311DE0 v90
    virtual bool isRentalHalfPrice(); // 00311E84 vB0
    bool updateGoodsTalkAction(s32 action); // 00312018
    s32 checkGoodsTalkBranch(s32 branch); // 003125C8
    NpcBirdLift* getBird(); // 00312754
    bool updateAppearTalkAction(s32 action); // 00312CA0
    bool updateOpenTalkAction(s32 action); // 00313418
    bool updateWait(bool looksAtPlayer); // 006262BC
    void enterWait(); // 00626610
    void startEventState(); // 00626A48
    void executeWait(); // 00626BCC
    bool canPay(bool isSale); // 00652CD0
    void updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental); // 00652E10
    void openItemTutorial(s32 item); // 00652F28
    bool updateGetDemo(); // 00652F8C
    bool closeItemTutorial(); // 00652FBC
    void pay(bool isSale); // 006530A4
    void enterWalk(); // 006266B0
    void executeWalk(); // 00626BDC
    void enterEvent(); // 00626838
    void executeEvent(); // 00625F3C
    void enterEventEnd(); // 00626A60
    void executeEventEnd(); // 00626558
    void exitEventEnd(s32 next); // 00626A5C
    void enterHide(); // 006265C4
    void executeHide(); // 00626BC8
    void exitHide(s32 next); // 0062659C
    void enterShopBaseWait(); // 00653098
    void executeShopBaseWait(); // 00652FB8
    void enterEvOpenStart(); // 00312C30
    void executeEvOpenStart(); // 00311ED8
    void enterEvOpenSurprise(); // 00313224
    void executeEvOpenSurprise(); // 00312B54
    void enterEvOpenApproachPlayer(); // 00313398
    void executeEvOpenApproachPlayer(); // 003132B8
    void enterEvOpenLookAtPlayer(); // 00313368
    void executeEvOpenLookAtPlayer(); // 003131A4
    void enterEvAppearStart(); // 00313150
    void executeEvAppearStart(); // 0031280C
    void enterItemSaleWait(); // 0031313C
    void executeItemSaleWait(); // 00312420
    void enterItemSaleMove(); // 00313128
    void executeItemSaleMove(); // 003121B0

    FilterFade mFade; // 9D8
    s32 mBirdId; // A10
    sead::Vector3f mSurprisePosition; // A14
    sead::Vector3f mSalePosition; // A20
    f32 mAppearOffset; // A2C
    u16 mStateWaitFrames; // A30
    u16 mAppearWaitFrames; // A32
    u16 mCameraWaitFrames; // A34
    u8 mEventKind; // A36
    bool mIsRentalGetDemo; // A37
    bool mHasAppeared; // A38
    bool mAreItemsBack; // A39
    bool mIsSale; // A3A
    bool mHasSoldAll; // A3B
    bool mIsAtSalePosition; // A3C
    u8 unkA3D[0x3];
    CameraRequest mCameraRequest; // A40
    sead::Vector3f mCameraAt; // A48
    CameraParam mCameraParam; // A54
    f32 mCameraFrame; // A80
    f32 mCameraDistance; // A84
};

f32 calcEaseRate(f32 frame, f32 start, f32 end, f32 accelFrames, f32 decelFrames); // 004BDFFC

extern sead::SafeString sRentalItemLabel;
extern sead::SafeString sNpcShopManRentalSurpriseAnimNames[2];
extern f32 sNpcShopManRentalAppearOffsetY;
extern f32 sNpcShopManRentalAppearOffsetZ;
extern sead::Vector3f sNpcShopManRentalAppearCameraAt;
extern sead::Vector3f sNpcShopManRentalSoldOutShadowScale;
