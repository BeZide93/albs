#include "Actor/Object/MassTree.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/ActorIdRingBuffer.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/AreaDropBase.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjApple.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void func_004D74E0();
extern f32 data_0069E8A8;
extern f32 data_0069E8AC;
extern u8 data_006F4DAC[];
extern s32 sMassTreeJointNamesGuard;
extern u8 data_0076CB60[];
extern u8 data_0076CB68[];
extern u8 data_0076CB70[];
extern u8 data_0076CB78[];
extern u8 data_0076CB80[];
extern u8 data_0076CB88[];
extern u8 data_0076CB90[];
extern u8 data_0076CB98[];
extern u8 data_0076CBA0[];
extern u8 data_0076CBA8[];
extern u8 data_0076CBB0[];
extern u8 data_0076CBB8[];
extern u8 data_0076CBC0[];
extern u8 data_0076CBC8[];
extern u8 data_0076CBD0[];
extern u8 data_0076CBD8[];
extern u8 data_0076CBE0[];
extern u8 data_0076CBE8[];
extern u8 data_0076CBF0[];

void MassBase::randomizeAngles(s32 range, sead::Random* random)
{
    MassBlock** p = mBlocks.ptrs();
    MassBlock** end = &p[mBlocks.mPtrNum];
    while (p != end) {
        MassBlock* block = *p;
        p = &p[1];
        block->mAngleY = (!random ? &sPadMgr->mRandom : random)->getU32(range - -range) - range;
    }
}

// Sets its event flag as soon as the player has come close to the tree.
void ShadowLinkMgr::checkAppleTreeSeen(sead::Vector3f* position)
{
    if (!sEventMgr->isFlagOn(0x385)) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 diffX = position->x - playerPosition->x;
        f32 diffZ = position->z - playerPosition->z;
        if (diffX * diffX + diffZ * diffZ <= 25.0f) sEventMgr->setFlag(0x385, true);
    }
}

void MassTree::spawnApples()
{
    sead::Vector3f applePosition;
    s32 parentId;
    s32 applesPerTree;
    f32 x;
    s32 nextTreeIndex;
    if (mIsAppleTree) {
        bool wasDropped = sActorMgr->mCourseWork->mTreeFlags.isRemoved(0);
        if (wasDropped) {
            mAreApplesDropped = true;
        } else {
            if ((sMassTreeJointNamesGuard & 1) == 0 && __cxa_guard_acquire(&sMassTreeJointNamesGuard) != 0) {
                new ((void*)sMassTreeJointNames) sead::SafeString("locator1");
                new ((void*)data_0076CB60) sead::SafeString("locator2");
                new ((void*)data_0076CB68) sead::SafeString("locator3");
                new ((void*)data_0076CB70) sead::SafeString("locator4");
                new ((void*)data_0076CB78) sead::SafeString("locator5");
                new ((void*)data_0076CB80) sead::SafeString("locator6");
                new ((void*)data_0076CB88) sead::SafeString("locator7");
                new ((void*)data_0076CB90) sead::SafeString("locator8");
                new ((void*)data_0076CB98) sead::SafeString("locator9");
                new ((void*)data_0076CBA0) sead::SafeString("locator10");
                new ((void*)data_0076CBA8) sead::SafeString("locator11");
                new ((void*)data_0076CBB0) sead::SafeString("locator12");
                new ((void*)data_0076CBB8) sead::SafeString("locator13");
                new ((void*)data_0076CBC0) sead::SafeString("locator14");
                new ((void*)data_0076CBC8) sead::SafeString("locator15");
                new ((void*)data_0076CBD0) sead::SafeString("locator16");
                new ((void*)data_0076CBD8) sead::SafeString("locator17");
                new ((void*)data_0076CBE0) sead::SafeString("locator18");
                new ((void*)data_0076CBE8) sead::SafeString("locator19");
                new ((void*)data_0076CBF0) sead::SafeString("locator20");
            }
            ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
            if (!sShadowLinkMgr2) {
                applesPerTree = 3;
            } else {
                s32 appleNum = sShadowLinkMgr2->getAppleNum();
                applesPerTree = appleNum > 0x14 ? 0x14 : appleNum;
            }
            MassTreeUnit* trees = mTrees;
            s32 treeIndex = 0;
            s32 treeNum = mTreeNum;
            s32 lastTreeNo = -1;
            if (treeNum != 0) {
                do {
                    s32 treeNo = lastTreeNo + 1;
                    lastTreeNo = treeNo;
                    ActorModel* model = trees[treeIndex].mModel;
                    for (s32 i = 0; i < applesPerTree; i++) {
                        s32 joint = model->findJoint(sMassTreeJointNames[i]);
                        s32 isGreen = 0;
                        sead::Matrix34f* jointMatrix = &model->mSkeletonState->mMatrices[joint];
                        applePosition.x = jointMatrix->m[0][3];
                        applePosition.y = jointMatrix->m[1][3];
                        applePosition.z = jointMatrix->m[2][3];
                        sead::Random* random = &sPadMgr->mRandom;
                        if (random && random->getU32(0x64) < 2) isGreen = 1;
                        parentId = mId;
                        spawnTreeApple(&applePosition, &parentId, (s16)treeNo, (s16)joint, isGreen);
                    }
                    nextTreeIndex = treeIndex + 1;
                    treeIndex++;
                } while (nextTreeIndex != treeNum);
            }
        }
    }
}

