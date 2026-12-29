#include "Actor/Enemy/ObjJavelin.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/JavelinState.hpp"
#include "Actor/Enemy/ObjJavelinDelegate.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjJavelin_40C.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjJavelin::changeState(JavelinState state)
{
    s32 stickEffect[4];
    s32 reflectEffect[2];
    sead::Vector3f stickPosition;
    f32 x;
    xlink::EventELink* event;
    sead::Vector3f* effectPosition;
    xlink::UserInstanceELink* reflectUser;
    s32 id = 0;
    mStateTimer = id;
    if (state == cJavelinState_Fly) {
        playSE(sead::SafeString("SE_Javelin_THROWN"), NULL);
    } else {
        if (state == cJavelinState_Stick) {
            if (sActorMgr->mTable.findById(mHitActorId)) {
                mVelocity.x = 0.0f;
                mVelocity.y = 0.0f;
                mVelocity.z = 0.0f;
                mCollider.mIsEnabled = id;
                playSE(sead::SafeString("SE_Javelin_STICK"), NULL);
                xlink::UserInstanceELink* stickUser = mEventPlayer.mEffects;
                event = (xlink::EventELink*)id;
                if (stickUser) {
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)stickEffect, stickUser, "ReactInvalid");
                    event = (xlink::EventELink*)field<s32>(stickEffect, 0x0);
                    id = field<s32>(stickEffect, 0x4);
                }
                stickPosition.setAdd(mPosition, mTipOffset);
                effectPosition = &stickPosition;
                if (event && event->mId == id) goto L65;
                goto L67;
            }
        } else if (state != cJavelinState_Reflect) {
            goto L67;
        }
        makeVector(&mVelocity, mAngle + (s32)(s32)0x80000000, 0.015f);
        mVelocity.y = 0.015f;
        mGravity = 0.001f;
        mCollider.mIsEnabled = id;
        playSE(sead::SafeString("SE_Javelin_REFRECT"), NULL);
        reflectUser = mEventPlayer.mEffects;
        event = (xlink::EventELink*)id;
        if (reflectUser) {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)reflectEffect), reflectUser, "ReactInvalid");
            event = ((xlink::HandleELink*)reflectEffect)->mEvent;
            id = ((xlink::HandleELink*)reflectEffect)->mId;
        }
        ((sead::Vector3f*)((s32)stickEffect + 4))->setAdd(mPosition, mTipOffset);
        effectPosition = (sead::Vector3f*)((s32)stickEffect + 4);
        if (!event || event->mId != id) goto L67;
    L65:;
        event->setPosition(effectPosition);
    }
L67:;
    mState = state;
}

void ObjJavelin::postCalc(s32 result)
{
    mIsPlayerTouched = false;
}

