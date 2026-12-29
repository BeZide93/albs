#include "Actor/Player/WallContacts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerMover_10.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/Material.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFade.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/ModelTextureCreate.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_006A31F8;
extern s32 data_006A31FC;
extern s32 data_006A3200;
extern s32 data_006A3204;
extern s32 data_006A3208;
extern s32 data_006A320C;
extern s32 data_006A3210;
extern s32 data_006A3214;
extern s32 data_006A3218;
extern s32 data_006A321C;
extern s32 data_006A3220;
extern s32 data_006A3224;
extern u8 data_006A3228[];
extern s32 data_006A322C;

// Whether one of the rod's pillars is at the position.
bool ObjSandRod::isOnPillar(sead::Vector3f* position, s32 rodId)
{
    if (rodId != 0) {
        Actor* rodBase = sActorMgr->mTable.findById(rodId);
        ObjSandRod* rod = sead::DynamicCast<ObjSandRod>(rodBase);
        if (rod) {
            s32 i = 0;
            if (rod->mPillarNum > 0) {
                for (;;) {
                    Actor* pillarBase = sActorMgr->mTable.findById(rod->mPillarIds[safeIndex(i, 16)]);
                    Actor* pillarBase2 = pillarBase;
                    pillarBase = sead::DynamicCast<ObjSandPillar>(pillarBase);
                    if (pillarBase && ((ObjSandPillar*)pillarBase)->contains(position)) break;
                    i++;
                    if (rod->mPillarNum <= i) return false;
                }
                return true;
            }
        }
    }
    return false;
}

void PlayerFresco::restartWalk()
{
    AnimRequest request(0, 0xA, false);
    mModels[0].mBodyAnimator->play(&request);
}

