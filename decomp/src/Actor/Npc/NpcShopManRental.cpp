#include "Actor/Npc/NpcShopManRental.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcShopManRentalBase.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Hud/MainGameScene.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/DigitalTimer.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemGuide.hpp"
#include "Menu/ItemGuideMask.hpp"
#include "Menu/ItemGuideMode.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/Pin.hpp"
#include "Menu/PinRecord.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Message/ShopTalker.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

extern u8 data_006A0348[];
extern u8 data_006A0352[];
extern s32 sNpcShopManRentalFilterColorGuard;
extern sead::Color4u8 sNpcShopManRentalFilterColor;

void NpcBirdLift::show()
{
    ActorModel* model = mModel;
    if (model) model->setVisible(true);
    Shadow* shadow = mShadow;
    if (!shadow) return;
    shadow->setVisible(true);
}

void NpcBirdLift::hide()
{
    ActorModel* model = mModel;
    if (model) model->setVisible(false);
    Shadow* shadow = mShadow;
    if (!shadow) return;
    shadow->setVisible(false);
}

ItemId ObjRentalItem::getRentalItem(s32 index)
{
    if (index >= 0xA) index = 0;
    return sRentalItems[index];
}

bool NpcShopManRental::updateTalkAction(s32 action)
{
    if (mTalksAboutGoods) return updateGoodsTalkAction(action);
    u8 eventKind = mEventKind;
    if (eventKind == 0) return updateOpenTalkAction(action);
    if (eventKind != 1) return true;
    return updateAppearTalkAction(action);
}

void NpcShopManRental::warpToRail(s32 rail, s32 isAtEnd)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    NpcBase::warpToRail(rail, isAtEnd);
    NpcBirdLift* npcBirdLift = getBird();
    if (npcBirdLift) {
        vector2 = mPosition;
        vector.x = -1.0f;
        vector.y = 2.0f;
        vector.z = 1.0f;
        vector2.setAdd(vector2, vector);
        npcBirdLift->mAngle = mAngle;
        npcBirdLift->mPrevPosition = vector2;
        npcBirdLift->mPosition = vector2;
        npcBirdLift->mHomePosition = vector2;
        npcBirdLift->mTargetPosition = vector2;
    }
}

void NpcShopManRental::init()
{
    NpcBase::init();
    if (mHasSoldAll) {
        Shadow* shadow = mShadow;
        if (shadow) shadow->setScale(&sNpcShopManRentalSoldOutShadowScale);
    }
}

s32 NpcShopManRental::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 boughtNum = 0;
    if (a2 != 4) {
        if (a2 != 3) {
            if (branch != 0) return checkGoodsTalkBranch(branch);
            if (!mAreItemsBack) return 1;
            return 0;
        }
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (branch == 0) {
            s32 itemLevel = sPlayerMgr2->getItemLevel(4);
            if (itemLevel != 0) {
                if (itemLevel == 1) return 1;
                return 2;
            }
        } else if (branch == 1) {
            s32 itemLevel2 = sPlayerMgr2->getItemLevel(0xA);
            if (itemLevel2 != 0) {
                if (itemLevel2 == 1) return 1;
                return 2;
            }
        } else {
            if (branch != 2) return 2;
            s32 itemLevel3 = sPlayerMgr2->getItemLevel(6);
            if (itemLevel3 != 0) {
                if (itemLevel3 == 1) return 1;
                return 2;
            }
        }
        return boughtNum;
    }
    s32 i = boughtNum;
    do {
        ItemId rentalItem = ObjRentalItem::getRentalItem(i);
        if (rentalItem != cItem_Shield) boughtNum = boughtNum + ((u32)sPlayerMgr->getItemLevel(rentalItem) >= 2);
        i++;
    } while (i < 0xA);
    if (boughtNum == 0) return 0;
    if (boughtNum == 1) return 1;
    if ((u32)(boughtNum - 2) > 6) return 3;
    return 2;
}

void NpcShopManRental::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
    if (mHasSoldAll) {
        Shadow* shadow = mShadow;
        if (shadow) shadow->setScale(&sNpcShopManRentalSoldOutShadowScale);
    }
    NpcShopManRentalBase::updateNpc();
}

bool NpcShopManRental::isRentalHalfPrice()
{
    s32 boughtNum = 0;
    s32 i = boughtNum;
    do {
        ItemId rentalItem = ObjRentalItem::getRentalItem(i);
        if (rentalItem != cItem_Shield) boughtNum = boughtNum + ((u32)sPlayerMgr->getItemLevel(rentalItem) >= 2);
        i++;
    } while (i < 0xA);
    return boughtNum == 0 ? 1 : 0;
}

void NpcShopManRental::executeEvOpenStart()
{
    sead::Vector3f direction3;
    sead::Vector3f direction2;
    sead::Vector3f direction;
    f32 z;
    f32 x;
    if (mTalkPhase != 0) {
        updateMove(true);
        updateTalkTarget();
        return;
    }
    direction.setSub(mSurprisePosition, mPosition);
    chaseRate(&mAngle, getAngle(direction.x, direction.z), 0x38E38E3, 0x7FFFFFFF, 0.1f);
    f32 speed = mSpeed;
    direction2.setSub(mSurprisePosition, mPosition);
    f32 x11 = direction2.x;
    f32 y = direction2.y;
    z = direction2.z;
    f32 distance = __builtin_sqrtf(x11 * x11 + y * y + z * z);
    if (distance <= speed) {
        mPosition = mSurprisePosition;
        playAnim(0, -1);
        mTalkPhase++;
        return;
    }
    f32 x17 = 1.0f / distance;
    direction3.x = x11 * x17;
    direction3.y = y * x17;
    direction3.z = z * x17;
    mPosition.setMulAdd(speed, direction3, mPosition);
}

