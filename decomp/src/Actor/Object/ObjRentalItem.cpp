#include "Actor/Object/ObjRentalItem.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcFortuneShopBase.hpp"
#include "Actor/Npc/NpcShopManItemBase.hpp"
#include "Actor/Npc/NpcShopManMagicBase.hpp"
#include "Actor/Npc/NpcShopManMagicBaseParts.hpp"
#include "Actor/Npc/NpcShopManRentalBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/ShopItemRequest.hpp"
#include "Actor/ShopKind.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool ObjRentalItem::preCalc()
{
    u16 actionWait = mActionWait;
    if (actionWait != 0) mActionWait = actionWait - 1;
    return Actor::preCalc();
}

s32 ObjRentalItem::startAction(ActionInfo* info)
{
    s32 v = notifyShopkeeper(true);
    if (v != 0) v = 0xD;
    return v;
}

void ObjRentalItem::executeSoldOut()
{

}

void ObjRentalItem::initKind(s32* state, s32* model, s32* soldOutModel, s32* rentedOutModel)
{
    s32 item_;
    bool v6;
    s32 actorId = getActorId();
    if (actorId != cActorId_ObjRentalItem) {
        if (actorId != cActorId_ObjGtEvBottleEmpty) {
            if (actorId != cActorId_ObjPotShop) {
                if (actorId != cActorId_ObjHeartShop) {
                    if (actorId == cActorId_ObjStoneBeauty) {
                        mShopKind = cShopKind_Item;
                        mItem = 3;
                        bool v3 = isFlagOn(0);
                        if (v3 && sPlayerMgr->getItemLevel(0x1D) == 0) goto L4E;
                        goto L82;
                    }
                    if (actorId == cActorId_ObjGtEvShield) {
                        mShopKind = cShopKind_Item;
                        mItem = 4;
                        return;
                    }
                    if (actorId == cActorId_ObjFruitEscape) {
                        item_ = 5;
                    } else {
                        if (actorId != cActorId_ObjFruitStop) {
                            if (actorId == cActorId_ObjGtEvHintGlasses) {
                                mMaterialAnim = 2;
                                mMaterialFrame = 0;
                                mShopKind = cShopKind_Fortune;
                                mItem = 0;
                                s32 itemLevel = sPlayerMgr->getItemLevel(0xE);
                                if ((u32)itemLevel >= 2) {
                                    *state = 1;
                                    *model = -1;
                                }
                                return;
                            }
                            if (actorId != cActorId_ObjDisplayBee) {
                                if (actorId != cActorId_ObjDisplayFairy) return;
                                mShopKind = cShopKind_Item;
                                mItem = 9;
                                return;
                            }
                            mShopKind = cShopKind_Item;
                            mMaterialAnim = 1;
                            s32 beeFrame = (s8)(u16)mArgs[1];
                            mMaterialFrame = beeFrame;
                            item_ = beeFrame == 0 ? 7 : 8;
                            goto L96;
                        }
                        item_ = 6;
                    }
                    mShopKind = cShopKind_Item;
                L96:;
                    mItem = item_;
                    return;
                }
                mShopKind = cShopKind_Item;
            } else {
                mMaterialAnim = 0;
                s32 potionKind = (s8)(u16)mArgs[1];
                mMaterialFrame = potionKind;
                if (potionKind == 0) {
                    mShopKind = cShopKind_ItemOrMagic;
                    mItem = 0;
                    return;
                }
                if (potionKind == 1) {
                    mShopKind = cShopKind_Magic;
                    mItem = 1;
                    return;
                }
                if (potionKind != 2) {
                    if (potionKind == 3) {
                        mShopKind = cShopKind_Magic;
                        mItem = 3;
                    }
                    return;
                }
                mShopKind = cShopKind_Magic;
            }
            mItem = 2;
            return;
        }
        mShopKind = cShopKind_Item;
        mItem = 1;
        v6 = isFlagOn(0);
        if (!v6) goto L4E;
    L82:;
        *state = 2;
        *model = -1;
    L4E:;
        *soldOutModel = 1;
        return;
    }
    mShopKind = cShopKind_Rental;
    s32 rentalItem = (u8)(u16)mArgs[1];
    mItem = rentalItem;
    if ((u32)rentalItem >= 0xA) mItem = 0;
    if (mItem != 1 || !isFlagOn(0) || isFlagOn(1)) {
        s32 item = mItem;
        if (item >= 0xA) item = 0;
        s32 itemLevel2 = sPlayerMgr->getItemLevel(sRentalItems[item]);
        if (itemLevel2 == 0) {
            *model = mItem;
            *rentedOutModel = 0xB;
        } else {
            *state = 2;
            *model = -1;
            *rentedOutModel = (u32)itemLevel2 > 1 ? -1 : 0xB;
        }
        *soldOutModel = 0xA;
        return;
    }
    *state = 2;
    *rentedOutModel = 0xB;
    *model = -1;
    *soldOutModel = -1;
}