PlayerFresco::PlayerFresco(PlayerObject* player)
{
    s32 frescoArg2[20];
    s32 bowArg[15];
    s32 frescoArg[15];
    s32 loadArg[20];
    f32 x;
    mPlayer = player;
    mState = 0;
    mModel = NULL;
    mNormalMapAnimator = NULL;
    mBowModel = NULL;
    mBowShootAnimator = NULL;
    mBowStringAnimator = NULL;
    mArrowMesh = -1;
    mTexture = NULL;
    mModelIndex = 1;
    mTunic = -1;
    mNextTunic = -1;
    mKandelaarCallback.mJoint = -1;
    mKandelaarCallback.mFresco = this;
    mKandelaarAngle = 0;
    mKandelaarAngleVelocity = 0;
    mBlinkCounter = 0;
    mScroll = 0.0f;
    mIsBlocked = false;
    mModels[0].mModel = NULL;
    mModels[0].mBodyAnimator = NULL;
    mModels[0].mLineAnimator = NULL;
    mModels[1].mModel = NULL;
    mModels[1].mBodyAnimator = NULL;
    mModels[1].mLineAnimator = NULL;
    mModels[2].mModel = NULL;
    mModels[2].mBodyAnimator = NULL;
    mModels[2].mLineAnimator = NULL;
    mModels[3].mModel = NULL;
    mModels[3].mBodyAnimator = NULL;
    mModels[3].mLineAnimator = NULL;
    mKandelaarAngle = 0;
    mKandelaarAngleVelocity = 0;
    mKandelaarPosition.x = 0.0f;
    mKandelaarPosition.y = 0.0f;
    mKandelaarPosition.z = 0.0f;
    mPrevKandelaarPosition.x = 0.0f;
    mPrevKandelaarPosition.y = 0.0f;
    mPrevKandelaarPosition.z = 0.0f;
    new (loadArg) ModelLoadArg("Actor/FrescoBase.bch");
    field<u8>(loadArg, 0x35) = 2;
    field<u8>(loadArg, 0x37) = 1;
    field<u8>(loadArg, 0x36) = 0xA;
    field<u8>(loadArg, 0x4C) = 0;
    ModelResource* frescoResource = sModelResourceMgr->load((ModelLoadArg*)loadArg);
    ModelResource* modelResource2 = frescoResource->mModels.at(0);
    new (((ModelCreateArg*)frescoArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)frescoArg)->mModelData = (ModelData*)modelResource2;
    ((ModelCreateArg*)frescoArg)->mSource = NULL;
    new (&((ModelCreateArg*)frescoArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)frescoArg)->mSharesMaterials = true;
    ((ModelCreateArg*)frescoArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)frescoArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)frescoArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)frescoArg)->unk2C = 0;
    ((ModelCreateArg*)frescoArg)->unk39 = 0xC4;
    ((ModelCreateArg*)frescoArg)->mModelKind = 2;
    ((ModelCreateArg*)frescoArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)frescoArg)->unk28 = 0;
    ((ModelCreateArg*)frescoArg)->unk1D = 1;
    ((ModelCreateArg*)frescoArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)frescoArg));
    DynamicMeshModel* dynamicMeshModel = sead::DynamicCast<DynamicMeshModel>(actorModel);
    mModel = dynamicMeshModel;
    dynamicMeshModel->setMeshLayer(0);
    ActorModel* model = mModel;
    model->setPriority(0xEF);
    ActorModel* model2 = mModel;
    Drawable* drawable = model2->mDrawables.at(0);
    drawable->mIsTranslucent = true;
    drawable->mSortKey |= 0x8000000;
    field<s32>(field<s32>(mModel, 0x1EC), 0x0) = 0x800080;
    void* p = operator new(0xA8);
    if (!p) {
        mNormalMapAnimator = (Animator*)p;
    } else {
        new (p) Animator(1, "\203\164\203\214\203\130\203\122\203\202\203\146\203\213\202\314\226\100\220\374\203\175\203\142\203\166" /* フレスコモデルの法線マップ */, 1);
        mNormalMapAnimator = (Animator*)p;
    }
    AnimData* normalMap = frescoResource->findAnim("nrmMap", 1);
    mNormalMapAnimator->setResource(0, normalMap);
    mNormalMapAnimator->createBuffers(-1, -1, mModel);
    AnimRequest frescoRequest(0, 0xA, false);
    mNormalMapAnimator->play(&frescoRequest);
    mNormalMapAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mNormalMapAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    new (frescoArg2) ModelLoadArg("PlayerItem/FlatLightBow.bch");
    field<u8>(frescoArg2, 0x35) = 2;
    field<u8>(frescoArg2, 0x37) = 1;
    field<u8>(frescoArg2, 0x36) = 0xA;
    field<u8>(frescoArg2, 0x4C) = 0;
    ModelResource* bowResource = sModelResourceMgr->load((ModelLoadArg*)frescoArg2);
    ModelResource* ptrNum = (ModelResource*)bowResource->mModels.mPtrNum;
    ModelResource* modelResource4 = ptrNum;
    if (modelResource4) ptrNum = *bowResource->mModels.ptrs();
    new (((ModelCreateArg*)bowArg)) sead::SafeString((const char*)data_006C57E0);
    if (!modelResource4) ptrNum = NULL;
    ((ModelCreateArg*)bowArg)->mModelData = (ModelData*)ptrNum;
    ((ModelCreateArg*)bowArg)->mSource = NULL;
    new (&((ModelCreateArg*)bowArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)bowArg)->mSharesMaterials = true;
    ((ModelCreateArg*)bowArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)bowArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)bowArg)->unk39 = 0xC4;
    ((ModelCreateArg*)bowArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)bowArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)bowArg)->unk2C = 0;
    ((ModelCreateArg*)bowArg)->mModelKind = 1;
    ((ModelCreateArg*)bowArg)->mName.mStringTop = "FlatLightBow";
    ((ModelCreateArg*)bowArg)->unk28 = 0;
    ((ModelCreateArg*)bowArg)->unk1D = 1;
    ((ModelCreateArg*)bowArg)->mFlags = 1;
    ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)bowArg));
    mBowModel = actorModel2;
    actorModel2->mFlags |= 1;
    mBowModel->setVisible(false);
    s32 slot3Index = sLightMgr->getSlot3Index();
    mBowModel->setLightSet((u16)slot3Index, false, false);
    mArrowMesh = mBowModel->findMesh("mdl_FlatLightArrow");
    mBowShootAnimator = new Animator(1, "\227\240\225\140\211\346\203\130\203\120\203\213\203\136\203\213side" /* 裏描画スケルタルside */, 1);
    AnimData* arrowShoot = bowResource->findAnim("FlatLightBow_ArrowShoot", 0);
    mBowShootAnimator->setResource(0, arrowShoot);
    mBowShootAnimator->createBuffers(-1, -1, mBowModel);
    AnimRequest bowRequest2(0, 0xA, false);
    mBowShootAnimator->play(&bowRequest2);
    mBowStringAnimator = new Animator(1, "\213\174\202\314\202\324\202\351\202\324\202\351" /* 弓のぶるぶる */, 1);
    AnimData* lineVibrate = bowResource->findAnim("FlatLightBow_linevibrate", 1);
    mBowStringAnimator->setResource(0, lineVibrate);
    mBowStringAnimator->createBuffers(-1, -1, mBowModel);
    AnimRequest bowRequest3(0, 0xA, false);
    mBowStringAnimator->play(&bowRequest3);
}