void MassTree::createTrees()
{
    s32 ownerId3;
    s32 ownerId2;
    s32 ownerId;
    s32 b50;
    MassTreeUnit* trees2;
    f32 z;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* newTrees = operator new[](ptrNum * 7 << 3, NULL, 4);
        if (newTrees) __aeabi_vec_ctor_nocookie_nodtor(newTrees, (void*)&func_004D74E0, 0x38, ptrNum);
        if (newTrees) {
            mTrees = (MassTreeUnit*)newTrees;
            mTreeNum = ptrNum;
        }
    }
    getActorId();
    s32 actorId2 = getActorId();
    s32 isBigTree = actorId2 != cActorId_MassTree && actorId2 != cActorId_MassTreeD && actorId2 != cActorId_MassTreeLightYellow && actorId2 != cActorId_MassTreeDarkYellow && actorId2 != cActorId_MassTreeDarkRed && actorId2 != cActorId_MassTreeApple ? 0 : 1;
    MassBlock** p3 = mBlocks.ptrs();
    MassBlock** end = &p3[mBlocks.mPtrNum];
    if (isBigTree == 0) {
        s32 i = 0;
        while (p3 != end) {
            MassTreeUnit* treeNum = (MassTreeUnit*)mTreeNum;
            MassTreeUnit* massTreeUnit = treeNum;
            s32 v4 = i;
            if ((u32)(s32)massTreeUnit > (u32)v4) treeNum = &mTrees[i];
            if ((u32)(s32)massTreeUnit <= (u32)v4) treeNum = mTrees;
            treeNum->mModel = mModels.at(i);
            CollisionShape* trunkShape = createShape(0);
            CollisionBody* newTrunkBody = new CollisionBody();
            ((u32)mTreeNum > (u32)i ? &mTrees[i] : mTrees)->mTrunkBody = newTrunkBody;
            MassTreeUnit* trees = mTrees;
            f32 shapeOffsetY = mShapeOffsetY;
            if ((u32)mTreeNum > (u32)i) trees = &trees[i];
            MassBlock* block = *p3;
            CollisionBody* trunkBody = trees->mTrunkBody;
            f32 x17 = block->mPosition.x;
            z = block->mPosition.z;
            f32 x18 = block->mPosition.y + shapeOffsetY;
            trunkShape->mAttribute = 0x64;
            trunkShape->mPosition.x = x17;
            trunkShape->mPosition.y = x18;
            trunkShape->mPosition.z = z;
            trunkShape->update();
            trunkBody->mShape = trunkShape;
            ownerId = mId;
            trunkBody->setOwner(&ownerId);
            trunkBody->mRoom = (u16)mRoom;
            sCollisionMgr->addStaticBody(trunkBody, 2);
            s32 treeNum2 = mTreeNum;
            p3 = &p3[1];
            s32 v12 = treeNum2;
            s32 v13 = i;
            if ((u32)v12 > (u32)v13) {
                trees2 = mTrees;
                treeNum2 = i * 7;
            }
            i++;
            field<u16>((u32)v12 > (u32)v13 ? (u8*)trees2 + treeNum2 * 8 : (u8*)mTrees, 0x34) = -1;
        }
    } else {
        s32 j = 0;
        mShapeOffsetY = 0.0f;
        while (p3 != end) {
            MassTreeUnit* treeNum3 = (MassTreeUnit*)mTreeNum;
            MassTreeUnit* massTreeUnit2 = treeNum3;
            s32 v14 = j;
            if ((u32)(s32)massTreeUnit2 > (u32)v14) treeNum3 = &mTrees[j];
            if ((u32)(s32)massTreeUnit2 <= (u32)v14) treeNum3 = mTrees;
            treeNum3->mModel = mModels.at(j);
            CollisionShape* trunkShape2 = createShape(0);
            MassTreeUnit* trees3 = mTrees;
            if ((u32)mTreeNum > (u32)j) trees3 = &trees3[j];
            trees3->mShape = trunkShape2;
            field<f32>(trunkShape2, 0x58) = 2.4f;
            field<f32>(trunkShape2, 0x5C) = 7.0f;
            field<f32>(trunkShape2, 0x60) = 2.4f;
            CollisionBody* newTrunkBody2 = new CollisionBody();
            ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mTrunkBody = newTrunkBody2;
            sead::Vector3f* blockPosition = &(*p3)->mPosition;
            f32 trunkX2 = blockPosition->x;
            f32 trunkY2 = blockPosition->y + mShapeOffsetY;
            f32 trunkZ2 = blockPosition->z + -0.5f;
            CollisionBody* trunkBody2 = ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mTrunkBody;
            trunkShape2->mAttribute = 0x64;
            trunkShape2->mPosition.x = trunkX2;
            trunkShape2->mPosition.y = trunkY2;
            trunkShape2->mPosition.z = trunkZ2;
            trunkShape2->update();
            trunkBody2->mShape = trunkShape2;
            ownerId2 = mId;
            trunkBody2->setOwner(&ownerId2);
            trunkBody2->mRoom = (u16)mRoom;
            sCollisionMgr->addStaticBody(trunkBody2, 2);
            CollisionShape* crownShape = createShape(0);
            field<f32>(crownShape, 0x58) = 3.5f;
            field<f32>(crownShape, 0x5C) = 2.0f;
            field<f32>(crownShape, 0x60) = 3.5f;
            CollisionBody* newCrownBody = new CollisionBody();
            ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mCrownBody = newCrownBody;
            MassTreeUnit* trees4 = mTrees;
            f32 shapeOffsetY2 = mShapeOffsetY;
            if ((u32)mTreeNum > (u32)j) trees4 = &trees4[j];
            MassBlock* block2 = *p3;
            CollisionBody* crownBody = trees4->mCrownBody;
            f32 crownX = block2->mPosition.x;
            f32 crownZ = block2->mPosition.z;
            f32 crownY = block2->mPosition.y + shapeOffsetY2;
            crownShape->mAttribute = 0x245;
            crownShape->mPosition.x = crownX;
            crownShape->mPosition.y = crownY;
            crownShape->mPosition.z = crownZ;
            crownShape->update();
            crownBody->mShape = crownShape;
            b50 = mId;
            crownBody->setOwner(&b50);
            crownBody->mRoom = (u16)mRoom;
            sCollisionMgr->addStaticBody(crownBody, 2);
            CollisionShape* crownShape2 = createShape(0);
            field<f32>(crownShape2, 0x58) = 3.5f;
            field<f32>(crownShape2, 0x5C) = 2.0f;
            field<f32>(crownShape2, 0x60) = 3.5f;
            CollisionBody* newCrownBody2 = new CollisionBody();
            ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mCrownBody2 = newCrownBody2;
            MassTreeUnit* trees5 = mTrees;
            f32 shapeOffsetY3 = mShapeOffsetY;
            if ((u32)mTreeNum > (u32)j) trees5 = &trees5[j];
            CollisionBody* crownBody2 = trees5->mCrownBody2;
            sead::Vector3f* blockPosition2 = &(*p3)->mPosition;
            f32 crownX2 = blockPosition2->x;
            f32 crownZ2 = blockPosition2->z;
            f32 crownY2 = blockPosition2->y + shapeOffsetY3;
            crownShape2->mAttribute = 0x1E6;
            crownShape2->mPosition.x = crownX2;
            crownShape2->mPosition.y = crownY2;
            crownShape2->mPosition.z = crownZ2;
            crownShape2->update();
            crownBody2->mShape = crownShape2;
            ownerId3 = mId;
            crownBody2->setOwner(&ownerId3);
            crownBody2->mRoom = (u16)mRoom;
            sCollisionMgr->addStaticBody(crownBody2, 2);
            if (mIsAppleTree) {
                HitInfo* newHitInfo = new HitInfo();
                ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mHitInfo = newHitInfo;
            }
            sead::Random* random = &sPadMgr->mRandom;
            if (random) {
                MassTreeUnit* tree = (u32)mTreeNum <= (u32)j ? mTrees : &mTrees[j];
                tree->mCheckTimer = random->getU32(0x64);
            }
            j++;
            p3 = &p3[1];
        }
    }
}

