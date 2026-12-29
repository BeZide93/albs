#include "Actor/Object/MojDoorOre.hpp"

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

MojDoorOre::MojDoorOre(ActorParam* a1)
    : InteractDoorBase(a1)
{
    s32 paneName;
    sead::SafeString* safeString;
    mModel = createModel(0, 0, 0, true, 0, 0);
    updateModelMatrix();
    initShape(0);
    createCollisionBody(0.2f, 0.0f, 0.0f);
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
            paneName = (s32)"DoorHouse_LockKey_01";
            safeString = &mMessageLabel;
        } else {
            if (args != 2) goto L3D;
            paneName = (s32)"DoorHouse_LockKey_02";
            safeString = &mMessageLabel;
        }
        safeString->mStringTop = (const char*)paneName;
    }
L3D:;
    mCollisionBody->mShape->mAttribute = 0x64;
    CollisionShape* shape = mCollisionBody->mShape;
    shape->mFlags = shape->mFlags & ~0x700 | 0x100;
    mMessageEvent = new MessageEvent("\215\172\220\316\211\256\202\314\224\340\203\201\203\142\203\132\201\133\203\127" /* 鉱石屋の扉メッセージ */, 0, 0, true);
    mFlags |= 2;
}

MojDoorOre::~MojDoorOre()
{

}