// The events in the talks about goods: showing how an item works, taking it off the shelf, paying, handing it over.
bool NpcShopManRental::updateGoodsTalkAction(s32 action)
{
    bool isClosed;
    ActorMgr* sActorMgr2;
    Actor* goodsActor;
    s32 isSale;
    u8 goods;
    ActorMgr* sActorMgr3;
    Actor* goodsActor2;
    switch (action) {
    case 0:
        mIsRentalGetDemo = true;
        return updateGetDemo();
    case 1: case 2: case 10: case 11:
        return true;
    case 3:
        openItemTutorial(mGoods);
        return true;
    case 4:
        isClosed = closeItemTutorial();
        if (isClosed) return true;
        return false;
    case 5: case 8:
        sActorMgr2 = sActorMgr;
        if (!sActorMgr2) return true;
        goodsActor = sActorMgr2->mTable.findById(mGoodsId);
        if (!goodsActor) return true;
        field<u8>(goodsActor, 0x4CD) = action == 5 ? 2 : 3;
        return true;
    case 6:
        isSale = 1;
        break;
    case 7:
        isSale = 0;
        break;
    case 9:
        mIsRentalGetDemo = false;
        return updateGetDemo();
    case 12:
        pay(mIsSale);
        return true;
    case 13:
        if (mGoods != 8) return true;
        mPrice = 0xA;
        mGoodsTalker.mPrice = 0xA;
        return true;
    case 14:
        goods = mGoods;
        if (goods != 2 && goods != 7) return true;
        mPrice = 0x14;
        mGoodsTalker.mPrice = 0x14;
        return true;
    case 15:
        sActorMgr3 = sActorMgr;
        if (!sActorMgr3) return true;
        goodsActor2 = sActorMgr3->mTable.findById(mGoodsId);
        if (!goodsActor2) return true;
        field<u8>(goodsActor2, 0x4CD) = 1;
        return true;
    default:
        return false;
    }
    mGoodsTalker.mIsSale = isSale;
    return true;
}

void NpcShopManRental::executeItemSaleMove()
{
    s32 b48[7];
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s32 x = bits(playerPosition->x);
    s32 y = bits(playerPosition->y);
    field<s32>(b48, 0x8) = bits(playerPosition->z);
    field<s32>(b48, 0x0) = x;
    field<s32>(b48, 0x4) = y;
    if (!mIsAtSalePosition) {
        f32 x2 = mPosition.x - mSalePosition.x;
        f32 x3 = mPosition.z - mSalePosition.z;
        if (x2 * x2 + x3 * x3 > 4.0f) {
            copy<3>(b48, &mSalePosition);
        } else {
            mIsAtSalePosition = true;
        }
    }
    ((sead::Vector3f*)((s32)b48 + 0xC))->setSub(mPosition, *(sead::Vector3f*)b48);
    s32 angle = getAngle(field<f32>(b48, 0xC), field<f32>(b48, 0x14));
    moveByAngle((sead::Vector3f*)b48, angle, 1.2f);
    chaseRate(&mAngle, angle + (s32)(s32)0x80000000, 0x5B05B05 >> 2, 0x5B05B05, 0.5f);
    field<s32>(b48, 0xC) = mAngle - (angle + (s32)(s32)0x80000000);
    f32 x14 = (f32)(u32)absAngle((s32*)((s32)b48 + 0xC));
    field<s32>(b48, 0x4) = bits(mPosition.y);
    f32 x15 = 1.0f - x14 * 4.656613e-10f;
    f32 x16 = x15 * 0.015f * x15;
    ((sead::Vector3f*)((s32)b48 + 0xC))->setSub(*(sead::Vector3f*)b48, mPosition);
    f32 x21 = field<f32>(b48, 0xC);
    f32 x22 = field<f32>(b48, 0x10);
    f32 x23 = field<f32>(b48, 0x14);
    f32 x24 = __builtin_sqrtf(x21 * x21 + x22 * x22 + x23 * x23);
    if (!(x24 <= x16)) {
        f32 x25 = 1.0f / x24;
        field<f32>(b48, 0xC) = x21 * x25;
        field<f32>(b48, 0x10) = x22 * x25;
        field<f32>(b48, 0x14) = x23 * x25;
        mPosition.setMulAdd(x16, *(sead::Vector3f*)((s32)b48 + 0xC), mPosition);
        if (!mIsAtSalePosition) return;
    } else {
        copy<3>(&mPosition, b48);
        mIsAtSalePosition = true;
    }
    if (!isPlayerInView((s32)(s32)0x80000000, 1.7f, 5.5f)) {
        f32 x33 = mPosition.x - mSalePosition.x;
        f32 x34 = mPosition.z - mSalePosition.z;
        if (x33 * x33 + x34 * x34 <= 4.0f) return;
        ((sead::Vector3f*)((s32)b48 + 0xC))->setSub(mSalePosition, mPosition);
        field<s32>(b48, 0xC) = getAngle(field<f32>(b48, 0xC), field<f32>(b48, 0x14)) - (angle + (s32)(s32)0x80000000);
        if ((f32)(u32)absAngle((s32*)((s32)b48 + 0xC)) * 4.656613e-10f <= 0.4f) return;
    }
    changeState(0xB, 0);
}

void NpcShopManRental::executeItemSaleWait()
{
    sead::Vector3f toPlayer3;
    s32 toPlayer2;
    sead::Vector3f toPlayer;
    f32 x;
    if (!mIsAtSalePosition) {
        changeState(0xC, 0);
        return;
    }
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = getAngle(toPlayer.x, toPlayer.z);
    u8 anim = mAnim;
    if (anim == 0) {
        toPlayer2 = mAngle - playerAngle;
        if ((f32)(u32)absAngle(&toPlayer2) * 4.656613e-10f > 0.7f) playAnim(2, -1);
    } else if (anim == 2 && chaseRate(&mAngle, playerAngle, 0x16C16C1, 0x38E38E3, 0.5f)) {
        playAnim(0, -1);
    }
    if (!isPlayerInView((s32)(s32)0x80000000, 2.0f, 5.5f)) {
        toPlayer3 = mPosition;
        moveByAngle(&toPlayer3, playerAngle, 1.5f);
        f32 x27 = toPlayer3.x - mSalePosition.x;
        f32 x28 = toPlayer3.z - mSalePosition.z;
        if (x27 * x27 + x28 * x28 < 4.0f) changeState(0xC, 0);
    }
}