bool MassTreeUnit::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

MassTreeUnit::MassTreeUnit()
{
    mState = 0;
    mModel = NULL;
    mShape = NULL;
    mHitInfo = NULL;
    mTrunkBody = NULL;
    mCrownBody = NULL;
    mCrownBody2 = NULL;
    f32 x = data_0069E8A8;
    f32 x2 = data_0069E8AC;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x;
    (f32&)mHitDelegate.mFunction[1] = x2;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x1C) = (s32)data_006F4DAC;
    mDropAreaId = 0;
    mCheckTimer = -1;
}

void MassTree::calc()
{
    s32 b58;
    s32 predicate[7];
    s32 i;
    s32 isInArea;
    CollisionShape* shape3;
    s32 hitMask;
    s32 j = -1;
    s32 treeNum = mTreeNum;
    MassTreeUnit* trees = mTrees;
    for (i = 0; i != treeNum; i++) {
        s32 v = i * 7;
        j++;
        s32 tree = (s32)((u8*)trees + v * 8);
        u8 treeState = field<u8>(tree, 0x0);
        s32 treeModel = field<s32>(trees, v * 8 + 0x4);
        if (treeState == 0) {
            if (mIsAppleTree) {
                if (!mAreApplesDropped) {
                    s32 treeShape = field<s32>(tree, 0x8);
                    if (treeShape != 0) field<s32>(treeShape, 0x2C) |= 0x4000;
                }
                field<u8>(trees, v * 8) = 1;
                goto L176;
            }
            s16 checkTimer = field<s16>(trees, v * 8 + 0x34);
            if (checkTimer < 0) {
                field<u8>(tree, 0x0) = 1;
                goto L176;
            }
            if (checkTimer == 0) {
                field<u8>(tree, 0x0) = 1;
                if ((u32)mBlocks.mPtrNum <= (u32)j) goto L176;
                MassBlock* block = mBlocks.unsafeAt(j);
                if (!block) goto L176;
                s32 cActorId_AreaDropAppleTree2 = cActorId_AreaDropAppleTree;
                field<s32>(predicate, 0x0) = (s32)data_006E8A20;
                field<s32>(predicate, 0x4) = cActorId_AreaDropAppleTree2;
                copy<3>((void*)((s32)predicate + 8), &block->mPosition);
                field<f32>(predicate, 0x14) = 0.5f;
                ActorMgr* sActorMgr2 = sActorMgr;
                ActorBase** p2 = sActorMgr2->mTable.mEnd;
                ActorBase** found = sActorMgr2->mTable.findNextIf(predicate, sActorMgr2->mTable.mActors);
                ActorBase* dropArea = found != p2 ? *found : (ActorBase*)((u8*)found + -(s32)p2);
                if (dropArea) {
                    if ((u32)mBlocks.mPtrNum <= (u32)j) {
                        isInArea = 0;
                    } else {
                        MassBlock* block2 = mBlocks.unsafeAt(j);
                        if (!block2 || !((AreaDropBase*)dropArea)->contains(&block2->mPosition)) goto L7C;
                        CollisionShape* shape = ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mShape;
                        if (shape) shape->mFlags |= 0x4000;
                        MassTreeUnit* trees2 = mTrees;
                        if ((u32)mTreeNum > (u32)j) trees2 = &trees2[j];
                        isInArea = 1;
                        trees2->mDropAreaId = dropArea->mId;
                    }
                    if (isInArea != 0) goto L176;
                }
            L7C:;
                s32 cActorId_AreaDropKinStaTree2 = cActorId_AreaDropKinStaTree;
                field<s32>(predicate, 0x0) = (s32)data_006E8A20;
                field<s32>(predicate, 0x4) = cActorId_AreaDropKinStaTree2;
                copy<3>((void*)((s32)predicate + 8), &block->mPosition);
                field<f32>(predicate, 0x14) = 0.5f;
                ActorMgr* sActorMgr3 = sActorMgr;
                ActorBase** end = sActorMgr3->mTable.mEnd;
                ActorBase** found2 = sActorMgr3->mTable.findNextIf(predicate, sActorMgr3->mTable.mActors);
                ActorBase* dropArea2 = found2 != end ? *found2 : NULL;
                if (!dropArea2 || (u32)mBlocks.mPtrNum <= (u32)j) goto L176;
                MassBlock* block3 = mBlocks.unsafeAt(j);
                if (!block3 || !((AreaDropBase*)dropArea2)->contains(&block3->mPosition)) goto L176;
                CollisionShape* shape2 = ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mShape;
                if (shape2) shape2->mFlags |= 0x4000;
                ((u32)mTreeNum > (u32)j ? &mTrees[j] : mTrees)->mDropAreaId = dropArea2->mId;
                goto L176;
            }
        } else {
            if (treeState != 1) goto L176;
            if (mIsAppleTree) {
                if (mAreApplesDropped) goto L176;
                if (!mIsDropRequested) {
                    ((HitInfo*)field<s32>(tree, 0xC))->reset();
                    StageMgr* sStageMgr2 = sStageMgr;
                    if (sStageMgr2) {
                        Course course = sStageMgr2->mLocation.mCourse;
                        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
                            hitMask = 0x1F08;
                            goto LF2;
                        }
                    }
                    hitMask = 0x1F00;
                LF2:;
                    MassTreeUnit* hitTree = &trees[i];
                    checkHitInRoom(hitTree->mShape, &hitTree->mHitDelegate, hitMask, NULL, NULL);
                    if (trees[i].mHitInfo->mKind == cHitKind_Tornado) {
                        dropApplesByHit();
                        shape3 = trees[i].mShape;
                        mAreApplesDropped = true;
                        if (!mIsCrossBattle && treeModel != 0) vcall<void>(treeModel, 0x10, 0x24);
                        sActorMgr->mCourseWork->mTreeFlags.setRemoved(0);
                        if (!shape3) goto L176;
                    } else {
                        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                        if (!sPlayerMgr2) goto L176;
                        b58 = mId;
                        bool hasDashed = sPlayerMgr2->hasDashedInto(&b58);
                        if (!hasDashed) goto L176;
                        dropApplesByDash();
                        shape3 = trees[i].mShape;
                        mAreApplesDropped = true;
                        if (!mIsCrossBattle && treeModel != 0) vcall<void>(treeModel, 0x10, 0x24);
                        sActorMgr->mCourseWork->mTreeFlags.setRemoved(0);
                        if (!shape3) goto L176;
                    }
                } else {
                    mIsDropRequested = false;
                    dropApplesByDash();
                    shape3 = trees[i].mShape;
                    mAreApplesDropped = true;
                    if (!mIsCrossBattle && treeModel != 0) vcall<void>(treeModel, 0x10, 0x24);
                    sActorMgr->mCourseWork->mTreeFlags.setRemoved(0);
                    if (!shape3) goto L176;
                }
                shape3->mFlags &= ~0x4000;
                goto L176;
            }
            if (field<s32>(tree, 0x30) == 0) goto L176;
            if (field<u16>(trees, v * 8 + 0x34) == 0) {
                field<u16>(tree, 0x34) = 0x96;
                ActorMgr* sActorMgr4 = sActorMgr;
                if (!sActorMgr4) goto L176;
                Actor* actor = sActorMgr4->mTable.findById(trees[i].mDropAreaId);
                if (!actor || field<u8>(actor, 0x444) == 0) goto L176;
                s32 v10 = i * 7;
                s32 treeShape2 = field<s32>(trees, v10 * 8 + 0x8);
                if (treeShape2 != 0) field<s32>(treeShape2, 0x2C) &= ~0x4000;
                field<s32>(trees, v10 * 8 + 0x30) = 0;
                goto L176;
            }
        }
        field<u16>(tree, 0x34)--;
    L176:;
        trees[i].mModel->updateMatrix();
    }
    if (mIsAppleTree) {
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) {
            s32 treeNum2 = mTreeNum;
            s32 m = -1;
            for (s32 k = 0; k != treeNum2; k++) {
                m++;
                if ((u32)mBlocks.mPtrNum > (u32)m) {
                    MassBlock* block4 = mBlocks.unsafeAt(m);
                    if (block4) sShadowLinkMgr2->checkAppleTreeSeen(&block4->mPosition);
                }
            }
        }
    }
}

