#include "Actor/Object/MojSignboardStone.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/Event.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

void MojSignboardStone::onEventCalc(Event* event)
{
    sead::Vector3f playerPos;
    sead::Vector3f toPlayer;
    s32 angleDifference;
    s32 angle;
    f32 x;
    sead::Vector3f* playerPosition;
    f32 x5;
    f32 y;
    f32 z;
    f32 dx;
    if (mIsTalkRequested) {
        LightMgr* lightMgr = sLightMgr;
        if (lightMgr) {
            LightTransition* transition = lightMgr->mTransition;
            if (transition) {
                DarkLightFollower* darkLights = transition->mDarkLights;
                if (darkLights && darkLights->mLevel == 0 && startTalk(&sSignboardDarkMessageLabel)) goto L17;
            }
        }
        playerPosition = Actor::getPlayerPosition();
        x5 = playerPosition->x;
        y = playerPosition->y;
        playerPos.z = playerPosition->z;
        playerPos.x = x5;
        playerPos.y = y;
        toPlayer.setSub(playerPos, mPosition);
        z = toPlayer.z;
        dx = toPlayer.x;
        if (z == 0.0f && dx == 0.0f) {
            angle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(dx >= 0.0f)) {
                if (!(z <= dx)) {
                    angle = (s32)(s32)0xC0000000 - atanTable(z / dx);
                } else {
                    angle = atanTable(dx / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= dx)) {
                angle = atanTable(-z / dx) + 0x40000000;
            } else {
                angle = (s32)(s32)0x80000000 - atanTable(dx / -z);
            }
        } else if (!(dx >= 0.0f)) {
            if (!(z >= -dx)) {
                angle = atanTable(z / -dx) + (s32)(s32)0xC0000000;
            } else {
                angle = -atanTable(-dx / z);
            }
        } else if (!(z >= dx)) {
            angle = 0x40000000 - atanTable(z / dx);
        } else {
            angle = atanTable(dx / z);
        }
        angleDifference = angle - mAngle;
        if (0x471C71C7 > (u32)absAngle(&angleDifference)) {
            if (!startTalk(NULL)) goto L7F;
            mIsReadFromFront = true;
            goto L7F;
        }
        if (!startTalk(&sSignboardBackMessageLabel)) goto L7F;
    L17:;
        mIsReadFromFront = false;
    L7F:;
        mIsTalkRequested = false;
    }
}

void MojSignboardStone::updateModel()
{
    sead::Vector3f position;
    sead::Vector3f offset;
    f32 x;
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    s32 angle = mAngle;
    f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
    CollisionShape* interactShape = mInteractShape;
    f32 interactHeight = mInteractHeight;
    f32 offsetZ = (sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.3f;
    offset.x = (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.3f;
    offset.y = interactHeight;
    offset.z = offsetZ;
    position.setAdd(position, offset);
    interactShape->mPosition = position;
    interactShape->update();
}

void MojSignboardStone::calc()
{

}

void MojSignboardStone::onSpeakStart()
{
    s32 isReadFromFront = mIsReadFromFront;
    if (isReadFromFront != 0) isReadFromFront = 8;
    mTalkEvent.mFlowPlayer.setSpeakerKind((SpeakerKind)isReadFromFront);
    TalkActor::onSpeakStart();
}

MojSignboardStone::MojSignboardStone(ActorParam* param)
    : TalkActor(param, 0xC)
{
    s32 query[11];
    s32 ownerId;
    s32 start[3];
    sead::Vector3f end;
    sead::Vector3f correction;
    f32 x;
    mModel = NULL;
    mCollisionBody = new CollisionBody();
    mInteractHeight = 0.5f;
    mIsReadFromFront = false;
    if (deleteUnlessFlagged() != 0) {
    } else {
        createInteractShape(0);
        mModel = createModel(0, 0, 0, true, 0, 0);
        mCollisionBody->mShape = mInteractShape;
        ownerId = mId;
        mCollisionBody->setOwner(&ownerId);
        CollisionBody* collisionBody7 = mCollisionBody;
        collisionBody7->mRoom = (u16)mRoom;
        field<s32>(query, 0x4) = 0;
        field<s32>(query, 0x8) = 0;
        field<s32>(query, 0x10) = 1 * 0xFFFF | (s32)collisionBody7 >> 16 << 16;
        field<s32>(query, 0xC) = 0;
        field<s32>(query, 0x14) = 0xFF;
        field<s32>(query, 0x18) = 0;
        field<s32>(query, 0x1C) = 0;
        field<s32>(query, 0x20) = 0;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<u8>(query, 0x29) = 1;
        s32 y = bits(mPosition.y);
        s32 z = bits(mPosition.z);
        field<s32>(start, 0x0) = bits(mPosition.x);
        field<s32>(start, 0x4) = y;
        field<s32>(start, 0x8) = z;
        field<f32>(start, 0x4) = flt(y) + 0.3f;
        field<s32>(query, 0x20) = (s32)start;
        end = mPosition;
        field<s32>(query, 0x1C) = (s32)&end;
        correction = *&sead::Vector3f::zero;
        field<s32>(query, 0x0) = (s32)&correction;
        field<s32>(query, 0x14) = 7;
        if (sCollisionMgr->checkLine((SweepQuery*)query, 3)) mInteractHeight += field<f32>(field<s32>(query, 0x0), 0x4);
        updateModel();
        sCollisionMgr->addStaticBody(mCollisionBody, 2);
        registerInteractCollider();
    }
}

MojSignboardStone::~MojSignboardStone()
{

}

s32 MojSignboardStone::getTalkPosition(sead::Vector3f* out)
{
    MojSignboardStone* self = this;
    if (out) {
        out->x = self->mPosition.x;
        f32 y = self->mPosition.y;
        out->y = y;
        self = (MojSignboardStone*)bits(self->mPosition.z);
        out->z = flt((s32)self);
        out->y = y + 0.5f;
    }
    return (s32)self;
}
