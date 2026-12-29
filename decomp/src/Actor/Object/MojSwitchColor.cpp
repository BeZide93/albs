#include "Actor/Object/MojSwitchColor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069D9FC;
extern s32 data_0069DA00;
extern u8 data_0069DA04[];

void MojSwitchColor::setColor(u8 color)
{
    s32 colorValue[1];
    s32 alpha;
    u32* constantColor = mModel->getConstantColor(mColorMaterial, 3);
    field<s32>(colorValue, 0x0) = *constantColor;
    mColor = color;
    if ((u8)color == 0) {
        setFlag(0, false);
        alpha = 0xFF;
    } else {
        if ((u8)color != 1) goto L1A;
        setFlag(0, true);
        alpha = 0;
    }
    field<u8>(colorValue, 0x3) = alpha;
L1A:;
    mModel->setConstantColor(mColorMaterial, 3, (u32*)colorValue);
}

void MojSwitchColor::postCalc(s32 result)
{
    s32 handle[3];
    xlink::UserInstanceELink* user;
    const char* eventName;
    if (mColor == 1) {
        if (isFlagOn(0)) goto L15;
        setColor(0);
        user = mEventPlayer.mEffects;
        eventName = "SwitchBlueOn";
        if (!user) goto L15;
    } else {
        if (!isFlagOn(0)) goto L15;
        setColor(1);
        user = mEventPlayer.mEffects;
        eventName = "SwitchRedOn";
        if (!user) goto L15;
    }
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), user, eventName);
L15:;
    Actor::postCalc(result);
}

bool MojSwitchColor::onHit(ContactInfo* contact)
{
    Actor* actor;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        switch (otherAttr->mHitKind) {
        case cHitKind_Object:
            if (otherAttr->mLayer != 0xC) return false;
            break;
        case cHitKind_Ice: case cHitKind_Hammer: case cHitKind_Bomb:
            toggle(true);
            mTimer.mDuration = 0xF;
            mTimer.mRate = 0.06666667f;
            mTimer.mTime = 0;
            return false;
        case cHitKind_Sword: case cHitKind_SwordBeam: case cHitKind_HookShot: case cHitKind_Boomerang:
            break;
        case cHitKind_Arrow:
            actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) actor->mIsDead = true;
            break;
        case cHitKind_Fire: case cHitKind_Rod: case cHitKind_Shield: case cHitKind_Tornado: case cHitKind_ShockWave: case cHitKind_Lantern: case cHitKind_Net: default:
            return false;
        }
        toggle(true);
    }
    return false;
}

void MojSwitchColor::toggle(bool playsSound)
{
    s32 handle4[2];
    s32 handle[2];
    Timer* timer = &mTimer;
    if (mTimer.mDuration <= mTimer.mTime) {
        timer->mDuration = 0xF;
        timer->mRate = 0.06666667f;
        timer->mTime = 0;
        timer = (Timer*)mColor;
        if (!timer) {
            setColor(1);
            xlink::UserInstanceELink* redUser = mEventPlayer.mEffects;
            if (redUser) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), redUser, "SwitchRedOn");
            if (playsSound) {
                playSE(sead::SafeString("SE_SwitchColor_RED_ON"), NULL);
                playSE(sead::SafeString("SE_BlockColor_MOVE"), NULL);
            }
        } else if ((u32)(s32)timer == (u32)1) {
            setColor(0);
            xlink::UserInstanceELink* blueUser = mEventPlayer.mEffects;
            if (blueUser) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle4), blueUser, "SwitchBlueOn");
            if (playsSound) {
                playSE(sead::SafeString("SE_SwitchColor_BLUE_ON"), NULL);
                playSE(sead::SafeString("SE_BlockColor_MOVE"), NULL);
            }
        }
    }
}

void MojSwitchColor::calc()
{
    checkHitInRoom(mHitShape, (ContactDelegate*)&mOwnContactDelegate, 0x1608, NULL, NULL);
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
}

MojSwitchColor::MojSwitchColor(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    f32 x;
    f32 y;
    f32 z;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mColor = 0;
    mModel = NULL;
    mShape = createShape(0);
    mHitShape = (CollisionShapeCylinder*)createShape(0);
    mCollisionBody = new CollisionBody();
    mOwnContactDelegate.mOwner = NULL;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_0069DA04);
    mColorMaterial = -1;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeRotation(&actorModel->mMatrix, 0, mAngle, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    s32 material = mModel->findMaterial("mtSwitchColor_Color");
    mColorMaterial = material;
    s32 v10 = material * 0x11;
    s32 materialState = (s32)((u8*)mModel->mMaterialStates->mStates + v10 * 20);
    field<u16>(materialState, 0x0) |= 0x400;
    f32 positionX = mPosition.x;
    y = mPosition.y;
    z = mPosition.z;
    f32 shapeY = getShapeHalfSize(0, 1) + y;
    sead::Vector3f* shapePosition = &mShape->mPosition;
    shapePosition->x = positionX;
    shapePosition->y = shapeY;
    shapePosition->z = z;
    mShape->update();
    sead::Vector3f* hitShapePosition = &mHitShape->mPosition;
    hitShapePosition->x = positionX;
    hitShapePosition->y = shapeY;
    hitShapePosition->z = z;
    mHitShape->mSize.x = 1.2f;
    mHitShape->mSize.z = 1.2f;
    mHitShape->update();
    s32 v16 = data_0069D9FC;
    s32 v17 = data_0069DA00;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v16;
    mOwnContactDelegate.mFunction[1] = v17;
    mCollisionBody->mShape = mShape;
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    if (!isFlagOn(0)) {
        setColor(0);
    } else {
        setColor(1);
    }
}

MojSwitchColor::~MojSwitchColor()
{

}