MassTree::MassTree(ActorParam* param)
    : MassBase(param)
{
    s32 i = 0;
    mTreeNum = i;
    mTrees = (MassTreeUnit*)i;
    mShapeOffsetY = 0.5f;
    mRandom.init();
    mAreApplesDropped = i;
    mIsAppleTree = i;
    mIsCrossBattle = i;
    mIsDropRequested = i;
    s32 actorId = getActorId();
    s32 isAppleTree = actorId == cActorId_MassTreeApple ? 1 : 0;
    mIsAppleTree = isAppleTree;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    }
    if (isAppleTree != 0) {
        if (!sShadowLinkMgr || !ShadowLinkMgr::hasAppleTree()) {
            mIsDead = true;
            return;
        }
        if (mIsAppleTree) sActorMgr->mCourseWork->mTreeFlags.initStage(param);
    }
    if (actorId == cActorId_MassTreeSmall || actorId == cActorId_MassTreeStump || actorId == cActorId_MassTreeStumpD) {
        f32 seed = mPosition.x + mPosition.y + mPosition.z;
        if (seed < 0.0f) seed = -seed;
        mRandom.init(toUInt(seed));
        randomizeAngles(0x7FFFFFFF, &mRandom);
    }
    createModels(param, 0, 0, i);
    createTrees();
    s32 treeNum = mTreeNum;
    MassTreeUnit* trees = mTrees;
    if ((!mIsAppleTree || mIsCrossBattle) && treeNum != 0) {
        do {
            ActorModel* model = trees[i].mModel;
            model->setPriority(0x24);
            i++;
        } while (i != treeNum);
    }
    spawnApples();
}