void ObjRentalItem::enterNone()
{
    ActorModel* soldOutModel = mSoldOutModel;
    if (soldOutModel) soldOutModel->setVisible(false);
    ActorModel* rentedOutModel = mRentedOutModel;
    if (rentedOutModel) rentedOutModel->setVisible(false);
    ActorModel* model = mModel;
    if (model) model->setVisible(false);
    CollisionBody* body = mBody;
    if (body) body->mIsEnabled = false;
    mRequest = cShopItemRequest_None;
}

void ObjRentalItem::enterSale()
{
    ActorModel* soldOutModel = mSoldOutModel;
    if (soldOutModel) soldOutModel->setVisible(false);
    ActorModel* rentedOutModel = mRentedOutModel;
    if (rentedOutModel) rentedOutModel->setVisible(false);
    CollisionBody* body = mBody;
    if (body) body->mIsEnabled = true;
}

void ObjRentalItem::enterSoldOut()
{
    ActorModel* model = mModel;
    if (model) model->setVisible(false);
    s32 v3 = 0;
    if (mShopKind == cShopKind_Rental && mRequest != cShopItemRequest_SellOut) {
        if (mItem != 1 || !isFlagOn(0) || isFlagOn(1)) {
            s32 item = mItem;
            if (item >= 0xA) item = 0;
            if (sPlayerMgr->getItemLevel(sRentalItems[item]) != 1 && mRequest != cShopItemRequest_RentOut) goto L2C;
        }
        v3 = 1;
    }
L2C:;
    ActorModel* rentedOutModel = mRentedOutModel;
    if (rentedOutModel) {
        rentedOutModel->mTiltBackRate = 0.0f;
        mRentedOutModel->setVisible(v3);
    }
    ActorModel* soldOutModel = mSoldOutModel;
    if (soldOutModel) {
        soldOutModel->mTiltBackRate = 0.0f;
        mSoldOutModel->setVisible(v3 ^ 1);
    }
    CollisionBody* body = mBody;
    if (body) body->mIsEnabled = true;
    mRequest = cShopItemRequest_None;
}

void ObjRentalItem::updateModels()
{
    sead::Vector3f vector;
    f32 x;
    f32 y;
    vector = mPosition;
    ActorModel* model = mModel;
    if (model) {
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &vector);
        mModel->updateMatrix();
    }
    ActorModel* soldOutModel = mSoldOutModel;
    if (soldOutModel) {
        soldOutModel->mFlags |= 0x40000000;
        makeMatrixY(&soldOutModel->mMatrix, mAngle, &vector);
        mSoldOutModel->updateMatrix();
    }
    ActorModel* rentedOutModel = mRentedOutModel;
    if (rentedOutModel) {
        rentedOutModel->mFlags |= 0x40000000;
        makeMatrixY(&rentedOutModel->mMatrix, mAngle, &vector);
        mRentedOutModel->updateMatrix();
    }
    CollisionShape* shape = mShape;
    f32 x25 = vector.y + 0.5f;
    shape->mPosition.x = vector.x;
    shape->mPosition.y = x25;
    shape->mPosition.z = vector.z;
    shape->update();
    f32 x30 = mPosition.x;
    vector.y = mPosition.y;
    f32 x31 = mPosition.z;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    y = playerPosition->y;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition.x = x30;
    interactShape->mPosition.y = y + 0.5f;
    interactShape->mPosition.z = x31;
    interactShape->update();
    mPlayerY = y;
}

