#include "Field/MapVRHera.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapVRBase.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "Types.hpp"

ActorModel* MapVRHera::createModel(ActorParam* param, const sead::SafeString& name, s32 flags)
{
    s32 arg[15];
    sead::Matrix33f rotation;
    sead::FormatFixedSafeString<64> path("MapActor/%s.bch", param->mModelName->cstr());
    ModelData* modelData = sModelResourceMgr->find(path, -1)->findModel(name);
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = modelData;
    ((ModelCreateArg*)arg)->mSource = NULL;
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->unk1D = 0;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mFlags = flags;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)arg));
    actorModel->setPriority(32);
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    actorModel->mFlags |= 0x40000000;
    makeMatrix(&actorModel->mMatrix, &rotation, &param->mPosition);
    actorModel->mFlags |= 0x40000000;
    actorModel->mScale = param->mScale;
    actorModel->updateMatrix();
    return actorModel;
}

void MapVRHera::postCalc(s32 result)
{
    sead::Matrix33f towerRotation;
    sead::Matrix33f cloudRotation;
    MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
    if (currentMapRoom && mCurrentRoom != currentMapRoom) {
        mCurrentRoom = currentMapRoom;
        mIsShownInRoom = false;
        if (currentMapRoom->mParam.mRailTurnFrames == 0) {
            mIsShownInRoom = true;
            mIsShown = true;
        }
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2->mPlayerPosition->y > 100.0f) mIsShown = false;
    bool isShownInRoom = mIsShownInRoom;
    if (isShownInRoom != mIsShown && !isShownInRoom && !sPlayerMgr2->isChangingRoomNext()) mIsShown = false;
    mCloudModel->setVisible(mIsShown);
    mMountainModel->setVisible(mIsShown);
    if (mIsShown) {
        mCloudAngle = sMapVRHeraCloudRotateSpeed + mCloudAngle;
        mTowerAngle = sMapVRHeraTowerRotateSpeed + mTowerAngle;
        makeRotationXYZ(&cloudRotation, 0, mCloudAngle, 0);
        ActorModel* cloudModel = mCloudModel;
        cloudModel->mFlags |= 0x40000000;
        makeMatrix(&cloudModel->mMatrix, &cloudRotation, &mPosition);
        mCloudAnimator->update();
        mCloudAnimator->apply(mCloudModel, 0);
        mCloudModel->updateMatrix();
        makeRotationXYZ(&towerRotation, 0, mTowerAngle, 0);
        ActorModel* towerModel = mTowerModel;
        towerModel->mFlags |= 0x40000000;
        makeMatrix(&towerModel->mMatrix, &towerRotation, &mPosition);
        mTowerModel->updateMatrix();
    }
    Actor::postCalc(result);
}

MapVRHera::MapVRHera(ActorParam* param)
    : MapVRBase(param)
{
    AnimRequest request;
    const char* animatorName;
    Animator* animator;
    mHeight = param->mPosition.y;
    sSceneMgr->setClearing(false);
    mCloudModel = createModel(param, "vr_Hera_Cloud", 1);
    mTowerModel = createModel(param, "vr_Hera", 0);
    mMountainModel = createModel(param, "vr_Hera_mountain", 0);
    mCloudAnimator = NULL;
    mCurrentRoom = NULL;
    mCloudAngle = 0;
    mTowerAngle = 0;
    mIsShownInRoom = true;
    mIsShown = true;
    unk42E = 0;
    ActorProfile* profile = mProfile;
    void* p = operator new(0xA8);
    if (!p) {
        mCloudAnimator = (Animator*)p;
    } else {
        if (!profile) {
            animatorName = "animator";
        } else {
            animatorName = sEmptyString.cstr();
        }
        new (p) Animator(1, animatorName, 1);
        mCloudAnimator = (Animator*)p;
    }
    sead::FormatFixedSafeString<64> path("MapActor/%s.bch", param->mModelName->cstr());
    ModelResource* modelResource = sModelResourceMgr->find(path, -1);
    mCloudAnimator->loadResource(0, "vr_Hera_Cloud", modelResource);
    mCloudAnimator->createBuffers(-1, -1, mCloudModel);
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mCloudAnimator->play(&request);
}

MapVRHera::~MapVRHera()
{

}