MassTree::~MassTree()
{

}

void spawnTreeApple(sead::Vector3f* position, s32* parentId, s16 treeIndex, s16 joint, bool isGreen)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(field<s32>(!isGreen ? (void*)&cActorId_ObjAppleRed : (void*)&cActorId_ObjAppleGreen, 0x0));
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mParentId = *parentId;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mArgs[0] = 0;
    ((ActorParam*)param)->mArgs[1] = treeIndex;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mArgs[2] = joint;
    ((ActorParam*)param)->mAngleY = 0;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjApple::executeDropAroundTree()
{
    sead::Vector3f front;
    sead::Vector3f fromTree;
    f32 x;
    f32 y;
    ActorIdRingBuffer* appleQueue;
    s32 capacity;
    s32 queueIndex;
    f32 z;
    ActorModel* model = mModel;
    front.x = model->mMatrix.m[0][2];
    front.y = model->mMatrix.m[1][2];
    front.z = model->mMatrix.m[2][2];
    front.y = 0.0f;
    front.normalize();
    makeVectorRotation(&mGoalRotation, &sead::Vector3f::ez, &front);
    slerp(&mRotation, &mRotation, &mGoalRotation, 0.05f);
    f32 hangRate = mHangRate;
    f32 newHangRate = hangRate + -hangRate * 0.05f;
    mHangRate = newHangRate;
    f32 tiltBackRate = mProfile->mShapeTable.mTiltBackRate;
    mModel->mTiltBackRate = (1.0f - newHangRate) * tiltBackRate;
    f32 newSpeedY = mVelocity.y - 0.02f;
    mVelocity.y = newSpeedY;
    if (newSpeedY < 0.0f) {
        mIsTakeBlocked = false;
        mCanTake = true;
    }
    fromTree.setSub(mPosition, mDropPosition);
    fromTree.y = 0.0f;
    f32 diffX = fromTree.x;
    f32 distance = 0.0f;
    if (diffX != 0.0f || fromTree.z != 0.0f) {
        z = fromTree.z;
        distance = __builtin_sqrtf(diffX * diffX + 0.0f * 0.0f + z * z);
        fromTree.normalize();
    } else {
        fromTree = *&sead::Vector3f::ez;
    }
    if (fromTree.x * mVelocity.x + fromTree.y * mVelocity.y + fromTree.z * mVelocity.z > 0.0f) {
        fromTree.setMul(fromTree, (2.0f - distance) * 0.005f);
        mVelocity.setAdd(mVelocity, fromTree);
    }
    y = mVelocity.y;
    f32 clampedSpeedY = y > -0.3f ? y : -0.3f;
    mVelocity.y = clampedSpeedY;
    f32 y2 = mPosition.y;
    f32 y3 = mDropPosition.y;
    if (y2 <= y3 && clampedSpeedY < 0.0f) {
        if (y2 - y3 < 0.5f) {
            if (mBounceNum == 0) playSE(sead::SafeString("SE_Apple_LAND"), NULL);
            mVelocity.y = -mVelocity.y;
            mVelocity.setMul(mVelocity, 0.8f);
            f32 w = mRotation.w;
            f32 x40 = mRotation.x;
            f32 y4 = mRotation.y;
            f32 z2 = mRotation.z;
            f32 length = __builtin_sqrtf(w * w + x40 * x40 + y4 * y4 + z2 * z2);
            if (length > 0.0f) {
                f32 inverseLength = 1.0f / length;
                f32 x43 = mRotation.z * inverseLength;
                mRotation.w = w * inverseLength;
                mRotation.x = x40 * inverseLength;
                mRotation.y = y4 * inverseLength;
                mRotation.z = x43;
            }
            mBounceNum++;
            mPosition.y = mDropPosition.y;
        }
        if (mBounceNum >= 2) {
            startVanish(-1);
            mRotation = mGoalRotation;
            mModel->mTiltBackRate = tiltBackRate;
            ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
            if (sShadowLinkMgr2) {
                EnemyShadowLink* enemyShadowLink = sShadowLinkMgr2->getShadowLink();
                if (enemyShadowLink) {
                    s32 actorId = getActorId();
                    s32 id = mId;
                    if (actorId != cActorId_ObjAppleGreen) {
                        appleQueue = &enemyShadowLink->mAppleRedIds;
                        s32 queuedNum = appleQueue->mNum;
                        if (appleQueue->mCapacity <= queuedNum) goto LF7;
                        appleQueue->mNum = queuedNum + 1;
                        capacity = appleQueue->mCapacity;
                        queueIndex = queuedNum + appleQueue->mFirst;
                        if (capacity > queueIndex) goto LD4;
                    } else {
                        appleQueue = &enemyShadowLink->mAppleGreenIds;
                        s32 queuedNum2 = appleQueue->mNum;
                        if (queuedNum2 >= appleQueue->mCapacity) goto LF7;
                        appleQueue->mNum = queuedNum2 + 1;
                        capacity = appleQueue->mCapacity;
                        queueIndex = queuedNum2 + appleQueue->mFirst;
                        if (queueIndex < capacity) goto LD4;
                    }
                    queueIndex -= capacity;
                LD4:;
                    appleQueue->mIds[queueIndex] = id;
                }
            }
        LF7:;
            mStateMachine.change(cState_Stop);
        }
    }
}