// Answers the questions of the talks about goods: rented or bought already, enough rupees, which item it is.
s32 NpcShopManRental::checkGoodsTalkBranch(s32 branch)
{
    bool v2;
    switch (branch) {
    case 1:
        if (sPlayerMgr->getItemLevel(ObjRentalItem::getRentalItem(mGoods)) != 1) goto L4E;
        break;
    case 2:
        mIsSale = true;
        if (!canPay(true)) goto L4E;
        break;
    case 3:
        if ((u32)sPlayerMgr->getItemLevel(ObjRentalItem::getRentalItem(mGoods)) < 2) goto L4E;
        break;
    case 4:
        if (mGoods != 1 || !isFlagOn(0)) goto L4E;
        v2 = isFlagOn(1);
        if (!v2) return v2;
        goto L4E;
    case 5:
        mIsSale = false;
        if (!canPay(false)) goto L4E;
        break;
    case 6:
        if (mGoods != 8) goto L4E;
        break;
    case 7:
        if (mGoods != 2) goto L4E;
        break;
    case 8:
        if (mGoods != 7) goto L4E;
        break;
    case 0: default:
        goto L4E;
    }
    return 0;
L4E:;
    v2 = true;
    return v2;
}

void NpcShopManRental::onEventCalc(Event* event)
{
    bool isRentalGetDemo = mIsRentalGetDemo;
    updateShopEvent(event, field<u8>(isRentalGetDemo ? (void*)data_006A0348 : (void*)data_006A0352, mGoods), &sRentalItemLabel, isRentalGetDemo);
}

NpcBirdLift* NpcShopManRental::getBird()
{
    Actor* actor;
    if (mBirdId == 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** found = sActorMgr2->findNextActor(cActorId_NpcBirdLift, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != found) {
                ActorBase* bird = *found;
                if (bird) mBirdId = bird->mId;
                found = sActorMgr2->findNextActor(cActorId_NpcBirdLift, &found[1]);
            }
        }
    }
    ActorMgr* sActorMgr3 = sActorMgr;
    if (sActorMgr3) {
        actor = sActorMgr3->mTable.findById(mBirdId);
        if (actor) return (NpcBirdLift*)actor;
    }
    actor = NULL;
    return (NpcBirdLift*)actor;
}

void NpcShopManRental::executeEvAppearStart()
{
    sead::Vector3f direction;
    sead::Vector3f cameraPosition;
    sead::Matrix34f offsetMatrix;
    sead::Matrix34f cameraMatrix;
    sead::Vector3f cameraAt;
    sead::Vector3f offset;
    f32 x19;
    f32 x2;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        f32 z = mCameraAt.z;
        f32 step = (-5.0f - z) * 0.02f;
        if (!(step > 0.0f)) step = -step;
        if (step < 0.01f) {
            step = 0.01f;
        } else if (step > 3.40282347e38f) {
            step = 3.40282347e38f;
        }
        s32 isDone = 0;
        if (!(z < -5.0f)) {
            if (!(z > -5.0f)) goto L37;
            x2 = z - step;
            if (!(x2 <= -5.0f) && !(x2 > z)) goto L36;
        } else {
            x2 = z + step;
            if (!(-5.0f <= x2) && !(z > x2)) goto L36;
        }
        mCameraAt.z = -5.0f;
        goto L37;
    L36:;
        mCameraAt.z = x2;
    L37:;
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera) camera->updateMove(&mCameraRequest, &mCameraAt, &mCameraParam);
        u16 appearWaitFrames = mAppearWaitFrames;
        if (appearWaitFrames != 0) {
            mAppearWaitFrames = appearWaitFrames - 1;
            return;
        }
        show(true);
        sead::Vector3f* position = sCameraMgr2->getPosition();
        f32 x7 = position->x;
        f32 y = position->y;
        cameraPosition.z = position->z;
        cameraPosition.x = x7;
        cameraPosition.y = y;
        sead::Vector3f* at = sCameraMgr2->getAt();
        f32 x8 = at->x;
        f32 y2 = at->y;
        cameraAt.z = at->z;
        cameraAt.x = x8;
        cameraAt.y = y2;
        direction.setSub(cameraAt, cameraPosition);
        f32 x13 = direction.x;
        f32 z2 = direction.z;
        f32 y3 = direction.y;
        s32 cameraAngle = getAngle(x13, z2);
        s32 cameraAngleX = getAngle(y3, __builtin_sqrtf(x13 * x13 + z2 * z2));
        mAngleX = cameraAngleX;
        mAngle = cameraAngle + (s32)(s32)0x80000000;
        mPosition = cameraPosition;
        makeRotation(&cameraMatrix, cameraAngleX, cameraAngle, 0);
        f32 appearOffset = mAppearOffset;
        f32 appearStep = (-0.3f - appearOffset) * 0.2f;
        if (!(appearStep > 0.0f)) appearStep = -appearStep;
        if (appearStep < 0.01f) {
            appearStep = 0.01f;
        } else if (appearStep > 3.40282347e38f) {
            appearStep = 3.40282347e38f;
        }
        if (!(appearOffset < -0.3f)) {
            if (!(appearOffset > -0.3f)) {
                isDone = 1;
                goto L9D;
            }
            x19 = appearOffset - appearStep;
            if (!(x19 <= -0.3f) && !(x19 > appearOffset)) goto L9C;
        } else {
            x19 = appearOffset + appearStep;
            if (!(-0.3f <= x19) && !(appearOffset > x19)) goto L9C;
        }
        isDone = 1;
        mAppearOffset = -0.3f;
        goto L9D;
    L9C:;
        mAppearOffset = x19;
    L9D:;
        f32 appearOffset2 = mAppearOffset;
        f32 sNpcShopManRentalAppearOffsetY2 = sNpcShopManRentalAppearOffsetY;
        f32 sNpcShopManRentalAppearOffsetZ2 = sNpcShopManRentalAppearOffsetZ;
        offsetMatrix.m[0][0] = 1.0f;
        offsetMatrix.m[0][1] = 0.0f;
        offsetMatrix.m[0][2] = 0.0f;
        offsetMatrix.m[1][0] = 0.0f;
        offsetMatrix.m[1][1] = 1.0f;
        offsetMatrix.m[1][2] = 0.0f;
        offsetMatrix.m[2][0] = 0.0f;
        offsetMatrix.m[2][1] = 0.0f;
        offsetMatrix.m[2][2] = 1.0f;
        offsetMatrix.m[0][3] = appearOffset2;
        offsetMatrix.m[2][3] = sNpcShopManRentalAppearOffsetZ2;
        offsetMatrix.m[1][3] = sNpcShopManRentalAppearOffsetY2;
        multiplyMatrix(&cameraMatrix, &cameraMatrix, &offsetMatrix);
        offset.x = cameraMatrix.m[0][3];
        offset.y = cameraMatrix.m[1][3];
        offset.z = cameraMatrix.m[2][3];
        mPosition.setAdd(mPosition, offset);
        if (isDone == 0) return;
    }
    u16 stateWaitFrames = mStateWaitFrames;
    if (stateWaitFrames != 0) {
        mStateWaitFrames = stateWaitFrames - 1;
    } else {
        mHasAppeared = true;
    }
}

