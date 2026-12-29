#include "Actor/Object/AreaDropKinStaTree.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorMgrFind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaDropKinStaTree::drop()
{
    sead::Vector3f minPosition;
    sead::Vector3f maxPosition;
    sead::Vector3f areaSize;
    s32 idFilter[2];
    minPosition = mPosition;
    maxPosition = mPosition;
    CollisionShape* areaShape = mAreaShape;
    if (areaShape) {
        f32 x = field<f32>(areaShape, 0x58);
        f32 x2 = field<f32>(areaShape, 0x5C);
        areaSize.z = field<f32>(areaShape, 0x60);
        areaSize.x = x;
        areaSize.y = x2;
        minPosition.setMulAdd(-0.5f, areaSize, minPosition);
        maxPosition.setMulAdd(0.5f, areaSize, maxPosition);
        s32 cActorId_ObjKinSta2 = cActorId_ObjKinSta;
        field<s32>(idFilter, 0x0) = (s32)data_006E5CD0;
        field<s32>(idFilter, 0x4) = cActorId_ObjKinSta2;
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        while (actors != end) {
            ActorBase** found = sActorMgr->mTable.findNextIf(idFilter, actors);
            if (found == end) break;
            ActorBase* kinSta = *found;
            if (kinSta) {
                f32 kinStaX = field<f32>(kinSta, 0x3D0);
                if (minPosition.x <= kinStaX && kinStaX <= maxPosition.x) {
                    f32 kinStaZ = field<f32>(kinSta, 0x3D8);
                    if (kinStaZ >= minPosition.z && kinStaZ <= maxPosition.z) ((ObjKinSta*)kinSta)->breakOut();
                }
            }
            actors = &found[1];
        }
    }
}

AreaDropKinStaTree::~AreaDropKinStaTree()
{

}

void ObjKinSta::breakOut()
{
    if ((u8)mStateMachine.mState != cState_Stop) return;
    mStateMachine.change(cState_BrokeOut);
}

sead::SafeString* AreaDropKinStaTree::getEventPlayerName()
{
    return &sEmptyString;
}