void ObjApple::enterDropByArea()
{
    sead::Vector3f direction;
    mShadow->setVisible(true);
    mBounceNum = 0;
    mCollisionKind = 2;
    f32 x = mDropPosition.x;
    f32 z = mDropPosition.z;
    f32 startY = mDropPosition.y + 1.0f;
    mPrevPosition.x = x;
    mPrevPosition.y = startY;
    mPrevPosition.z = z;
    mPosition.x = x;
    mPosition.y = startY;
    mPosition.z = z;
    direction.setSub(mDropGoal, mPosition);
    direction.y = 0.0f;
    f32 diffX = direction.x;
    f32 diffZ = direction.z;
    mDropDistance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
    direction.normalize();
    f32 jumpSpeed = sPadMgr->mRandom.getF32() * 0.075f + 0.175f;
    f32 airFrames = jumpSpeed * 100.0f;
    mMoveTimer.mDuration = toInt(airFrames);
    if (toInt(airFrames) == 0) {
        mMoveTimer.mRate = 0.0f;
    } else {
        mMoveTimer.mRate = 1.0f / (f32)(u32)toInt(airFrames);
    }
    mMoveTimer.mTime = 0;
    f32 groundSpeed = mDropDistance * 1.6f / airFrames;
    f32 speedX = direction.x * groundSpeed;
    f32 speedZ = direction.z * groundSpeed;
    mVelocity.x = speedX;
    mVelocity.y = jumpSpeed;
    mVelocity.z = speedZ;
    mGoalVelocity.x = speedX * 0.2f;
    mGoalVelocity.y = 0.0f;
    mGoalVelocity.z = speedZ * 0.2f;
}