void NpcShopManRental::executeEvOpenSurprise()
{
    if (mTalkPhase == 0) {
        u16 stateWaitFrames = mStateWaitFrames;
        if (stateWaitFrames != 0) {
            mStateWaitFrames = stateWaitFrames - 1;
        } else {
            playAnim(6, -1);
            NpcBirdLift* bird = getBird();
            if (bird) bird->playAnimByName(sNpcShopManRentalSurpriseAnimNames[1]);
            mTalkPhase++;
        }
    } else {
        chaseRate(&mPosition, mSurprisePosition, 0.5f, 0.03f, 3.40282347e38f);
        if (mAnim == 6 && isAnimEnd()) playAnim(7, -1);
    }
}

void NpcShopManRental::enterEvOpenStart()
{
    f32 x;
    playAnim(3, -1);
    mSurprisePosition = mPosition;
    mSurprisePosition.x -= 0.1f;
    mSurprisePosition.z += 1.0f;
    mSpeed = 0.01f;
}

// The events of the first meeting: the player loses both items, the camera moves off, the keeper leans into the picture.
bool NpcShopManRental::updateAppearTalkAction(s32 action)
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    bool hasAppeared;
    MainCamera* camera2;
    f32 rate;
    sead::Vector3f* playerPosition2;
    f32 x27;
    f32 y2;
    CameraMgr* sCameraMgr3;
    CameraMgr* sCameraMgr2;
    MainCamera* camera4;
    u16 talkActionStep;
    MenuMgr* sMenuMgr2;
    f32 x;
    f32 y;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    switch (action) {
    case 0:
        if (!sPlayerMgr2) return true;
        sPlayerMgr2->clearItemSlots();
        return true;
    case 1:
        sCameraMgr2 = sCameraMgr;
        if (!sCameraMgr2) return true;
        talkActionStep = mTalkActionStep;
        if (talkActionStep == 0) {
            if (mCameraWaitFrames == 0xAF) {
                mCameraFrame = 0.0f;
                MainCamera* camera = sCameraMgr2->mCamera;
                if (!camera) goto L6A;
                mCameraParam.mFovy = sCameraParams[69].mFovy;
                mCameraParam.mAngleX = sCameraParams[69].mAngleX;
                mCameraParam.mAngleY = sCameraParams[69].mAngleY;
                mCameraParam.mDistance = sCameraParams[69].mDistance;
                mCameraParam.mStereoParam = sCameraParams[69].mStereoParam;
                mCameraParam.mAtOffset = sCameraParams[69].mAtOffset;
                mCameraParam.mStartFrames = sCameraParams[69].mStartFrames;
                mCameraParam.mEndFrames = sCameraParams[69].mEndFrames;
                mCameraDistance = mCameraParam.mDistance;
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                x = playerPosition->x;
                y = playerPosition->y;
                mCameraAt.z = playerPosition->z;
                mCameraAt.x = x;
                mCameraAt.y = y;
                mCameraAt.x -= 1.5f;
                mCameraAt.z -= 1.0f;
                mCameraAt.y += 1.0f;
                vector.x = -1.0f;
                vector.y = 0.0f;
                vector.z = -1.0f;
                camera->moveTo(&mCameraRequest, &mCameraAt, &mCameraParam, 0, 0, &vector);
            }
            if (mCameraWaitFrames == 0) {
                FilterMgr* sFilterMgr2 = sFilterMgr;
                if (sFilterMgr2) sFilterMgr2->endExtraFilter(0x12C);
                hide();
                NpcBirdLift* bird = getBird();
                if (!bird) goto L9B;
                bird->hide();
                goto L9B;
            }
        L6A:;
            mCameraWaitFrames--;
            hasAppeared = false;
            break;
        }
        if (talkActionStep != 1) {
            if (talkActionStep != 2) return false;
            mHasAppeared = false;
            MainCamera* camera3 = sCameraMgr2->mCamera;
            if (camera3) {
                mCameraParam.mFovy = sCameraParams[38].mFovy;
                mCameraParam.mAngleX = sCameraParams[38].mAngleX;
                mCameraParam.mAngleY = sCameraParams[38].mAngleY;
                mCameraParam.mDistance = sCameraParams[38].mDistance;
                mCameraParam.mStereoParam = sCameraParams[38].mStereoParam;
                mCameraParam.mAtOffset = sCameraParams[38].mAtOffset;
                mCameraParam.mStartFrames = sCameraParams[38].mStartFrames;
                mCameraParam.mEndFrames = sCameraParams[38].mEndFrames;
                mCameraAt = *&sNpcShopManRentalAppearCameraAt;
                camera3->updateMove(&mCameraRequest, &mCameraAt, &mCameraParam);
            }
            mTalkActionStep = 0;
            return true;
        }
        rate = calcEaseRate(mCameraFrame, 0.0f, 400.0f, 50.0f, 50.0f);
        mCameraFrame += 1.0f;
        mCameraParam.mDistance = mCameraDistance + rate * 6.0f;
        camera2 = sCameraMgr2->mCamera;
        if (camera2) camera2->updateMove(&mCameraRequest, &mCameraAt, &mCameraParam);
        if (bits(rate) != 0x3F800000) return false;
    L9B:;
        mTalkActionStep++;
        return false;
    case 2:
        if ((u8)mStateMachine.mState != cState_EvAppearStart) changeState(0xA, 0);
        hasAppeared = mHasAppeared;
        if (hasAppeared) {
            NpcBirdLift* bird2_ = getBird();
            if (!bird2_) return true;
            bird2_->show();
            return true;
        }
        break;
    case 3:
        mPrevPosition = mStartPosition;
        mPosition = mStartPosition;
        playerPosition2 = Actor::getPlayerPosition();
        x27 = playerPosition2->x;
        y2 = playerPosition2->y;
        vector.z = playerPosition2->z;
        vector.x = x27;
        vector.y = y2;
        toPlayer.x = 0.0f;
        toPlayer.y = 0.0f;
        toPlayer.z = 0.0f;
        toPlayer.setSub(vector, mPosition);
        mAngle = getAngle(toPlayer.x, toPlayer.z);
        mAngleX = 0;
        mModel->mTiltBackRate = 1.0f;
        mNpcFlags &= ~4;
        startEventState();
        sCameraMgr3 = sCameraMgr;
        if (!sCameraMgr3) return true;
        camera4 = sCameraMgr3->mCamera;
        if (!camera4) return true;
        camera4->CameraBase::release(&mCameraRequest, 0, 0);
        return true;
    case 4:
        if (sPlayerMgr2) sPlayerMgr2->addLife(0x50, 1);
        sMenuMgr2 = sMenuMgr;
        if (!sMenuMgr2) return true;
        sMenuMgr2->resetLifeGauge();
        return true;
    default:
        return true;
    }
    return hasAppeared;
}

