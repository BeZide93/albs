#include "Actor/Object/MojDoorHouse.hpp"

#include "Actor/Object/InteractDoorBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/MessageEvent.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

MojDoorHouse::MojDoorHouse(ActorParam* param)
    : InteractDoorBase(param)
{
    s32 v17;
    sead::SafeString* safeString;
    s16 modelKind = mArgs[2];
    if (modelKind == 0) {
        mModel = createModel(0, 0, 0, true, 0, 0);
    } else if (modelKind == 1) {
        mModel = createModel(0, 1, 0, true, 0, 0);
    } else if (modelKind == 2) {
        mModel = createModel(0, 2, 0, true, 0, 0);
    } else {
        mModel = createModel(0, 3, 0, true, 0, 0);
    }
    updateModelMatrix();
    initShape(0);
    createCollisionBody(0.4f, 0.0f, 0.0f);
    initAnimator(2);
    for (s32 i = 0; i < 2; i++) {
        setAnimResource(i, sMojDoorHouseAnimNames[i]);
    }
    startAnimator();
    s16 messageKind = mArgs[1];
    if (messageKind == 0) {
        mMessageLabel.mStringTop = "DoorHouse_LockKey_00";
    } else {
        if (messageKind == 1) {
            v17 = (s32)"DoorHouse_LockKey_01";
            safeString = &mMessageLabel;
        } else {
            if (messageKind != 2) goto L5D;
            v17 = (s32)"DoorHouse_LockKey_02";
            safeString = &mMessageLabel;
        }
        safeString->mStringTop = (const char*)v17;
    }
L5D:;
    mCollisionBody->mShape->mAttribute = 0x64;
    CollisionShape* shape = mCollisionBody->mShape;
    shape->mFlags = shape->mFlags & ~0x700 | 0x100;
    mMessageEvent = new MessageEvent("\211\306\202\314\224\340\203\201\203\142\203\132\201\133\203\127" /* 家の扉メッセージ */, 0, 0, true);
    mFlags |= 2;
}

MojDoorHouse::~MojDoorHouse()
{

}