// Keeps the last frame's contacts for comparison.
void PlayerMover::clearContacts()
{
    f32 x;
    mTouchedIdNum = 0;
    mPrevGround.mFlags = mGround.mFlags;
    mPrevGround.mKind = mGround.mKind;
    field<u16>(this, 0x302) = field<u16>(this, 0x326);
    mPrevGround.mCodes = mGround.mCodes;
    mPrevGround.mNormal = mGround.mNormal;
    mPrevGround.mActorId = mGround.mActorId;
    mPrevGround.mMaterial = mGround.mMaterial;
    mPrevGround.mDepth = mGround.mDepth;
    mPrevGround.mIsFromWall = mGround.mIsFromWall;
    field<u16>(this, 0x321) = field<u16>(this, 0x345);
    field<u8>(this, 0x323) = field<u8>(this, 0x347);
    mGround.reset();
    s32 i = 1;
    mPrevWalls.mNormals[0] = mWalls.mNormals[0];
    s32 v2 = i;
    do {
        s32 wordIndex = i * 3;
        v2++;
        s32 from = (s32)((u8*)this + wordIndex * 4 + 0x348);
        s32 to = (s32)((u8*)this + wordIndex * 4 + 0x400);
        field<f32>(to, 0x0) = field<f32>(from, 0x0);
        i++;
        field<f32>(to, 0x4) = field<f32>(from, 0x4);
        field<s32>(to, 0x8) = field<s32>(from, 0x8);
    } while (v2 < 0xA);
    copy<3>((void*)mPrevWalls.mIsWall, (void*)mWalls.mIsWall);
    mPrevWalls.mNormalNum = mWalls.mNormalNum;
    f32 actorIds = flt(mWalls.mActorIds[1]);
    f32 actorIds2 = flt(mWalls.mActorIds[2]);
    f32 actorIds3 = flt(mWalls.mActorIds[3]);
    f32 actorIds4 = flt(mWalls.mActorIds[4]);
    f32 actorIds5 = flt(mWalls.mActorIds[5]);
    f32 actorIds6 = flt(mWalls.mActorIds[6]);
    f32 actorIds7 = flt(mWalls.mActorIds[7]);
    (f32&)mPrevWalls.mActorIds[0] = flt(mWalls.mActorIds[0]);
    (f32&)mPrevWalls.mActorIds[1] = actorIds;
    (f32&)mPrevWalls.mActorIds[2] = actorIds2;
    (f32&)mPrevWalls.mActorIds[3] = actorIds3;
    (f32&)mPrevWalls.mActorIds[4] = actorIds4;
    (f32&)mPrevWalls.mActorIds[5] = actorIds5;
    (f32&)mPrevWalls.mActorIds[6] = actorIds6;
    (f32&)mPrevWalls.mActorIds[7] = actorIds7;
    copy<2>(&mPrevWalls.mActorIds[8], &mWalls.mActorIds[8]);
    mPrevWalls.mActorIdNum = mWalls.mActorIdNum;
    mPrevWalls.mStopsDash = mWalls.mStopsDash;
    field<u16>(this, 0x4B5) = field<u16>(this, 0x3FD);
    field<u8>(this, 0x4B7) = field<u8>(this, 0x3FF);
    mWalls.mNormalNum = 0;
    mWalls.mActorIdNum = 0;
    mWalls.mStopsDash = false;
    mTouchesValley = false;
    mTouchesWall = false;
    mTouchesGround = false;
    field<u8>(this, 0x4BB) = 0;
    field<u8>(this, 0x4BC) = 0;
    mLedgeNormal.x = 0.0f;
    mLedgeNormal.y = 0.0f;
    mLedgeNormal.z = 0.0f;
    mLedgeContact = 0.0f;
    mTouchesHurtingWall = false;
    mHurtingWallNormal.x = 0.0f;
    mHurtingWallNormal.y = 1.0f;
    mHurtingWallNormal.z = 0.0f;
    mAddedVelocity.x = 0.0f;
    mAddedVelocity.y = 0.0f;
    mAddedVelocity.z = 0.0f;
    mIsPushed = false;
    mTouchesCeiling = false;
    mPushVelocity.x = 0.0f;
    mPushVelocity.y = 0.0f;
    mPushVelocity.z = 0.0f;
    mIsFlowing = false;
    mSplashMaterial = cMaterial_Default;
    mPlayerModel->unk104 = 1.0f;
}