// The events in the opening of the shop, which also explain the item screen step by step.
bool NpcShopManRental::updateOpenTalkAction(s32 action)
{
    MenuMgr* sMenuMgr2;
    MenuMgr* sMenuMgr3;
    MenuMgr* sMenuMgr4;
    u16 talkActionStep;
    MenuMgr* sMenuMgr6;
    MenuMgr* sMenuMgr7;
    MenuMgr* sMenuMgr8;
    MenuMgr* sMenuMgr9;
    MenuMgr* sMenuMgr10;
    s32 talkPhase;
    NpcBirdLift* bird;
    u8 talkPhase2;
    switch (action) {
    case 0:
        if ((u8)mStateMachine.mState == cState_EvOpenStart) return true;
        changeState(6, 0);
        return true;
    case 1:
        talkPhase = mTalkPhase;
        if (talkPhase != 0) {
            playAnim(1, -1);
            mTalkPhase++;
            return true;
        }
        break;
    case 2:
        if ((u8)mStateMachine.mState == cState_EvOpenSurprise) {
            if (mTalkPhase != 1) return false;
            return true;
        }
        changeState(7, 0);
        talkPhase = 0;
        break;
    case 3:
        playAnim(1, -1);
        bird = getBird();
        if (!bird) return true;
        bird->playAnimByName(sNpcShopManRentalSurpriseAnimNames[0]);
        return true;
    case 4:
        if ((u8)mStateMachine.mState != cState_EvOpenApproachPlayer) {
            changeState(8, 0);
            return false;
        }
        if (mTalkPhase != 1) return false;
        return true;
    case 5:
        if ((u8)mStateMachine.mState == cState_EvOpenLookAtPlayer) return true;
        changeState(9, 0);
        return true;
    case 6:
        playAnim(8, -1);
        talkPhase2 = mTalkPhase;
        if (talkPhase2 == 0) {
            mTalkPhase = 1;
            return false;
        }
        if (talkPhase2 == 2) return true;
        return false;
    case 7:
        startEventState();
        return true;
    case 8:
        sMenuMgr2 = sMenuMgr;
        if (!sMenuMgr2) return true;
        sMenuMgr2->mFlags &= ~0x218;
        sMenuMgr2->guideToButtons();
        sMenuMgr2->enableButtons();
        return true;
    case 9:
        sMenuMgr3 = sMenuMgr;
        if (!sMenuMgr3) return true;
        sMenuMgr3->hideGuides();
        return true;
    case 10:
        sMenuMgr4 = sMenuMgr;
        if (!sMenuMgr4) goto LA7;
        talkActionStep = mTalkActionStep;
        if (talkActionStep == 0) {
            mTalkActionStep = 1;
            return false;
        }
        if (talkActionStep != 1 || !sMenuMgr4->isItemMenuReady()) return false;
        sMenuMgr4->guideToSlider();
        sMenuMgr4->enableSlider();
        mTalkActionStep = 0;
        return true;
    case 11:
        goto LA7;
    case 12:
        sMenuMgr6 = sMenuMgr;
        if (!sMenuMgr6) return true;
        sMenuMgr6->closeForGetItem();
        return true;
    case 13:
        sMenuMgr7 = sMenuMgr;
        if (!sMenuMgr7) return true;
        sMenuMgr7->guideToItem();
        return true;
    case 14:
        sMenuMgr8 = sMenuMgr;
        if (!sMenuMgr8) return true;
        sMenuMgr8->hideGuides();
        sMenuMgr8->openForGetItem();
        return true;
    case 15:
        sMenuMgr9 = sMenuMgr;
        if (!sMenuMgr9) return true;
        sMenuMgr9->endSliderDemo();
        return true;
    case 16:
        sMenuMgr10 = sMenuMgr;
        if (!sMenuMgr10) return true;
        sMenuMgr10->closeForGetItem();
        sMenuMgr10->mFlags |= 8;
        return true;
    default:
        return true;
    }
    return talkPhase;
LA7:;
    MenuMgr* sMenuMgr5 = sMenuMgr;
    if (sMenuMgr5) {
        sMenuMgr5->hideGuides();
        sMenuMgr5->startSliderDemo();
    }
    return true;
}