// In flight the tip is also checked with a line from where the throw began.
void ObjJavelin::move()
{
    sead::Vector3f vector2;
    sead::Vector3f lineStart;
    sead::Vector3f tipOffset;
    s32 query[11];
    sead::Vector3f vector;
    s32 emptyQuery[11];
    sead::Vector3f lineEnd;
    sead::Matrix34f rotation;
    f32 x;
    f32 y;
    s32 stateTimer = mStateTimer + 1;
    mStateTimer = stateTimer;
    JavelinState state = mState;
    if (state == cJavelinState_Fly) {
        mVelocity.y -= mGravity;
        mPosition.setAdd(mPosition, mVelocity);
        f32 x5 = mVelocity.x;
        f32 z = mVelocity.z;
        mPitch = getAngle(mVelocity.y, __builtin_sqrtf(x5 * x5 + z * z));
        mThrowGuide.update();
        if ((u32)mStateTimer < 0xF0 && (u32)(s32)(s32)0xC1200000 >= (u32)bits(mPosition.y)) {
            s32 angle_ = mAngle;
            s32 v4 = -mPitch;
            f32 x10 = sObjJavelinTipOffset.x;
            y = sObjJavelinTipOffset.y;
            tipOffset.z = sObjJavelinTipOffset.z;
            tipOffset.x = x10;
            tipOffset.y = y;
            makeRotation(&rotation, v4, angle_, 0);
            rotateVector(&tipOffset, &rotation, &tipOffset);
            f32 y2 = mVelocity.y;
            s32 isHit = 0;
            if (0.0f >= y2) {
                f32 x19 = mVelocity.x;
                f32 z2 = mVelocity.z;
                if (x19 * x19 + y2 * y2 + z2 * z2 >= 0.0225f) {
                    clearContacts();
                    field<s32>(emptyQuery, 0x0) = 0;
                    field<s32>(emptyQuery, 0x14) = 0xFF;
                    field<s32>(emptyQuery, 0x4) = 0;
                    field<s32>(emptyQuery, 0x8) = 0;
                    field<s32>(emptyQuery, 0xC) = 0;
                    field<s16>(emptyQuery, 0x10) = -1;
                    field<s32>(emptyQuery, 0x18) = 0;
                    field<s32>(emptyQuery, 0x1C) = 0;
                    field<s32>(emptyQuery, 0x20) = 0;
                    field<f32>(emptyQuery, 0x24) = 0.0f;
                    field<u8>(emptyQuery, 0x28) = 0;
                    field<u8>(emptyQuery, 0x29) = 1;
                    memcpy(query, emptyQuery, 0x2A);
                    vector = *&sead::Vector3f::zero;
                    field<s32>(query, 0x4) = (s32)mLineDelegate;
                    f32 y3 = mLineStart.y;
                    f32 z3 = mLineStart.z;
                    lineStart.x = mLineStart.x;
                    lineStart.y = y3;
                    lineStart.z = z3;
                    lineEnd = mPosition;
                    if (lineStart.x == 0.0f && lineStart.y == 0.0f && lineStart.z == 0.0f) {
                        lineStart.setAdd(mPrevPosition, tipOffset);
                        f32 y4 = lineStart.y;
                        f32 z4 = lineStart.z;
                        mLineStart.x = lineStart.x;
                        mLineStart.y = y4;
                        mLineStart.z = z4;
                    }
                    lineEnd.setAdd(lineEnd, tipOffset);
                    field<s32>(query, 0x20) = (s32)&lineStart;
                    field<s32>(query, 0x0) = (s32)&mPosition;
                    field<s32>(query, 0x1C) = (s32)&lineEnd;
                    s32 id = mId;
                    field<s32>(query, 0x14) = 0xD9F;
                    field<s32>(query, 0xC) = id;
                    field<u16>(query, 0x10) = (u16)mRoom;
                    field<s32>(query, 0x18) = (s32)mHitAttr;
                    mTipOffset = tipOffset;
                    if (!sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) goto LE7;
                    f32 oldX = mPrevPosition.x;
                    f32 oldY = mPrevPosition.y;
                    f32 oldZ = mPrevPosition.z;
                    lineStart.setSub(lineStart, tipOffset);
                    f32 y6 = lineStart.y;
                    f32 z6 = lineStart.z;
                    mPrevPosition.x = lineStart.x;
                    mPrevPosition.y = y6;
                    mPrevPosition.z = z6;
                    f32 y7 = lineStart.y;
                    f32 z7 = lineStart.z;
                    mPosition.x = lineStart.x;
                    mPosition.y = y7;
                    mPosition.z = z7;
                    mPosition = mHitPosition;
                    isHit = moveAndCollide(&mPosition, &tipOffset, 0xD9F, 0.15f);
                    mPrevPosition.x = oldX;
                    mPrevPosition.y = oldY;
                    mPrevPosition.z = oldZ;
                    mPosition.x = oldX;
                    mPosition.y = oldY;
                    mPosition.z = oldZ;
                    mPosition = mHitPosition;
                    goto LE7;
                }
            }
            mTipOffset = tipOffset;
            isHit = moveAndCollide(&mPosition, &tipOffset, 0xD9F, 0.15f);
        LE7:;
            if (!touchesWater() && !isInWater() && !touchesLava()) {
                if (isHit != 0) changeState(cJavelinState_Stick);
            } else {
                mIsDead = true;
            }
            if (mIsDead) return;
            goto L100;
        }
    } else if (state == cJavelinState_Stick) {
        if ((u32)stateTimer < 0xF0) {
            if (mIsDead) return;
            Actor* actor = sActorMgr->mTable.findById(mHitActorId);
            if (actor) {
                vector2.setSub(actor->mPosition, mHitActorPosition);
                mPosition.setAdd(mHitPosition, vector2);
                updateModel(true);
                return;
            }
        }
    } else {
        if (state != cJavelinState_Reflect) return;
        mVelocity.y -= mGravity;
        mPosition.setAdd(mPosition, mVelocity);
        mPitch += 0x5B05B05;
        if ((u32)mStateTimer < 0x1E) goto L100;
    }
    mIsDead = true;
    return;
L100:;
    updateModel(false);
}

