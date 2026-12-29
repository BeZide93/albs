#include "Layout/GameDrawVisitor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/S_00725B44.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/EffectLightInfo.hpp"
#include "Layout/Bounding.hpp"
#include "Layout/PaneBatchDraw.hpp"
#include "Layout/PaneBatchPicture.hpp"
#include "Layout/PartsPane.hpp"
#include "Layout/TextBox.hpp"
#include "Library/CompareText.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutParts.hpp"
#include "Library/LayoutPicture.hpp"
#include "Library/LayoutWindow.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StaffrollStage.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

s32 compareResourceName(GameResource* resource, const sead::SafeString& name)
{
    if (resource->mName.isEqual(name)) return 0;
    return -1;
}

void func_004371CC()
{

}

StaffrollStage::~StaffrollStage()
{

}

void func_004371D4()
{

}

bool GameDrawVisitor::visitParts(PartsPane* parts)
{
    s32 alpha;
    if (!parts->mIsBatchMember) {
        if (!parts->mIsBatchLeader) {
            if ((parts->mFlags & 2) != 0) {
                alpha = parts->mAlpha;
                if (alpha == 0) return alpha;
            }
            return true;
        }
        if (parts->mGlobalAlpha != 0) mCommand = drawPaneBatch(mDrawer, mCommand, parts->mBatch, mDrawInfo);
    }
    alpha = 0;
    return alpha;
}

bool GameDrawVisitor::visitWindow(nw::lyt::Window* window)
{
    s32 alpha;
    if (window->mGlobalAlpha != 0) {
        nw::lyt::Drawer* drawer = mDrawer;
        mCommand = drawer->drawWindow(mCommand, window, mDrawInfo);
    }
    if ((window->mFlags & 2) != 0) {
        alpha = window->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool GameDrawVisitor::visitPicture(nw::lyt::Picture* picture)
{
    s32 alpha;
    if (picture->mGlobalAlpha != 0) {
        nw::lyt::Drawer* drawer = mDrawer;
        mCommand = drawer->drawPicture(mCommand, picture, mDrawInfo);
    }
    if ((picture->mFlags & 2) != 0) {
        alpha = picture->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool GameDrawVisitor::visitTextBox(nw::lyt::TextBox* textBox)
{
    s32 alpha;
    if (textBox->mGlobalAlpha != 0) {
        nw::lyt::Drawer* drawer = mDrawer;
        mCommand = drawer->drawTextBox(mCommand, textBox, mDrawInfo);
    }
    if ((textBox->mFlags & 2) != 0) {
        alpha = textBox->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool GameDrawVisitor::visitBounding(nw::lyt::Bounding* bounding)
{
    s32 alpha;
    if ((bounding->mFlags & 2) != 0) {
        alpha = bounding->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool GameDrawVisitor::visitPane(nw::lyt::Pane* pane)
{
    s32 alpha;
    if ((pane->mFlags & 2) != 0) {
        alpha = pane->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool PaneBatchVisitor::visitParts(nw::lyt::Parts* parts)
{
    s32 alpha;
    if ((parts->mFlags & 2) != 0) {
        alpha = parts->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool PaneBatchVisitor::visitPicture(nw::lyt::Picture* picture)
{
    s32 alpha;
    if (picture->mGlobalAlpha != 0) mCommand = drawBatchPicture(mDrawer, mCommand, picture, mBatch, mPaneIndex, mDrawInfo);
    if ((picture->mFlags & 2) != 0) {
        alpha = picture->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

EffectLightInfo::~EffectLightInfo()
{

}

s32 compareRoomHeight(MapRoom* a, MapRoom* b)
{
    f32 heightA = a->mFloorHeight;
    f32 heightB = b->mFloorHeight;
    return heightA < heightB ? -1 : (heightA > heightB ? 1 : 0);
}

void destroyIfOnFarFloor(ActorBase* actor, s32 floor)
{
    if (actor->mParamProfile->mShapeTable.mSpawnKind == 2) {
        MapRoom* room = sMapMgr->getRoom(actor->mRoom);
        s16 roomFloor = room->mParam.mArgs[1];
        if ((u32)roomFloor < (u32)(floor - 1) || (u32)(floor + 1) < (u32)roomFloor) {
            s32 actorId = ((ActorParam*)&actor->mParamProfile)->getActorId();
            if (actorId == cActorId_MojLiftJumpStandL && (u16)actor->mArgs[3] != 0) {
                s16 standFloor = room->mParam.mArgs[1];
                if (standFloor >= 7 && standFloor <= 9) return;
            }
            Actor* castActor = sead::DynamicCast<Actor>(actor);
            if (castActor) ((EventPlayerHost&)*castActor).sf58(0);
            actor->mIsDead = true;
        }
    }
}

void destroyIfInRoom(ActorBase* actor, s32 room)
{
    Actor* castActor;
    ActorBase* actorBase = actor;
    s32 actorId = actorBase->mId;
    ActorShapeTable* shapeTable = &actor->mParamProfile->mShapeTable;
    S_00725B44** playerId = (S_00725B44**)sPlayerMgr->getPlayerId();
    if ((u32)actorId != (u32)(s32)playerId) {
        playerId = &data_00725B44;
        if (actor->mSerial >= 0) {
            if (shapeTable->mSpawnKind != 1 || actor->mRoom != room) return;
            if (sCarriedId == actorBase->mId) {
                ActorBase* actorBase2 = actorBase;
                actorBase = sead::DynamicCast<CarryObject>(actorBase);
                playerId = (S_00725B44**)actorBase;
                if (!playerId) return;
                goto L76;
            }
            Actor* actor2 = sead::DynamicCast<Actor>(actorBase);
            castActor = actor2 ? actor2 : NULL;
            if (!castActor) goto L53;
        } else {
            if ((actor->unk2C4 & 1) != 0) return;
            s16 actorRoom = actor->mRoom;
            if (actorRoom >= 0 && actorRoom != room) return;
            if (sCarriedId == actorBase->mId) {
                ActorBase* actorBase3 = actorBase;
                actorBase = sead::DynamicCast<CarryObject>(actorBase);
                playerId = (S_00725B44**)actorBase;
                if (playerId) goto L76;
                return;
            }
            Actor* actor4 = sead::DynamicCast<Actor>(actorBase);
            castActor = actor4 ? actor4 : NULL;
            if (!castActor) goto L53;
        }
        ((EventPlayerHost&)*castActor).sf58(0);
    L53:;
        actorBase->mIsDead = true;
        return;
    L76:;
        vcall<void>(playerId, 0x64);
    }
}

void func_004377E0()
{

}

void func_004377E4()
{

}

void func_004377E8()
{

}