NpcShopManRental::NpcShopManRental(ActorParam* param)
    : NpcShopManRentalBase(param, cShopKind_Rental), mFade(), mCameraRequest(0)
{
    f32 x;
    EventMgr* sEventMgr2;
    mBirdId = 0;
    mSurprisePosition.x = 0.0f;
    mSurprisePosition.y = 0.0f;
    mSurprisePosition.z = 0.0f;
    mSalePosition.x = 0.0f;
    mSalePosition.y = 0.0f;
    mSalePosition.z = 0.0f;
    mAppearOffset = 0.0f;
    mStateWaitFrames = 0;
    mAppearWaitFrames = 0;
    mCameraWaitFrames = 0;
    mEventKind = 0;
    mIsRentalGetDemo = false;
    mHasAppeared = false;
    mAreItemsBack = false;
    mIsSale = false;
    mHasSoldAll = false;
    mIsAtSalePosition = false;
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0xA6C) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0xA7C) = 0;
    mCameraFrame = 0.0f;
    mCameraDistance = 0.0f;
    s32 v = (u8)(u16)mArgs[3];
    mEventKind = v;
    if ((u32)v >= 3) {
        mEventKind = 0;
    } else if (v != 0) {
        goto L6B;
    }
    sEventMgr2 = sEventMgr;
    if (sEventMgr2 && sEventMgr2->isFlagOn(0x384)) {
        s32 v3 = 0;
        s32 v4 = v3;
        do {
            ItemId rentalItem = ObjRentalItem::getRentalItem(v4);
            if (rentalItem != cItem_Shield) v3 = v3 + ((u32)sPlayerMgr->getItemLevel(rentalItem) >= 2);
            v4++;
        } while (v4 < 0xA);
        if (v3 == 9) mHasSoldAll = true;
    }
L6B:;
    initAnim(0xC, 0, "\203\214\203\223\203\136\203\213\211\256" /* レンタル屋 */, &sNpcShopManRentalAnimTable[0]);
    registerMovingBody();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcShopManRental::enterWait, &NpcShopManRental::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcShopManRental::enterWalk, &NpcShopManRental::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcShopManRental::enterEvent, &NpcShopManRental::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcShopManRental::enterEventEnd, &NpcShopManRental::executeEventEnd, &NpcShopManRental::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcShopManRental::enterHide, &NpcShopManRental::executeHide, &NpcShopManRental::exitHide);
    mStateMachine.registerState(cState_ShopBaseWait, "cState_ShopBaseWait", &NpcShopManRental::enterShopBaseWait, &NpcShopManRental::executeShopBaseWait, NULL);
    mStateMachine.registerState(cState_EvOpenStart, "cState_EvOpenStart", &NpcShopManRental::enterEvOpenStart, &NpcShopManRental::executeEvOpenStart, NULL);
    mStateMachine.registerState(cState_EvOpenSurprise, "cState_EvOpenSurprise", &NpcShopManRental::enterEvOpenSurprise, &NpcShopManRental::executeEvOpenSurprise, NULL);
    mStateMachine.registerState(cState_EvOpenApproachPlayer, "cState_EvOpenApproachPlayer", &NpcShopManRental::enterEvOpenApproachPlayer, &NpcShopManRental::executeEvOpenApproachPlayer, NULL);
    mStateMachine.registerState(cState_EvOpenLookAtPlayer, "cState_EvOpenLookAtPlayer", &NpcShopManRental::enterEvOpenLookAtPlayer, &NpcShopManRental::executeEvOpenLookAtPlayer, NULL);
    mStateMachine.registerState(cState_EvAppearStart, "cState_EvAppearStart", &NpcShopManRental::enterEvAppearStart, &NpcShopManRental::executeEvAppearStart, NULL);
    mStateMachine.registerState(cState_ItemSaleWait, "cState_ItemSaleWait", &NpcShopManRental::enterItemSaleWait, &NpcShopManRental::executeItemSaleWait, NULL);
    mStateMachine.registerState(cState_ItemSaleMove, "cState_ItemSaleMove", &NpcShopManRental::enterItemSaleMove, &NpcShopManRental::executeItemSaleMove, NULL);
    if (mEventKind == 0 && !mHasSoldAll) {
        mFirstState = 0xB;
        mSalePosition = mPosition;
        mSalePosition.setAdd(mSalePosition, sNpcShopManRentalSaleOffset);
    }
    changeState(mFirstState, 0);
    setParam(&sNpcShopManRentalParam);
    if (mHasSoldAll) {
        mWaitAnim = 0xB;
        mTalkAnim = 0xB;
        NpcBase::playAnim(0xB, 0);
        mNpcFlags |= 0x14;
        setShapeRadius(mBodyShape, 1.1f);
        mModel->mTiltBackRate = 0.0f;
    }
    if (!((ActorParam*)&mParamProfile)->isAppearFlagOn() || ((ActorParam*)&mParamProfile)->isEraseFlagOn() || !sPlayerMgr->isRentItemBack()) {
        if (mEventKind == 1 && isFlagOn(0) && !isFlagOn(1)) {
            mNpcFlags |= 4;
            if ((sNpcShopManRentalFilterColorGuard & 1) == 0 && __cxa_guard_acquire(&sNpcShopManRentalFilterColorGuard) != 0) {
                sNpcShopManRentalFilterColor.r = 0xFF;
                sNpcShopManRentalFilterColor.g = 0xFF;
                sNpcShopManRentalFilterColor.b = 0xFF;
                sNpcShopManRentalFilterColor.a = 0xFF;
            }
            FilterMgr* sFilterMgr2 = sFilterMgr;
            if (sFilterMgr2) sFilterMgr2->startExtraFilter("Environment/GlassFilter.bch", &sNpcShopManRentalFilterColor, -1);
            mCameraWaitFrames = 0xAF;
            mFade.start(1, 0x15E, 0x190, cColorFadeColor_Black, 3, true);
        }
    } else {
        sPlayerMgr->setRentItemBack(false);
        mAreItemsBack = true;
    }
    mNpcFlags &= ~32;
    updateModel();
    if (!mHasSoldAll) followRootJoint();
}