// Keeps where the javelin is on the actor that it hit.
bool ObjJavelin::recordHit(ContactInfo* contact)
{
    f32 x;
    s32 actor = (s32)sActorMgr->mTable.findById(contact->mOtherId);
    if (actor != 0) {
        mHitActorPosition.x = field<f32>(actor, 0x3D0);
        mHitActorPosition.y = field<f32>(actor, 0x3D4);
        mHitActorPosition.z = field<f32>(actor, 0x3D8);
        mHitActorId = contact->mOtherId;
        mHitPosition = contact->mPosition;
        mHitPosition.setSub(mHitPosition, mTipOffset);
        actor = 1;
    }
    return actor;
}

// The shadow grows in flight, and shrinks away once the javelin sticks.
void ObjJavelin::updateModel(bool isShadowFading)
{
    sead::Matrix34f matrix;
    sead::Vector3f shapePosition;
    sead::Matrix33f throwRotation;
    sead::Matrix33f shadowRotation;
    sead::Matrix33f flyRotation;
    sead::Vector3f toPlayer;
    sead::Quatf quat;
    sead::Quatf throwQuat;
    sead::Quatf flyQuat;
    f32 x;
    s32 angle = mAngle;
    s32 roll = mRoll;
    s32 pitchBack = -mPitch;
    copyRotation(&throwRotation, &mThrowMatrix);
    if (mState != cJavelinState_Fly || mPitch < sObjJavelinFallPitchMax) {
        makeRotationZXY(&flyRotation, pitchBack, angle, roll);
        f32 rotationRate = mRotationRate;
        if (rotationRate < 1.0f) {
            makeQuat(&throwQuat, &throwRotation);
            makeQuat(&flyQuat, &flyRotation);
            slerp(&quat, &throwQuat, &flyQuat, rotationRate);
            makeMatrix(&flyRotation, &quat);
            mRotationRate += 0.1f;
        }
        makeMatrix(&matrix, &flyRotation, (sead::Vector3f*)&sead::Vector3f::zero);
    } else {
        makeMatrix(&matrix, &throwRotation, (sead::Vector3f*)&sead::Vector3f::zero);
        mRotationRate = 0.1f;
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][0] = matrix.m[0][0];
    model->mMatrix.m[0][1] = matrix.m[0][1];
    model->mMatrix.m[0][2] = matrix.m[0][2];
    model->mMatrix.m[0][3] = matrix.m[0][3] + mPosition.x;
    model->mMatrix.m[1][0] = matrix.m[1][0];
    model->mMatrix.m[1][1] = matrix.m[1][1];
    model->mMatrix.m[1][2] = matrix.m[1][2];
    model->mMatrix.m[1][3] = matrix.m[1][3] + mPosition.y;
    model->mMatrix.m[2][0] = matrix.m[2][0];
    model->mMatrix.m[2][1] = matrix.m[2][1];
    model->mMatrix.m[2][2] = matrix.m[2][2];
    model->mMatrix.m[2][3] = matrix.m[2][3] + mPosition.z;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    shapePosition = *&sObjJavelinShapeOffset;
    rotateVector(&shapePosition, &matrix, &shapePosition);
    shapePosition.setAdd(shapePosition, mPosition);
    sead::Vector3f* vector3f = Actor::getPlayerPosition();
    toPlayer.setSub(*vector3f, shapePosition);
    toPlayer.normalize();
    if (mVelocity.x * toPlayer.x + mVelocity.z * toPlayer.z > 0.0f) {
        f32 chestHeight = vector3f->y + 0.6f;
        f32 heightDiff = shapePosition.y - chestHeight;
        if (heightDiff >= 0.2f && heightDiff < (mVelocity.y > -0.1f ? 1.0f : 2.0f)) shapePosition.y = chestHeight;
    }
    CollisionShape* shape = mShape;
    shape->mPosition = shapePosition;
    mShape->update();
    mModel->updateMatrix();
    f32 shadowRate = mShadowRate;
    if (!isShadowFading) {
        if (shadowRate < 1.0f) {
            f32 fadedIn = shadowRate + 0.2f;
            mShadowRate = fadedIn;
            if (fadedIn > 1.0f) fadedIn = 1.0f;
            mShadowRate = fadedIn;
        }
    } else {
        f32 fadedOut = shadowRate - 0.2f;
        mShadowRate = fadedOut;
        if (fadedOut <= 0.0f) {
            mShadow->setVisible(false);
            return;
        }
    }
    makeRotationXYZ(&shadowRotation, 0, mAngle, 0);
    s32 pitch = mPitch;
    f32* cosEntry = &sSinCosTable[((u32)pitch >> 0x18) * 4];
    f32 shadowRate2 = mShadowRate;
    Shadow* shadow = mShadow;
    f32 cosPitch = cosEntry[2] + cosEntry[3] * ((f32)(u32)(pitch & 0xFFFFFF) * 5.9604645e-8f);
    if (!(0.0f < cosPitch)) cosPitch = -cosPitch;
    shadow->mScale.z = (0.4f + cosPitch * 1.95f) * shadowRate2;
    shadow->mScale.x = shadowRate2 * 0.4f;
    shadow->mScale.y = 10.0f;
    shadow->updateScale2();
    mShadow->setRotation(&shadowRotation);
    mShadow->setPosition(mState != cJavelinState_Stick ? &mThrowGuide.mPositionOnLine : &mPosition);
}