void ObjRentalItem::calc()
{
    f32 x;
    ShopItemRequest request = mRequest;
    if (request == cShopItemRequest_Remove) {
        mStateMachine.change(cState_None);
    } else if (request == cShopItemRequest_RentOut || request == cShopItemRequest_SellOut) {
        mEventPlayer.setVariation(1);
        mStateMachine.change(cState_SoldOut);
    }
    mStateMachine.execute();
    if (mShopKind == cShopKind_Fortune && mItem == 0) {
        Animator* materialAnimator = mMaterialAnimator;
        if (materialAnimator) {
            materialAnimator->update();
            mMaterialAnimator->apply(mModel, 0);
        }
    }
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 y = playerPosition->y;
    f32 heightChange = mPlayerY - y;
    if (!(-0.001f <= heightChange) || !(0.001f >= heightChange)) {
        CollisionShape* interactShape = mInteractShape;
        f32 z = mPosition.z;
        interactShape->mPosition.x = mPosition.x;
        interactShape->mPosition.y = y + 0.5f;
        interactShape->mPosition.z = z;
        interactShape->update();
        mPlayerY = y;
    }
}

void ObjRentalItem::executeNone()
{

}

void ObjRentalItem::executeSale()
{

}

ObjRentalItem::ObjRentalItem(ActorParam* param)
    : InteractActor(param)
{
    s32 bd8[41];
    mModelResource = NULL;
    mSoldOutModelResource = NULL;
    mModel = NULL;
    mSoldOutModel = NULL;
    mRentedOutModelResource = NULL;
    mRentedOutModel = NULL;
    mStateMachine.mOwner = NULL;
    mMaterialAnimator = NULL;
    mRentedOutAnimator = NULL;
    mShape = createShape(0);
    mBody = new CollisionBody();
    mPlayerY = 0.0f;
    mActionWait = 0;
    mItem = 0;
    mShopKind = cShopKind_Rental;
    mMaterialAnim = 0;
    mRequest = cShopItemRequest_None;
    mMaterialFrame = -1;
    field<s32>(bd8, 0x78) = -1;
    field<s32>(bd8, 0x0) = (s32)bd8 + 0x7C;
    field<s32>(bd8, 0x74) = 0;
    field<s32>(bd8, 0x7C) = -1;
    field<s32>(bd8, 0x80) = 0;
    initKind((s32*)((s32)bd8 + 0x74), (s32*)((s32)bd8 + 128), (s32*)((s32)bd8 + 0x78), (s32*)field<s32>(bd8, 0x0));
    createInteractShape(0);
    s32 modelIndex = field<s32>(bd8, 0x80);
    if (modelIndex != -1) {
        mModelResource = mProfile->mModelResources[modelIndex];
        s8 materialFrame = mMaterialFrame;
        field<s32>(bd8, 0x0) = 0;
        field<s32>(bd8, 0x4) = 0;
        mModel = createActorModel(mProfile, (materialFrame >> 0x1F) + 1, modelIndex, 0, field<s32>(bd8, 0x0), field<s32>(bd8, 0x4));
        if (mMaterialFrame >= 0) {
            Animator* animator = createAnimator(1, false);
            mMaterialAnimator = animator;
            animator->loadResource(0, sObjRentalItemMaterialAnimNames[mMaterialAnim], mModelResource);
            mMaterialAnimator->createBuffers(-1, -1, NULL);
            field<s32>(bd8, 0x4) = 3;
            field<s32>(bd8, 0x8) = (s32)bd8 + 0xC;
            field<s32>(bd8, 0x54) = 0xA;
            field<u8>(bd8, 0x58) = 0;
            field<s32>(bd8, 0x0) = 1;
            field<s32>(bd8, 0xC) = 0;
            field<f32>(bd8, 0x10) = 0.0f;
            field<f32>(bd8, 0x14) = 1.0f;
            field<f32>(bd8, 0x18) = -1.0f;
            field<f32>(bd8, 0x1C) = 1.0f;
            field<s8>(bd8, 0x20) = -1;
            mMaterialAnimator->play((AnimRequest*)bd8);
            AnimTrack* tracks = mMaterialAnimator->mTracks;
            f32 x33 = (f32)mMaterialFrame;
            if (tracks->mFrame != x33) {
                tracks->mFrame = x33;
                tracks->mIsFrameSet = true;
            }
            mMaterialAnimator->apply(mModel, 0);
        }
    }
    s32 soldOutIndex = field<s32>(bd8, 0x78);
    if (soldOutIndex != -1) {
        mSoldOutModelResource = mProfile->mModelResources[soldOutIndex];
        field<s32>(bd8, 0x0) = 0;
        field<s32>(bd8, 0x4) = 0;
        mSoldOutModel = createActorModel(mProfile, 1, soldOutIndex, 0, field<s32>(bd8, 0x0), field<s32>(bd8, 0x4));
    }
    s32 rentedOutIndex = field<s32>(bd8, 0x7C);
    if (rentedOutIndex != -1) {
        mRentedOutModelResource = mProfile->mModelResources[rentedOutIndex];
        field<s32>(bd8, 0x0) = 0;
        field<s32>(bd8, 0x4) = 0;
        mRentedOutModel = createActorModel(mProfile, 1, rentedOutIndex, 0, field<s32>(bd8, 0x0), field<s32>(bd8, 0x4));
        mRentedOutAnimator = createAnimator(0xA, false);
        mRentedOutAnimator->loadResource(0, "RentedOut", mRentedOutModelResource);
        mRentedOutAnimator->createBuffers(-1, -1, NULL);
        field<s32>(bd8, 0xC) = 3;
        field<s32>(bd8, 0x10) = (s32)bd8 + 0x14;
        field<s32>(bd8, 0x5C) = 0xA;
        field<u8>(bd8, 0x60) = 0;
        field<s32>(bd8, 0x8) = 1;
        field<s32>(bd8, 0x14) = 0;
        field<f32>(bd8, 0x18) = 0.0f;
        field<f32>(bd8, 0x1C) = 1.0f;
        field<f32>(bd8, 0x20) = -1.0f;
        field<f32>(bd8, 0x24) = 1.0f;
        field<s8>(bd8, 0x28) = -1;
        mRentedOutAnimator->play((AnimRequest*)((s32)bd8 + 8));
        AnimTrack* tracks2 = mRentedOutAnimator->mTracks;
        f32 x62 = (f32)(u32)mItem;
        if (tracks2->mFrame != x62) {
            tracks2->mFrame = x62;
            tracks2->mIsFrameSet = true;
        }
        mRentedOutAnimator->apply(mRentedOutModel, 0);
    }
    mBody->mShape = mShape;
    field<s32>(bd8, 0x84) = mId;
    mBody->setOwner((s32*)((s32)bd8 + 0x84));
    mBody->mRoom = (u16)mRoom;
    updateModels();
    registerInteractCollider();
    sCollisionMgr->addStaticBody(mBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Sale, "cState_Sale", &ObjRentalItem::enterSale, &ObjRentalItem::executeSale, NULL);
    mStateMachine.registerState(cState_None, "cState_None", &ObjRentalItem::enterNone, &ObjRentalItem::executeNone, NULL);
    mStateMachine.registerState(cState_SoldOut, "cState_SoldOut", &ObjRentalItem::enterSoldOut, &ObjRentalItem::executeSoldOut, NULL);
    mStateMachine.change(field<s32>(bd8, 0x74));
}