void ObjApple::enterWaterFloat()
{
    startWaterFloat();
    if (mSerial >= 0) return;
    startVanish(-1);
}

void ObjApple::enterDropAroundTree()
{
    sead::Vector3f dropVelocity2;
    sead::Vector3f dropVelocity;
    f32 x;
    f32 z;
    mIsTakeBlocked = false;
    mCanTake = true;
    mShadow->setVisible(true);
    mBounceNum = 0;
    mCollisionKind = 2;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if ((u16)mArgs[0] == 0) {
        Actor* tree = sActorMgr->mTable.findById(mParentId);
        if (tree) {
            s16 args = mArgs[1];
            if ((u32)field<s32>(tree, 0x478) > (u32)args) {
                s32 treeBlock = field<s32>(field<s32>(tree, 0x480), args * 4);
                if (treeBlock != 0) {
                    copy<3>(&mDropPosition, (void*)(treeBlock + 4));
                    dropVelocity = *&sead::Vector3f::zero;
                    dropVelocity2.setSub(mPosition, *(sead::Vector3f*)(treeBlock + 4));
                    sead::Random* random = &sPadMgr->mRandom;
                    f32 randomRate = random->getF32();
                    f32 x6 = dropVelocity2.x;
                    f32 groundSpeed = randomRate * 0.005f + 0.01f;
                    z = dropVelocity2.z;
                    f32 length = __builtin_sqrtf(x6 * x6 + 0.0f * 0.0f + z * z);
                    if (length > 0.0f) {
                        f32 scale = groundSpeed / length;
                        dropVelocity2.z = z * scale;
                        dropVelocity2.x = x6 * scale;
                        dropVelocity2.y = 0.0f * scale;
                    }
                    f32 jumpSpeed = random->getF32() * 0.075f + 0.175f;
                    dropVelocity2.y = jumpSpeed;
                    f32 z2 = dropVelocity2.z;
                    mVelocity.x = dropVelocity2.x;
                    mVelocity.y = jumpSpeed;
                    mVelocity.z = z2;
                }
            }
        }
    }
}