NpcShopManRental::~NpcShopManRental()
{

}

void MainSystemBase::guideToItem()
{
    sead::Vector2f vector;
    vector.x = 94.0f;
    vector.y = -108.0f;
    mItemMenu->guideToItem(&vector, (mShownFlags & 1) != 0 ? 1 : 0);
}

void MainSystemBase::enableButtons()
{
    mItemMenu->enableButtons();
}

void MainSystemBase::hideGuides()
{
    mItemMenu->hideGuides();
}

void ItemMenu::guideToItem(sead::Vector2f* position, bool hasBell)
{
    ItemGuide* guideY = mGuideY;
    if (guideY) {
        if (guideY->mMode != cItemGuideMode_Item) guideY->setMode(cItemGuideMode_Item, position);
        ItemGuideMask* guideMask = mGuideMask;
        if (guideMask) guideMask->mMode = hasBell ? 3 : 2;
    }
    ItemGuide* guideX = mGuideX;
    if (guideX) guideX->mMode = cItemGuideMode_None;
}

void ItemMenu::openShortCutY()
{
    mButtonY->requestClose();
    if (unk310 == 0) updateShortCut();
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (itemShortCut) itemShortCut->open(2);
    mButtonX->playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_START"), NULL);
}

void ItemMenu::openShortCutX()
{
    mButtonX->requestClose();
    if (unk310 == 0) updateShortCut();
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (itemShortCut) itemShortCut->open(1);
    mButtonY->playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_START"), NULL);
}

void MainSystemBase::guideToButtons()
{
    mItemMenu->guideToButtons();
}

void ItemMenu::guideToButtons()
{
    sead::Vector2f position2;
    sead::Vector2f position;
    s32 maskMode = -1;
    ItemGuide* guideY = mGuideY;
    if (guideY) {
        if (guideY->mMode != cItemGuideMode_Button) {
            sead::Matrix34f* paneMatrixY = &mButtonY->mLayout->mLayout->mRootPane->mGlobalMtx;
            position.x = paneMatrixY->m[0][3] - 3.0f;
            position.y = paneMatrixY->m[1][3];
            mGuideY->setMode(cItemGuideMode_Button, &position);
        }
        maskMode = 0;
    }
    if (mGuideX) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2 || sPlayerMgr2->getItemLevel(0x27) == 0) {
            mGuideX->mMode = cItemGuideMode_None;
        } else {
            if (mGuideX->mMode != cItemGuideMode_Button) {
                sead::Matrix34f* paneMatrixX = &mButtonX->mLayout->mLayout->mRootPane->mGlobalMtx;
                position2.x = paneMatrixX->m[0][3] - 3.0f;
                position2.y = paneMatrixX->m[1][3];
                mGuideX->setMode(cItemGuideMode_Button, &position2);
            }
            maskMode = 1;
        }
    }
    ItemGuideMask* guideMask = mGuideMask;
    if (guideMask) guideMask->mMode = maskMode;
}

void MainSystemBase::guideToSlider()
{
    mItemMenu->guideToSlider();
}

// From 0 to 1, speeding up over the first frames and slowing down over the last.
f32 calcEaseRate(f32 frame, f32 start, f32 end, f32 accelFrames, f32 decelFrames)
{
    f32 rate;
    if (frame <= start) {
        rate = 0.0f;
    } else {
        if (!(frame >= end) && !(accelFrames + decelFrames > end - start)) {
            f32 x2 = 0.0f;
            f32 x3 = 1.0f / ((end - start) * 2.0f - accelFrames - decelFrames);
            if (accelFrames != x2) {
                if (frame - start <= accelFrames) {
                    rate = x3 * (frame - start) * (frame - start) / accelFrames;
                    if (rate <= 1.0f) return rate;
                    goto L41;
                }
                x2 = x3 * accelFrames;
            }
            if (!(end - start - decelFrames >= frame - start)) {
                rate = x2 + x3 * 2.0f * (end - start - accelFrames - decelFrames);
                if (decelFrames != 0.0f) {
                    rate = rate + x3 * decelFrames;
                    if (end - start > frame - start) {
                        f32 restFrames = end - start - (frame - start);
                        rate = rate - x3 * restFrames * restFrames / decelFrames;
                    }
                }
                if (rate <= 1.0f) return rate;
            } else {
                rate = x2 + x3 * 2.0f * (frame - start - accelFrames);
                if (rate <= 1.0f) return rate;
            }
        }
    L41:;
        rate = 1.0f;
    }
    return rate;
}

void MenuMgr::enableButtons()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->enableButtons();
}

void MenuMgr::enableSlider()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->enableSlider();
}