void WallContacts::add(ContactInfo* contact)
{
    s32 normalNum2;
    s32 isWall;
    f32 x;
    f32 y;
    f32 z;
    s32 normalNum = mNormalNum;
    s32 i = 0;
    if (normalNum > 0) {
        x = contact->mNormal.x;
        y = contact->mNormal.y;
        z = contact->mNormal.z;
        do {
            sead::Vector3f* other = &mNormals[i];
            if (x * other->x + y * other->y + z * other->z > 0.95f) return;
            i++;
        } while (normalNum > i);
    }
    if (normalNum < 0xA) {
        sead::Vector3f* newNormal = &mNormals[normalNum];
        newNormal->x = contact->mNormal.x;
        newNormal->y = contact->mNormal.y;
        newNormal->z = contact->mNormal.z;
        if ((contact->mOtherFlags & 0x2000000) != 0) {
            normalNum2 = mNormalNum;
            isWall = 0;
        } else {
            s32 code = contact->mAttribute & 0x1F;
            isWall = code != 5 && code != 4 && code != 3 ? 0 : 1;
            normalNum2 = mNormalNum;
        }
        mIsWall[normalNum2] = isWall;
        mNormalNum++;
    }
    s32 actorIdNum = mActorIdNum;
    if (actorIdNum < 0xA) {
        s32 isNew = 1;
        s32 j = 0;
        if (actorIdNum > 0) {
            s32 otherId = contact->mOtherId;
            do {
                s32 entry = (s32)((u8*)this + j * 4);
                j++;
                if (otherId == field<s32>(entry, 0x88)) isNew = 0;
            } while (actorIdNum > j);
            if (isNew == 0) goto L41;
        }
        mActorIds[actorIdNum] = contact->mOtherId;
        mActorIdNum++;
    }
L41:;
    if ((contact->mOtherFlags & 0x4000) != 0 || (contact->mAttribute & 0x1F) == 5) mStopsDash = true;
}

bool PlayerMover::onGroundContact(ContactInfo* contact)
{
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x1F) != 7 || ((s32)((u32)(attribute & 0x7E0) >> 5) == 0xC && mPlayer->hasFlippers())) {
        u16 attribute2 = contact->mAttribute;
        if (((attribute2 & 0x1F) != 1 || (attribute2 & 0x7E0) != 0x2C0) && (attribute2 & 0x1F) != 6 && (attribute2 & 0x1F) != 3 && (attribute2 & 0x1F) != 4) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (cActorId_ObjSandPillar == actorId) return false;
            }
            if (contact->mPosition.y > mHighestContact.y) mHighestContact = contact->mPosition;
            return true;
        }
    }
    return false;
}

bool PlayerMover::filterWall(void* owner, ContactInfo* contact)
{
    s32 code = contact->mAttribute & 0x1F;
    return code != 5 && code != 3 && code != 4 ? 0 : 1;
}

bool PlayerMover::isBlocked(sead::Vector3f* position, bool isOutOfWall)
{
    s32 start[3];
    s32 query[15];
    s32 end[3];
    s32 b6c[11];
    f32 x;
    ContactQuery contactQuery;
    new (b6c) SweepQuery(&contactQuery);
    memcpy(query, b6c, 0x2A);
    field<f32>(query, 0x2C) = 0.4f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = 0.4f;
    field<f32>(query, 0x38) = 0.0f;
    s32 y = bits(position->y);
    s32 z = bits(position->z);
    field<s32>(start, 0x0) = bits(position->x);
    field<s32>(start, 0x4) = y;
    field<s32>(start, 0x8) = z;
    x = 2.0f;
    field<f32>(start, 0x4) = flt(y) + 0.1f;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mLocation.mCourse == cCourse_DungeonGanon && sMapMgr->getCurrentRoom() == 0xD) x = 3.5f;
    s32 v2 = field<s32>(start, 0x0);
    s32 v3 = field<s32>(start, 0x4);
    s32 v4 = field<s32>(start, 0x8);
    if (sStageMgr2->mLocation.mCourse == cCourse_DungeonEast) x = 1.8f;
    field<s32>(end, 0x0) = v2;
    field<s32>(end, 0x4) = v3;
    field<s32>(end, 0x8) = v4;
    field<f32>(end, 0x4) = flt(v3) + x;
    field<s32>(query, 0x20) = (s32)end;
    field<s32>(query, 0x1C) = (s32)start;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = (s32)&mAnyContactDelegate;
    field<s32>(query, 0xC) = mPlayerId;
    field<s32>(query, 0x14) = 0x5BF;
    field<u8>(query, 0x28) = isOutOfWall;
    return sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
}

