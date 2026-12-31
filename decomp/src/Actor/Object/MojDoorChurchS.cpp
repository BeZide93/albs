#include "Actor/Object/MojDoorChurchS.hpp"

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

MojDoorChurchS::MojDoorChurchS(ActorParam* param)
    : InteractDoorBase(param)
{
    s32 messageLabel;
    sead::SafeString* label;
    mModel = createModel(0, 0, 0, true, 0, 0);
    updateModelMatrix();
    initShape(0);
    createCollisionBody(0.4f, 0.0f, 0.0f);
    initAnimator(2);
    for (s32 i = 0; i < 2; i++) {
        setAnimResource(i, sMojDoorHouseAnimNames[i]);
    }
    startAnimator();
    s16 args = mArgs[1];
    if (args == 0) {
        mMessageLabel.mStringTop = "DoorHouse_LockKey_00";
    } else {
        if (args == 1) {
            messageLabel = (s32)"DoorHouse_LockKey_01";
            label = &mMessageLabel;
        } else {
            if (args != 2) goto L3D;
            messageLabel = (s32)"DoorHouse_LockKey_02";
            label = &mMessageLabel;
        }
        label->mStringTop = (const char*)messageLabel;
    }
L3D:;
    mCollisionBody->mShape->mAttribute = 0x64;
    CollisionShape* shape = mCollisionBody->mShape;
    shape->mFlags = shape->mFlags & ~0x700 | 0x100;
    mMessageEvent = new MessageEvent("\213\263\211\357\202\314\224\340\201\151\217\254\201\152\203\201\203\142\203\132\201\133\203\127" /* 教会の扉（小）メッセージ */, 0, 0, true);
    mFlags |= 2;
}

MojDoorChurchS::~MojDoorChurchS()
{

}