s32 ObjRentalItem::getAction(ActionInfo* info)
{
    return mActionWait == 0 && (u8)mStateMachine.mState != cState_None ? 0xD : 0;
}

// True when the shopkeeper who sells these goods is near; with startsTalk the shopkeeper is told what is being bought.
bool ObjRentalItem::notifyShopkeeper(bool startsTalk)
{
    s32 b20[2];
    ActorBase* shopkeeper;
    ShopKind shopKind = mShopKind;
    if (shopKind == cShopKind_Rental) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManRental, sActorMgr2->mTable.mActors);
            if (sActorMgr2->mTable.mEnd != entry) {
                for (;;) {
                    shopkeeper = *entry;
                    if (shopkeeper) break;
                    entry = sActorMgr2->findNextActor(cActorId_NpcShopManRental, &entry[1]);
                    if (sActorMgr2->mTable.mEnd == entry) return false;
                }
                if (!startsTalk) return true;
                field<s32>(b20, 0x0) = mId;
                ((NpcShopManRentalBase*)shopkeeper)->setGoods((s32*)b20, &mPosition, mItem, mArgs[2], mArgs[3]);
                return true;
            }
        }
    } else if (shopKind == cShopKind_Magic) {
        if (notifyShopManMagic(startsTalk) || notifyShopManMagicUra(startsTalk)) return true;
    } else if (shopKind == cShopKind_Item) {
        if (notifyStallkeeper(startsTalk) || notifyShopManItem(startsTalk) || notifyShopManItemUra(startsTalk) || notifyShopManItemLake(startsTalk) || notifyShopManItemLakeUra(startsTalk)) return true;
    } else if (shopKind == cShopKind_ItemOrMagic) {
        if (notifyStallkeeper(startsTalk) || notifyShopManItem(startsTalk) || notifyShopManItemUra(startsTalk) || notifyShopManItemLake(startsTalk) || notifyShopManItemLakeUra(startsTalk) || notifyShopManMagic(startsTalk) || notifyShopManMagic(startsTalk)) return true;
    } else if (shopKind == cShopKind_Fortune && (notifyFortuneGirl(startsTalk) || notifyFortuneUra(startsTalk))) {
        return true;
    }
    return false;
}