// Remembers up to four older points, each at least 1.5 away from the next.
bool PlayerMover::updateSafePoint(sead::Vector3f* position, bool isReset, bool isForced)
{
    s32 isUpdated;
    f32 x;
    if (!isForced && isBlocked(position, true)) {
        isUpdated = 0;
    } else {
        mSafePoint.mPosition.x = position->x;
        mSafePoint.mPosition.y = position->y;
        f32 z = position->z;
        mSafePoint.mPosition.z = z;
        StageMgr* sStageMgr2 = sStageMgr;
        s32 stage = sStageMgr2->mLocation.mStage;
        s32 entrance = field<s32>(sStageMgr2, 0x20);
        field<s32>(this, 0x80) = field<s32>(sStageMgr2, 0x18);
        mSafePoint.mLocation.mStage = stage;
        field<s32>(this, 0x88) = entrance;
        mSafePoint.mIsInWater = (mGround.mCodes & 128) != 0 && mGround.mMaterial == cMaterial_Water ? 1 : 0;
        if (isReset) {
            s32 i = 0;
            do {
                s32 oldPoint = (s32)((u8*)this + i * 40);
                field<f32>(oldPoint, 0x90) = mSafePoint.mPosition.x;
                i++;
                field<s32>(oldPoint, 0x94) = bits(mSafePoint.mPosition.y);
                field<s32>(oldPoint, 0x98) = bits(mSafePoint.mPosition.z);
                field<s32>(oldPoint, 0x9C) = bits(mSafePoint.mPosition.x);
                field<s32>(oldPoint, 0xA0) = bits(mSafePoint.mPosition.y);
                field<s32>(oldPoint, 0xA4) = bits(mSafePoint.mPosition.z);
                copy<3>((void*)(oldPoint + 0xA8), &mSafePoint.mLocation);
                field<u8>(oldPoint, 0xB4) = mSafePoint.mIsInWater;
            } while (i < 4);
        } else {
            x = mSafePoint.mPosition.x;
            f32 distanceX = x - mOldSafePoints[0].mPosition.x;
            f32 distanceZ = z - mOldSafePoints[0].mPosition.z;
            if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) > 1.5f) {
                f32 distanceX2 = x - mOldSafePoints[1].mPosition.x;
                f32 distanceZ2 = z - mOldSafePoints[1].mPosition.z;
                if (__builtin_sqrtf(distanceX2 * distanceX2 + distanceZ2 * distanceZ2) > 1.5f) {
                    s32 j = 3;
                    do {
                        s32 v4 = j * 5;
                        j--;
                        s32 nextPoint = (s32)((u8*)this + v4 * 8);
                        field<f32>(nextPoint, 0x90) = field<f32>(nextPoint, 0x68);
                        field<s32>(nextPoint, 0x94) = field<s32>(nextPoint, 0x6C);
                        field<s32>(nextPoint, 0x98) = field<s32>(nextPoint, 0x70);
                        field<s32>(nextPoint, 0x9C) = field<s32>(nextPoint, 0x74);
                        field<s32>(nextPoint, 0xA0) = field<s32>(nextPoint, 0x78);
                        field<s32>(nextPoint, 0xA4) = field<s32>(nextPoint, 0x7C);
                        copy<3>((void*)(nextPoint + 0xA8), (void*)(nextPoint + 128));
                        field<u8>(nextPoint, 0xB4) = field<u8>(nextPoint, 0x8C);
                    } while (j > 0);
                    mOldSafePoints[0].mPosition = mSafePoint.mPosition;
                    mOldSafePoints[0].mPrevPosition = mSafePoint.mPrevPosition;
                    mOldSafePoints[0].mLocation = mSafePoint.mLocation;
                    mOldSafePoints[0].mIsInWater = mSafePoint.mIsInWater;
                }
            }
        }
        isUpdated = 1;
    }
    return isUpdated;
}

void PlayerMover::updateFrescoAnim()
{
    s16 state = mPlayer->mStateMgr->mState;
    if (state != 0xAB && state != 0xAC) {
        f32 input = mInput->x;
        if (input != 0.0f) {
            if (state == 0x61 || state == 0x62) goto L1F;
            if (!(input > 0.0f)) input = -input;
            PlayerFresco* fresco = mFresco;
            u8 modelIndex = fresco->mModelIndex;
            if (input >= 0.06f) {
                if (modelIndex == 1 || modelIndex == 3) {
                    if (mFrescoAnimTimer <= 3) goto L38;
                    fresco->setModel(0);
                    mFresco->restartWalk();
                }
            } else if (modelIndex == 0 || modelIndex == 2) {
                if (mFrescoAnimTimer <= 3) goto L38;
                fresco->setModel(1);
            }
            mFrescoAnimTimer = 0;
        }
    L38:;
        mFrescoAnimTimer++;
        return;
    }
L1F:;
    mFresco->setModel(0);
}

bool PlayerMover::onWaterContact(ContactInfo* contact)
{
    s32 result;
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x1F) != 7 || (attribute & 0x7E0) != 0x180) {
        result = 0;
    } else {
        mHighestContact = contact->mPosition;
        result = 1;
    }
    return result;
}