void dropApplesByHit()
{
    sActorMgr->mTable.forEach((void*)&dropApple, (void*)1);
}

void dropApplesByDash()
{
    sActorMgr->mTable.forEach((void*)&dropApple, NULL);
}

bool AreaDropBase::contains(sead::Vector3f* position)
{
    sead::Vector3f maxCorner;
    sead::Vector3f minCorner;
    sead::Vector3f size;
    s32 isInside;
    if (!mIsEnd) {
        minCorner = mPosition;
        maxCorner = mPosition;
        CollisionShape* areaShape = mAreaShape;
        if (areaShape) {
            f32 sizeX = field<f32>(areaShape, 0x58);
            f32 sizeY = field<f32>(areaShape, 0x5C);
            size.z = field<f32>(areaShape, 0x60);
            size.x = sizeX;
            size.y = sizeY;
            minCorner.setMulAdd(-0.5f, size, minCorner);
            maxCorner.setMulAdd(0.5f, size, maxCorner);
            f32 positionX = position->x;
            if (positionX >= minCorner.x && positionX <= maxCorner.x) {
                f32 positionZ = position->z;
                if (positionZ >= minCorner.z && positionZ <= maxCorner.z) {
                    isInside = 1;
                    return isInside;
                }
            }
        }
    }
    isInside = 0;
    return isInside;
}

// Trees carry more apples the more shadow Links were met: 3 to 20.
s32 ShadowLinkMgr::getAppleNum()
{
    s32 appleNum;
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
        appleNum = sEventMgr->isFlagOn(0x386);
        if (appleNum == 0) return appleNum;
    }
    s32 recordThird = (s32)(((s64)0x55555556 * (mReceivedNum + mMadeUpNum)) >> 32);
    appleNum = recordThird - (recordThird >> 0x1F) + 3;
    if (appleNum < 3) {
        appleNum = 3;
    } else if (appleNum > 0x14) {
        appleNum = 0x14;
    }
    return appleNum;
}

bool ShadowLinkMgr::hasAppleTree()
{
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) return true;
    return sEventMgr->isFlagOn(0x386);
}
