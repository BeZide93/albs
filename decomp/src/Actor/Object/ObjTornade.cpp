#include "Actor/Object/ObjTornade.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s32 data_006A2D18;
extern s32 data_006A2D1C;
extern u8 data_006A2D20[];

// It keeps moving during events that its owner takes part in.
bool ObjTornade::preCalc()
{
    s32 isActive;
    s32 isActiveBase = Actor::preCalc();
    if (sEventMgr) {
        Actor* owner = sActorMgr->mTable.findById(mOwnerId);
        if (owner && sEventMgr->isActorActive(owner)) {
            isActive = 1;
            return isActive;
        }
    }
    isActive = isActiveBase;
    return isActive;
}

ObjTornade* ObjTornade::create(s32 ownerId, sead::Vector3f* position, s32 angle, bool isLarge)
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjTornade);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mFloatArg = isLarge ? 1.0f : 0.0f;
    ((ActorParam*)param)->mParentId = ownerId;
    return (ObjTornade*)sActorMgr->spawn(((ActorParam*)param), 0);
}

// The probe for the ceiling ignores one kind of collision.
bool ObjTornade::onCeilingContact(ContactInfo* contact)
{
    return (contact->mAttribute & 0x7E0) == 0x1C0 ? 0 : 1;
}

// The first frame's effect starts here, stretched to the height that fits under the ceiling.
void ObjTornade::calc()
{
    s32 handle[2];
    sead::Vector3f scale;
    f32 x;
    f32 progress;
    f32 y;
    u32 time = mTimer.mTime;
    if (time >= mTimer.mDuration) {
        mIsDead = true;
        return;
    }
    mTimer.mTime = (s32)time + 1;
    if (mIsEffectPending) {
        s32 id = 0;
        mIsEffectPending = id;
        mEventPlayer.setVariation(mIsLarge ? 1 : 0);
        xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
        xlink::EventELink* event = (xlink::EventELink*)id;
        if (elink) {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), elink, "Wind");
            event = ((xlink::HandleELink*)handle)->mEvent;
            id = ((xlink::HandleELink*)handle)->mId;
        }
        f32 heightRate = mHeightRate;
        scale.x = 1.0f;
        scale.y = heightRate;
        scale.z = 1.0f;
        if (event && event->mId == id) event->setPositionAndScale(&mPosition, &scale);
    }
    mGrowth.update(1.0f, 0.08f, 0.5f);
    u32 duration = mTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time2 = mTimer.mTime;
        if ((s32)time2 != 0) {
            progress = duration <= time2 ? 1.0f : (f32)(u32)time2 * mTimer.mRate;
            goto L43;
        }
    }
    progress = 0.0f;
L43:;
    unk430 = (1.0f - progress) * 0.5f;
    f32 growth = mGrowth.mValue;
    f32 sizeZ = mSize.z * growth;
    s32 size = (s32)((u8*)mShape + 0x58);
    y = mSize.y;
    field<f32>(size, 0x0) = mSize.x * growth;
    field<f32>(size, 0x4) = y;
    field<f32>(size, 0x8) = sizeZ;
    CollisionShape* shape = mShape;
    shape->mPosition = mShapePosition;
    mShape->update();
    updateModel();
    mModel->setVisible(false);
}