bool ObjRentalItem::notifyShopManItem(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManItem, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManItem, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManItemBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyShopManMagic(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManMagic, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManMagic, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManMagicBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyStallkeeper(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManStallkeeper, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManStallkeeper, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManItemBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyFortuneGirl(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcFortuneGirl, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcFortuneGirl, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcFortuneShopBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyShopManItemUra(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManItemUra, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManItemUra, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManItemBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyShopManItemLake(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManItemLake, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManItemLake, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManItemBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyShopManMagicUra(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManMagicUra, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManMagicUra, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManMagicBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyFortuneUra(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManFortuneUra, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManFortuneUra, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcFortuneShopBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

bool ObjRentalItem::notifyShopManItemLakeUra(bool startsTalk)
{
    s32 b20;
    ActorBase* shopkeeper;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** entry = sActorMgr2->findNextActor(cActorId_NpcShopManItemLakeUra, sActorMgr2->mTable.mActors);
        if (sActorMgr2->mTable.mEnd != entry) {
            for (;;) {
                shopkeeper = *entry;
                if (shopkeeper) {
                    f32 x5 = mPosition.x - field<f32>(shopkeeper, 0x3D0);
                    f32 x6 = mPosition.y - field<f32>(shopkeeper, 0x3D4);
                    f32 x7 = mPosition.z - field<f32>(shopkeeper, 0x3D8);
                    if (x5 * x5 + x6 * x6 + x7 * x7 < 100.0f) break;
                }
                entry = sActorMgr2->findNextActor(cActorId_NpcShopManItemLakeUra, &entry[1]);
                if (sActorMgr2->mTable.mEnd == entry) return false;
            }
            if (startsTalk) {
                b20 = mId;
                ((NpcShopManItemBase*)shopkeeper)->setGoods(&b20, &mPosition, mItem, mArgs[2], 0);
            }
            return true;
        }
    }
    return false;
}

void NpcShopManRentalBase::setGoods(s32* actorId, sead::Vector3f* position, u8 item, s32 rentalPrice, u16 price)
{
    f32 x;
    s32 v = rentalPrice;
    bool v2 = isRentalHalfPrice();
    s32 actorId2 = *actorId;
    if (v2) v = (u32)v >> 1;
    mGoodsId = actorId2;
    mGoodsPosition.x = position->x;
    mGoodsPosition.y = position->y;
    mGoodsPosition.z = position->z;
    mGoods = item;
    mRentalPrice = v;
    mPrice = price;
    ShopKind shopKind = mShopKind;
    mGoodsTalker.mItem = item;
    mGoodsTalker.mRentalPrice = v;
    mGoodsTalker.mPrice = price;
    mGoodsTalker.mShopKind = shopKind;
    mGoodsTalker.mIsBuying = false;
    mShopEventState = cShopEventState_Start;
}