ActorBase* ObjJavelin::create(sead::Vector3f* position, s32 angle, s32 parentId, s32 modelNum)
{
    s32 param[177];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjJavelin);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mArgs[1] = modelNum;
    ((ActorParam*)param)->mParentId = parentId;
    ((ActorParam*)param)->mPosition.z = z;
    return sActorMgr->spawn(((ActorParam*)param), 0);
}

bool ObjJavelin::onMoveContact(ContactInfo* contact)
{
    bool isHit;
    ContactInfo* contactInfo = contact;
    if (mState != cJavelinState_Reflect) {
        s32 hitKind = (u32)(contactInfo->mOtherFlags & 0x700) >> 8;
        if (hitKind != 2) {
            if (hitKind != 5) {
                u16 attribute = contactInfo->mAttribute;
                s32 isFloor = contactInfo->mNormal.y > 0.8f && ((attribute & 0x1F) == 3 || (attribute & 0x1F) == 4) ? 1 : 0;
                s32 material = (u32)(attribute & 0x7E0) >> 5;
                if (material != 0xE) {
                    if (material > 0xE) {
                        if (material == 0x15 || material == 0x17) goto L30;
                    } else if (material == 5 || material == 7 || material == 9) {
                        goto L30;
                    }
                    if (isFloor != 0) goto L24;
                    isHit = onContact(contactInfo);
                    if (!isHit) return isHit;
                    return recordHit(contactInfo);
                }
            L30:;
                contact = contactInfo;
                goto L26;
            }
        L24:;
            mIsDead = true;
            goto L2B;
        }
    L26:;
        recordHit(contact);
        changeState(cJavelinState_Reflect);
    }
L2B:;
    isHit = false;
    return isHit;
}

void ObjJavelin::calc()
{
    move();
    if (!mModel->mIsVisible) mIsDead = true;
}