ObjTornade::ObjTornade(ActorParam* param)
    : Actor(param), mHalfHeight(getShapeHalfSize(0, 1)), mShape(createShape(0))
{
    AnimRequest request;
    s32 query[11];
    s32 colliderOwnerId;
    s32 overlap[3];
    s32 lineStart[3];
    s32 lineEnd[3];
    f32 x;
    f32 y;
    s32 z;
    mModel = NULL;
    mAnimator = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    unk424 = 1.0f;
    unk428 = 0.2f;
    unk42C = 0.0f;
    unk430 = 0.8f;
    mShapePosition = mPosition;
    mHeightRate = 1.0f;
    mOwnerId = 0;
    mIsEffectPending = true;
    mGrowth.reset(0.0f);
    mCeilingDelegate.mOwner = NULL;
    copy<2>((void*)mCeilingDelegate.mFunction, (void*)data_006A2D20);
    mIsLarge = param->mFloatArg != 0.0f ? 1 : 0;
    mOwnerId = param->mParentId;
    f32 diameter = (mIsLarge ? 4.0f : 3.0f) * 2.0f;
    mSize.x = diameter;
    mSize.y = 6.25f;
    mSize.z = diameter;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource_00169688(0, "Ef_Tornado", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mMaterialAnimator = new Animator(1, sEmptyString, 1);
    mMaterialAnimator->loadResource(0, "Ef_Tornado", mProfile->mModelResources[0]);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&request);
    sead::Vector3f* isLarge = (sead::Vector3f*)mIsLarge;
    if (isLarge) {
        ActorModel* model = mModel;
        f32 scaleX = model->mScale.x * 1.3333334f;
        f32 scaleZ = model->mScale.z * 1.3333334f;
        y = model->mScale.y;
        model->mFlags |= 0x40000000;
        isLarge = &model->mScale;
        isLarge->x = scaleX;
        isLarge->y = y;
        isLarge->z = scaleZ;
    }
    s32 v17 = data_006A2D18;
    s32 v18 = data_006A2D1C;
    mCeilingDelegate.mOwner = this;
    mCeilingDelegate.mFunction[0] = v17;
    mCeilingDelegate.mFunction[1] = v18;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    s32 y2 = bits(mPosition.y);
    z = bits(mPosition.z);
    field<s32>(lineStart, 0x0) = bits(mPosition.x);
    field<s32>(lineStart, 0x4) = y2;
    field<s32>(lineStart, 0x8) = z;
    field<f32>(lineStart, 0x4) = flt(y2) + 0.5f;
    s32 y3 = bits(mPosition.y);
    s32 z2 = bits(mPosition.z);
    field<s32>(lineEnd, 0x0) = bits(mPosition.x);
    field<s32>(lineEnd, 0x4) = y3;
    field<s32>(lineEnd, 0x8) = z2;
    field<f32>(lineEnd, 0x4) = flt(y3) + 6.25f;
    field<s32>(query, 0x1C) = (s32)lineEnd;
    field<s32>(query, 0x20) = (s32)lineStart;
    field<s32>(query, 0x14) = 0x7F;
    field<s32>(query, 0x0) = (s32)overlap;
    field<s32>(query, 0x4) = (s32)&mCeilingDelegate;
    bool v19 = sCollisionMgr->checkLine((SweepQuery*)query, 3);
    if (v19) {
        f32 x49 = field<f32>(overlap, 0x0);
        f32 x50 = field<f32>(overlap, 0x4);
        f32 x51 = field<f32>(overlap, 0x8);
        f32 height = mSize.y - __builtin_sqrtf(x49 * x49 + x50 * x50 + x51 * x51) - 0.05f;
        mSize.y = height;
        if (height <= 0.1f) height = 0.1f;
        mSize.y = height;
        f32 heightRate = height * 0.16f;
        mHeightRate = heightRate;
        if (bits(heightRate) != 0x3F800000) {
            ActorModel* model2 = mModel;
            u32 flags = model2->mFlags;
            f32 scaleY = model2->mScale.y * heightRate;
            f32 z3 = model2->mScale.z;
            model2->mScale.x = model2->mScale.x;
            model2->mFlags = flags | 0x40000000;
            model2->mScale.y = scaleY;
            model2->mScale.z = z3;
        }
    }
    mShapePosition.y = mShapePosition.y + mSize.y * mHalfHeight;
    CollisionShape* shape = mShape;
    s32 shapeFlags = shape->mFlags | 0x20000;
    shape->mFlags = shapeFlags;
    mShape->mFlags = shapeFlags | 8;
    CollisionShape* shape2 = mShape;
    shape2->mPosition = mShapePosition;
    mShape->update();
    updateModel();
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    HitAttr* hitAttr = getHitAttr(mIsLarge ? 1 : 0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    HitAttr* colliderAttr = getHitAttr(mIsLarge ? 1 : 0);
    colliderOwnerId = mId;
    initCollider(&mCollider, mShape, colliderAttr, &colliderOwnerId, mRoom, NULL, 0xFFFF);
}

ObjTornade::~ObjTornade()
{

}

void ObjTornade::updateModel()
{
    f32 x;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    f32 y = mShapePosition.y;
    f32 z = mShapePosition.z;
    shape->mPosition.x = mShapePosition.x;
    shape->mPosition.y = y;
    shape->mPosition.z = z;
    mShape->update();
}

void CollisionShape::update()
{
    if (!mIsPlaced) {
        mIsPlaced = true;
        mLastPosition = mPosition;
    }
    mPrevPosition = mLastPosition;
    updateBounds();
    mLastPosition = mPosition;
}

void xlink::EventELink::setPositionAndScale(sead::Vector3f* position, sead::Vector3f* scale)
{
    sead::Matrix34f matrix;
    sead::Vector3f effectScale;
    sead::Vector3f scaled;
    sead::Vector3f offset;
    sead::Matrix34f offsetMatrix;
    f32 x;
    f32 y;
    f32 z;
    xlink::ResAssetELink* asset = mAsset;
    if (asset) {
        offset.x = asset->mOffset.x * scale->x;
        offset.y = asset->mOffset.y * scale->y;
        offset.z = asset->mOffset.z * scale->z;
        scaled.setMul(*scale, asset->mScale);
        y = scaled.y;
        z = scaled.z;
        effectScale.x = scaled.x;
        effectScale.y = y;
        effectScale.z = z;
        makeSrtMatrix(&offsetMatrix, &effectScale, &asset->mRotation, &offset);
        matrix.m[0][0] = 1.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[0][3] = position->x;
        matrix.m[1][3] = position->y;
        matrix.m[2][3] = position->z;
        multiplyMatrix(&matrix, &matrix, &offsetMatrix);
        nw::eft::EmitterSet* emitterSet = mEffect.mEmitterSet;
        if (emitterSet && mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->setMatrix(&matrix);
    }
    mFlags &= ~1;
}