bool PlayerMover::onContact(ContactInfo* contact)
{
    s32 isWall;
    f32 y;
    sead::Vector3f* pushNormal;
    f32 newX;
    f32 newY;
    f32 newZ;
    f32 z;
    s32 i = 0;
    s32 touchedIdNum = mTouchedIdNum;
    if (touchedIdNum > 0) {
        s32* touchedIds = mTouchedIds;
        s32 otherId = contact->mOtherId;
        do {
            s32* touchedId = (u32)touchedIdNum > (u32)i ? &touchedIds[i] : touchedIds;
            if (*touchedId == otherId) goto L1C;
            i++;
        } while (touchedIdNum > i);
    }
    if (touchedIdNum < mTouchedIdMax) {
        s32* touchedIds2 = mTouchedIds;
        mTouchedIdNum = touchedIdNum + 1;
        touchedIds2[touchedIdNum] = contact->mOtherId;
    }
L1C:;
    u16 attribute = contact->mAttribute;
    s32 result = 1;
    s32 isTrue = result;
    s32 material = (u32)(attribute & 0x7E0) >> 5;
    if ((lsl(result, attribute & 0x1F) & 0x400) != 0 || material == 16) {
        result = 0;
        mTouchesValley = isTrue;
    } else {
        bool isBodyCheck = mIsBodyCheck;
        if ((!isBodyCheck || ((contact->mOtherFlags & 2) == 0 && material != 0x11)) && (!isBodyCheck || contact->mOtherId != mIgnoredActorId)) {
            f32 zeroOrSpeed = 0.0f;
            if ((attribute & 0x1F) == 7) {
                if (material != 0xC && material != 6 && material != 0xB) goto L90;
            } else if ((attribute & 0x1F) == 6) {
                if (material != 0x18) goto L90;
                goto L4D;
            }
            if ((attribute & 0x1F) == 7) {
                if (contact->mNormal.x * zeroOrSpeed + contact->mNormal.y * 1.0f + contact->mNormal.z * zeroOrSpeed >= 0.95f) goto L6A;
                if (bits(mWallInfo->mScale) != 0x3F800000) goto L90;
                mSplashMaterial = (Material)material;
                goto L90;
            }
        L4D:;
            if ((attribute & 0x1F) == 4 || (attribute & 0x1F) == 3 || (attribute & 0x1F) == 5) {
                isWall = 1;
                if (contact->mNormal.x * zeroOrSpeed + contact->mNormal.y * 1.0f + contact->mNormal.z * zeroOrSpeed <= 0.95f) goto L6B;
            }
        L6A:;
            isWall = 0;
        L6B:;
            if (contact->mNormal.y > 0.001f && isWall == 0 && !mIsBodyCheck) {
                mGround.add(contact, false);
                mTouchesGround = isTrue;
                u8 flags = mGround.mFlags;
                if ((flags & 2) == 0 || (flags & 4) != 0) {
                    sead::Vector3f* velocity = mVelocity;
                    y = velocity->y;
                    if (y > zeroOrSpeed) zeroOrSpeed = y;
                    velocity->y = zeroOrSpeed;
                }
                if ((attribute & 0x1F) == 7) {
                    if (material == 6) goto L90;
                    if (material != 0xB) return result;
                } else if ((attribute & 0x1F) != 1 || material != 0x16) {
                    return result;
                }
                unk1E0 = isTrue;
                return result;
            }
            if ((attribute & 0x1F) == 4) {
                if (material == 0xB) {
                    mTouchesHurtingWall = isTrue;
                    mHurtingWallNormal = contact->mNormal;
                }
                if (contact->mNormal.y < -0.95f) {
                    mTouchesCeiling = isTrue;
                    if (mIsBodyCheck) {
                        u8 flags2 = mGround.mFlags;
                        if ((flags2 & 1) == 0 && (flags2 & 8) == 0 && !mCountsAsOnGround) mGround.add(contact, true);
                    }
                }
            }
            if (material != 0x13 || (attribute & 0x1F) == 2) {
                mTouchesWall = isTrue;
                mWalls.add(contact);
                return result;
            }
            PlayerObject* player = mPlayer;
            s16 state = player->mStateMgr->mState;
            if (state != 0x4E && state != 2 && !player->isAtSandPillar()) {
                mLedgeContact = 1.0f;
                f32 pushX = mLedgeNormal.x;
                if (pushX != zeroOrSpeed || mLedgeNormal.y != zeroOrSpeed || mLedgeNormal.z != zeroOrSpeed) {
                    sead::Vector3f* velocity2 = mVelocity;
                    f32 y2 = contact->mNormal.y;
                    f32 x15 = velocity2->x;
                    f32 y3 = velocity2->y;
                    z = velocity2->z;
                    if (!(x15 * contact->mNormal.x + y3 * y2 + z * contact->mNormal.z < x15 * pushX + y3 * mLedgeNormal.y + z * mLedgeNormal.z)) goto LE9;
                    newX = contact->mNormal.x;
                    newY = y2;
                    newZ = contact->mNormal.z;
                    pushNormal = &mLedgeNormal;
                } else {
                    pushNormal = &mLedgeNormal;
                    newX = contact->mNormal.x;
                    newY = contact->mNormal.y;
                    newZ = contact->mNormal.z;
                }
                pushNormal->x = newX;
                pushNormal->y = newY;
                pushNormal->z = newZ;
            LE9:;
                if ((u16)mPlayer->mStateMgr->mState != 0x17) return result;
                ActorMgr* sActorMgr2 = sActorMgr;
                ActorBase** p2 = sActorMgr2->findNextActor(cActorId_EnemyTogegoma, sActorMgr2->mTable.mActors);
                if (p2 == sActorMgr->mTable.mEnd) return result;
            }
        }
    L90:;
        result = 0;
    }
    return result;
}

