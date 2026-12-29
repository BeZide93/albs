#include "Actor/AreaGroundColor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Area/AreaGroundColor_40C.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069446C;
extern s32 data_00694470;
extern s32 sAreaGroundColorMasks[2];

void AreaGroundColor::postCalc(s32 result)
{
    Actor::postCalc(result);
}

void AreaGroundColor::calc()
{
    s32 masks[3];
    copy<2>(masks, (void*)sAreaGroundColorMasks);
    checkHitInRoom(mShape, (ContactDelegate*)&mListenerDelegate, masks[mTargetKind], (ContactDelegate*)&mListenerDelegate, NULL);
}

AreaGroundColor::AreaGroundColor(ActorParam* param)
    : Actor(param)
{
    s32 v = data_0069446C;
    s32 v2 = data_00694470;
    mListenerDelegate.mListener = &((AreaGroundColor_40C&)*this);
    mListenerDelegate.mFunction[0] = v;
    mListenerDelegate.mFunction[1] = v2;
    CollisionShape* collisionShape = createShape(0);
    mShape = collisionShape;
    s32 args = param->mArgs[2];
    if (args < 0) {
        args = 0;
    } else if (args > 1) {
        args = 1;
    }
    mTargetKind = args;
    collisionShape->mPosition = mPosition;
    mShape->mAttribute = 0x247;
    mShape->update();
}

AreaGroundColor::~AreaGroundColor()
{

}

sead::SafeString* AreaGroundColor::getEventPlayerName()
{
    return &sEmptyString;
}