bool ObjJavelin::onHit(ContactInfo* contact)
{
    s32 otherId = contact->mOtherId;
    if (otherId != mParentId) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_PlayerObject) {
                if ((lsl(1, contact->mAttribute & 0x1F) & 0xD80) != 0) return true;
                if (mIsPlayerTouched) return false;
                mIsPlayerTouched = true;
                s32 material = (u32)(contact->mAttribute & 0x7E0) >> 5;
                if (material != 9) {
                    if (material > 9) {
                        if (material != 0x15 && material != 0x17) goto L4B;
                    } else if (material != 5 && material != 7) {
                        goto L4B;
                    }
                }
                mHitPosition.setAdd(mTipOffset, mPosition);
                changeState(cJavelinState_Reflect);
                return true;
            }
            if (!sead::IsDerivedFrom<EnemyBase>(actor)) return true;
        L4B:;
            mModel->setVisible(false);
        }
        return true;
    }
    return false;
}

static CollisionShape* createSphere()
{
    s32 type = cCollisionShapeType_Sphere;
    return createCollisionShape(&type);
}

static inline void clear(sead::Vector3f* vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

ObjJavelin::ObjJavelin(ActorParam* param)
    : Actor(param),
      mThrowGuide(&mPosition, NULL),
      mLineDelegate(NULL),
      mModel(NULL),
      mShadow(new Shadow(this, 0)),
      mShape(createSphere()),
      mState(cJavelinState_Fly),
      mStateTimer(0),
      mPitch(0),
      mRoll(0),
      mHitActorId(0),
      mRotationRate(0.1f),
      mShadowRate(0.0f),
      mIsPlayerTouched(false)
{
    mDefaultLineDelegate.mListener = static_cast<ObjJavelin_40C*>(this);
    (bool (ObjJavelin_40C::*&)(ContactInfo*))mDefaultLineDelegate.mFunction = &ObjJavelin_40C::onLineContact;
    mHitDelegate = ObjJavelinDelegate(this, &ObjJavelin::onHit);
    mMoveDelegate = ObjJavelinDelegate(this, &ObjJavelin::onMoveContact);
    clear(&mHitActorPosition);
    clear(&mHitPosition);
    clear(&mTipOffset);
    clear(&mLineStart);

    f32 scale = 1.0f;
    Actor* parent = param->mParentId != 0 ? sActorMgr->mTable.findById(param->mParentId) : NULL;
    const ActorProfile* profile = parent != NULL ? parent->mProfile : NULL;
    if (profile != NULL) {
        if (profile->mId == cActorId_EnemyShooterSpear) {
            mDefaultHitAttr = mHitAttr = getHitAttr(0);
        } else if (profile->mId == cActorId_EnemyMoriblinShooterSpear) {
            mDefaultHitAttr = mHitAttr = getHitAttr(1);
        } else {
            mDefaultHitAttr = mHitAttr = getHitAttr(2);
            scale = 1.1f;
        }
        const ModelResource* resource = profile->mModelResources[0];
        if (resource != NULL) {
            ModelCreateArg arg((ModelData*)resource->mModels.at(param->mArgs[1]));
            mModel = createActorModel(&arg);
            Actor* owner = mModel != NULL ? sead::DynamicCast<Actor>(parent) : NULL;
            if (owner != NULL) {
                mModel->setGroundMaterial(owner->getModelGroundMaterial());
                mModel->setGroundKind(owner->getModelGroundKind());
            }
        }
    }
    if (mModel == NULL) {
        mIsDead = true;
        return;
    }

    mModel->mFlags |= 0x40000000;
    mModel->mScale.x = scale;
    mModel->mScale.y = scale;
    mModel->mScale.z = scale;
    mShadow->setVisible(true);
    makeVector(&mVelocity, mAngle, 0.1f);
    mVelocity.y = 0.0f;
    mShape->mPosition = param->mPosition;
    ((CollisionShapeSphere*)mShape)->mRadius = 0.2f;
    mHitDelegate = ObjJavelinDelegate(this, &ObjJavelin::onHit);
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    makeVector(&mCollider.mAttr.mAttackDirection, param->mAngleY, 1.0f);
    mCollider.mAttr.mAttackDirection.y = 0.0f;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mLineDelegate = &mDefaultLineDelegate;
    mContactOptions |= 1;
    updateModel(false);
    changeState(cJavelinState_Fly);
}

ObjJavelin::~ObjJavelin()
{

}