SafePoint::SafePoint()
{
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 0;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = false;
}

PlayerMover::PlayerMover(PlayerObject* player)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mFresco(new PlayerFresco(player))
{
    f32 x;
    s32 v2 = data_006A31F8;
    mContactDelegate.mFunction[1] = data_006A31FC;
    mContactDelegate.mListener = &((PlayerMover_10&)*this);
    mContactDelegate.mFunction[0] = v2;
    mPlayer = player;
    (f32&)mFrescoTexture = flt((s32)player->mModel->mTexture);
    mAreaWalls = NULL;
    mPlayerInput = player->mInput;
    mPlayerModel = player->mModel;
    mPosition = &player->mPosition;
    mPrevPosition = &player->mPrevPosition;
    mVelocity = &player->mVelocity;
    mAngle = &player->mAngle;
    mWallInfo = &player->mWallInfo;
    mWallTracer = player->mWallTracer;
    unk54 = 0.0f;
    mWallSteepness = 1.0f;
    mInput = &player->mMoveInput;
    mWallAngle = 0;
    mPlayerId = player->mId;
    mSafePoint.mLocation.mCourse = cCourse_FieldLight;
    mSafePoint.mLocation.mStage = 0;
    mSafePoint.mLocation.mEntrance = 0;
    mSafePoint.mLocation.mHasEntrance = false;
    mFallbackPoint.mLocation.mCourse = cCourse_FieldLight;
    mFallbackPoint.mLocation.mStage = 0;
    mFallbackPoint.mLocation.mEntrance = 0;
    mFallbackPoint.mLocation.mHasEntrance = false;
    mGrip = 0.0f;
    mGravityRate = 1.0f;
    mBodyCheckAhead = 0.0f;
    mIsBodyCheck = false;
    mTouchesCeiling = false;
    mIsBodyCheckEnabled = true;
    mHasExtraCheck = false;
    mCountsAsOnGround = false;
    mIsGoingUp = false;
    mIsGoingDown = false;
    mTouchesHurtingWall = false;
    mIsOutOfWall = true;
    mIsHeadOnOnly = false;
    mIsCorrected = false;
    mHurtingWallNormal.x = 0.0f;
    mHurtingWallNormal.y = 1.0f;
    mHurtingWallNormal.z = 0.0f;
    mExtraCheckHeight = 0.0f;
    mExtraCheckScale = 1.0f;
    mGroundDelegate.mOwner = NULL;
    copy<2>((void*)mGroundDelegate.mFunction, (void*)data_006A3228);
    mAnyContactDelegate.mOwner = NULL;
    s32 v6 = (s32&)data_006A3228;
    s32 v5 = data_006A322C;
    mAnyContactDelegate.mFunction[0] = v6;
    mAnyContactDelegate.mFunction[1] = v5;
    mWallDelegate.mOwner = NULL;
    s32 v8 = (s32&)data_006A3228;
    s32 v7 = data_006A322C;
    mWallDelegate.mFunction[0] = v8;
    mWallDelegate.mFunction[1] = v7;
    mHeadOnDelegate.mOwner = NULL;
    s32 v10 = (s32&)data_006A3228;
    s32 v9 = data_006A322C;
    mHeadOnDelegate.mFunction[0] = v10;
    mHeadOnDelegate.mFunction[1] = v9;
    mWaterDelegate.mOwner = NULL;
    s32 v12 = (s32&)data_006A3228;
    s32 v11 = data_006A322C;
    mWaterDelegate.mFunction[0] = v12;
    mWaterDelegate.mFunction[1] = v11;
    mHighestContact.x = 0.0f;
    mHighestContact.y = 0.0f;
    mHighestContact.z = 0.0f;
    unk1E0 = 0;
    mFrescoAnimTimer = 0;
    mLineDirection.x = 0.0f;
    mLineDirection.y = 0.0f;
    mLineDirection.z = 0.0f;
    mTouchedIdNum = 0;
    mTouchedIdMax = 64;
    mTouchedIds = NULL;
    if (mTouchedIdBuffer) mTouchedIds = &mTouchedIdBuffer[0];
    __aeabi_vec_ctor_nocookie_nodtor((void*)mTouchedIdBuffer, (void*)&constructActorHandle, 4, 64);
    mPrevGround.mFlags = 0;
    mPrevGround.mCodes = 0;
    mPrevGround.mActorId = 0;
    mPrevGround.reset();
    mGround.mFlags = 0;
    mGround.mCodes = 0;
    mGround.mActorId = 0;
    mGround.reset();
    __aeabi_vec_ctor_nocookie_nodtor(&mWalls, (void*)&constructVector3f, 0xC, 0xA);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mWalls.mActorIds, (void*)&constructActorHandle, 4, 0xA);
    mWalls.mNormalNum = 0;
    mWalls.mActorIdNum = 0;
    mWalls.mStopsDash = false;
    __aeabi_vec_ctor_nocookie_nodtor(&mPrevWalls, (void*)&constructVector3f, 0xC, 0xA);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPrevWalls.mActorIds, (void*)&constructActorHandle, 4, 0xA);
    mPrevWalls.mNormalNum = 0;
    mPrevWalls.mActorIdNum = 0;
    mPrevWalls.mStopsDash = false;
    mTouchesWall = false;
    mTouchesGround = false;
    field<u8>(this, 0x4BB) = 0;
    field<u8>(this, 0x4BC) = 0;
    mPrevCarryMove = *&sead::Vector3f::zero;
    mCarryTurn = 0;
    mStickAngle = 0;
    mSlipperyGripRate = 1.0f;
    mWaterGripRate = 1.0f;
    mAddedVelocity.x = 0.0f;
    mAddedVelocity.y = 0.0f;
    mAddedVelocity.z = 0.0f;
    mPushVelocity.x = 0.0f;
    mPushVelocity.y = 0.0f;
    mPushVelocity.z = 0.0f;
    mIsPushed = false;
    mIsFlowing = false;
    field<u8>(this, 0x52A) = 0;
    mIsJumping = false;
    mIgnoresMaterial = false;
    mIsRadiusSmall = false;
    mKeepsSideNormals = false;
    mSplashMaterial = cMaterial_Default;
    mIgnoredActorId = 0;
    s32 v20 = data_006A3200;
    s32 v21 = data_006A3204;
    mGroundDelegate.mOwner = this;
    mGroundDelegate.mFunction[0] = v20;
    mGroundDelegate.mFunction[1] = v21;
    s32 v22 = data_006A3208;
    s32 v23 = data_006A320C;
    mAnyContactDelegate.mOwner = this;
    mAnyContactDelegate.mFunction[0] = v22;
    mAnyContactDelegate.mFunction[1] = v23;
    s32 v24 = data_006A3210;
    s32 v25 = data_006A3214;
    mWallDelegate.mOwner = this;
    mWallDelegate.mFunction[0] = v24;
    mWallDelegate.mFunction[1] = v25;
    s32 v26 = data_006A3218;
    s32 v27 = data_006A321C;
    mHeadOnDelegate.mOwner = this;
    mHeadOnDelegate.mFunction[0] = v26;
    mHeadOnDelegate.mFunction[1] = v27;
    s32 v28 = data_006A3220;
    s32 v29 = data_006A3224;
    mWaterDelegate.mOwner = this;
    mWaterDelegate.mFunction[0] = v28;
    mWaterDelegate.mFunction[1] = v29;
    mSafePoint.mPosition = player->mPosition;
    mSafePoint.mPrevPosition = player->mPosition;
    mSafePoint.mIsInWater = false;
    mFallbackPoint.mPosition.x = player->mPosition.x;
    mFallbackPoint.mPosition.y = player->mPosition.y;
    s32 i = 0;
    mFallbackPoint.mPosition.z = player->mPosition.z;
    mFallbackPoint.mPrevPosition = player->mPosition;
    mFallbackPoint.mIsInWater = false;
    do {
        s32 v30 = i * 5;
        i++;
        s32 v31 = (s32)((u8*)this + v30 * 8);
        field<s32>(v31, 0x90) = bits(mSafePoint.mPosition.x);
        field<s32>(v31, 0x94) = bits(mSafePoint.mPosition.y);
        field<s32>(v31, 0x98) = bits(mSafePoint.mPosition.z);
        field<s32>(v31, 0x9C) = bits(mSafePoint.mPrevPosition.x);
        field<s32>(v31, 0xA0) = bits(mSafePoint.mPrevPosition.y);
        field<s32>(v31, 0xA4) = bits(mSafePoint.mPrevPosition.z);
        field<u8>(v31, 0xB4) = 0;
    } while (i < 4);
    mFrescoTexture->unk168 = (s32)(s32)0x80000000;
    clearContacts();
    resetFrame();
}

PlayerMover::~PlayerMover()
{

}

bool PlayerObject::isAtSandPillar()
{
    sead::Vector3f sum2;
    sead::Vector3f frontPosition;
    sead::Vector3f backPosition;
    sead::Vector3f front;
    sead::Vector3f back;
    sead::Vector3f sum;
    bool v6;
    makeVector(&front, mAngle, 1.0f);
    front.y = -1.5f;
    makeVector(&back, mAngle, -1.0f);
    back.y = -1.5f;
    sum.setAdd(front, mPosition);
    frontPosition = sum;
    if (!ObjSandRod::isOnPillar(&frontPosition, mSandRodId)) {
        sum2.setAdd(back, mPosition);
        backPosition = sum2;
        v6 = ObjSandRod::isOnPillar(&backPosition, mSandRodId);
        if (!v6) return v6;
    }
    v6 = true;
    return v6;
}