void MenuMgr::hidePins()
{
    s32 i = 0;
    s32 v = i;
    do {
        Pin** p = &mPins[safeIndex(i, 3)];
        if (*p) {
            Pin* pins = mPins[safeIndex(i, 3)];
            if ((u8)pins->mState != 0 || (u8)pins->mNextState != 0) {
                Pin* pins2 = mPins[safeIndex(i, 3)];
                pins2->onHidden();
                pins2->mNextState = v;
                pins2->mState = v;
            }
        }
        i++;
    } while (i < 3);
}

sead::Vector3f* MenuMgr::getLinkCheckerPlace()
{
    LinkChecker* linkChecker = mLinkChecker;
    return linkChecker ? &linkChecker->mPlayerPosition : (sead::Vector3f*)&sead::Vector3f::zero;
}

PinRecord* MenuMgr::getPinRecord(s32 isLightWorld, s32 index)
{
    s32 v = (s32)((u8*)this + index * 6);
    return isLightWorld != 0 ? (PinRecord*)(v + 0x136) : (PinRecord*)(v + 0x1AE);
}

void MenuMgr::hideGuides()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->hideGuides();
}

void MenuMgr::closeForGetItem()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->closeForGetItem();
}

void MenuMgr::guideToItem()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->guideToItem();
}

void MenuMgr::openSelectPowerUp()
{
    SelectPowerUp* selectPowerUp = mSelectPowerUp;
    if (selectPowerUp && (u8)selectPowerUp->mState == 0 && (u8)selectPowerUp->mNextState == 0) selectPowerUp->mNextState = 1;
}

void MenuMgr::endSliderDemo()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->endSliderDemo();
}

void MenuMgr::guideToButtons()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->guideToButtons();
}

void MenuMgr::guideToSlider()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->guideToSlider();
}

void MenuMgr::startDigitalTimer(bool frames)
{
    DigitalTimer* digitalTimer = mDigitalTimer;
    if (!digitalTimer || (u8)digitalTimer->mState != 0 || (u8)digitalTimer->mNextState != 0) return;
    digitalTimer->open(frames);
}

void MenuMgr::resetLifeGauge()
{
    MainGameScene* mainGameScene = mMainGameScene;
    if (!mainGameScene) return;
    mainGameScene->resetLifeGauge();
}

void MenuMgr::startSliderDemo()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->startSliderDemo();
}

void MenuMgr::openForGetItem()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->openForGetItem(2);
}

bool MenuMgr::isItemMenuReady()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return (s32)mainSystemBase;
    return mainSystemBase->isItemMenuReady();
}

bool NpcShopManRental::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcShopManRental::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcShopManRental::startEventState()
{
    changeState(2, 1);
}

void NpcShopManRental::executeWait()
{
    updateWait(true);
}

bool NpcShopManRental::canPay(bool isSale)
{
    s32 price = isSale ? mPrice : mRentalPrice;
    s32 rupeeNum = sPlayerMgr->getRupeeNum();
    return rupeeNum >= price ? 1 : 0;
}

// Starts the talk about the goods, and after it the scene in which the player holds up the item.
void NpcShopManRental::updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental)
{
    s32 option[1];
    bool hasStarted;
    field<s32>(option, 0x0) = (s32)label;
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState == cShopEventState_GetDemo) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!isRental) {
            hasStarted = sPlayerMgr2->startGetDemo((GetItem)getItem, NULL);
        } else {
            hasStarted = sPlayerMgr2->startRentalGetDemo((GetItem)getItem, NULL);
        }
        if (hasStarted) mShopEventState = cShopEventState_None;
    } else if (shopEventState == cShopEventState_Talk) {
        if (mIsTalkRequested) {
            initTalkOption((u8*)option);
            mTalkEvent.requestTalk(&mGoodsTalker, (u8*)option, label);
            mIsTalkRequested = false;
        }
    } else {
        if (mShopKind != cShopKind_Magic) {
            TalkActor::onEventCalc(event);
            return;
        }
        if (mIsTalkRequested) {
            initTalkOption((u8*)option);
            mTalkEvent.requestTalk(&mGoodsTalker, (u8*)option, NULL);
            mIsTalkRequested = false;
        }
    }
}

void NpcShopManRental::openItemTutorial(s32 item)
{
    u8* tutorials;
    if (mShopEventState != cShopEventState_Talk) return;
    ShopKind shopKind = mShopKind;
    s32 tutorial = 0;
    if (shopKind == cShopKind_Rental) {
        tutorials = &sRentalShopTutorials[0];
    } else {
        if (shopKind != cShopKind_Magic) {
            if (shopKind != cShopKind_Item) goto L11;
            tutorial = sItemShopTutorials[item];
            goto L11;
        }
        tutorials = &sMagicShopTutorials[0];
    }
    tutorial = tutorials[item];
L11:;
    sMenuMgr->openItemTutorial(tutorial);
}

bool NpcShopManRental::updateGetDemo()
{
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState != cShopEventState_Talk) return shopEventState == cShopEventState_GetDemo ? 0 : 1;
    mShopEventState = cShopEventState_GetDemo;
    return false;
}

void NpcShopManRental::executeShopBaseWait()
{
    makePlayerLook();
}

bool NpcShopManRental::closeItemTutorial()
{
    s32 v2;
    if (sMenuMgr->isItemTutorialClosed()) {
        v2 = 1;
    } else {
        if (!mIsTutorialClosed) {
            mIsTutorialClosed = true;
            sMenuMgr->closeItemTutorial();
        }
        v2 = 0;
    }
    return v2;
}

void NpcShopManRental::enterShopBaseWait()
{
    NpcBase::playAnim(mWaitAnim, -1);
}

void NpcShopManRental::pay(bool isSale)
{
    sPlayerMgr->addRupees(-(isSale ? mPrice : mRentalPrice));
}

void NpcShopManRental::onSpeakStart()
{
    NpcShopManRentalBase::onSpeakStart();
}
