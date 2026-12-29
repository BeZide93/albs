#include "Actor/Player/GetItemModelParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/GetItemModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

sead::Heap* GameResourceMgr::resetGetItemHeap()
{
    sead::Heap* heap = mGetItemLevel.mHeap;
    heap->freeAll();
    return mGetItemLevel.mHeap;
}

void GetItemModel::updateModel()
{
    sead::Vector3f position3;
    sead::Vector3f position2;
    sead::Matrix34f modelMatrix;
    sead::Matrix34f positionMatrix;
    sead::Vector3f position;
    sead::Matrix34f offsetMatrix;
    sead::Matrix34f matrix;
    sead::Matrix34f rotationZ;
    sead::Vector3f atOffset;
    if (!mModel) return;
    f32 wobble = mWobble;
    f32 wobbleScale = 1.0f;
    if (wobble != 0.0f) {
        s32 wobbleAngle = mWobbleAngle;
        f32* sinCos = &sSinCosTable[((u32)wobbleAngle >> 0x18) * 4];
        wobbleScale = wobbleScale - wobble * (sinCos[2] + sinCos[3] * ((f32)(u32)(wobbleAngle & 0xFFFFFF) * 5.9604645e-8f));
        if (wobbleScale < 0.01f) wobbleScale = 0.01f;
    }
    f32 scale = mParam->mScale * wobbleScale;
    sead::Vector3f* at = sCameraMgr->getAt();
    position.setAdd(*at, mParam->mOffset);
    atOffset = position;
    position2.setAdd(atOffset, sGetItemEffectOffset);
    f32 x11 = position2.x;
    f32 y = position2.y;
    f32 z = position2.z;
    positionMatrix.m[0][0] = 1.0f;
    positionMatrix.m[0][1] = 0.0f;
    positionMatrix.m[0][2] = 0.0f;
    positionMatrix.m[1][0] = 0.0f;
    positionMatrix.m[1][1] = 1.0f;
    positionMatrix.m[1][2] = 0.0f;
    positionMatrix.m[2][0] = 0.0f;
    positionMatrix.m[2][1] = 0.0f;
    positionMatrix.m[2][2] = 1.0f;
    positionMatrix.m[0][3] = x11;
    positionMatrix.m[1][3] = y;
    positionMatrix.m[2][3] = z;
    GetItemParam* param = mParam;
    offsetMatrix.m[0][0] = 1.0f;
    offsetMatrix.m[0][1] = 0.0f;
    offsetMatrix.m[0][2] = 0.0f;
    offsetMatrix.m[1][0] = 0.0f;
    offsetMatrix.m[1][1] = 1.0f;
    offsetMatrix.m[1][2] = 0.0f;
    offsetMatrix.m[2][0] = 0.0f;
    offsetMatrix.m[2][1] = 0.0f;
    offsetMatrix.m[2][2] = 1.0f;
    offsetMatrix.m[0][3] = param->mModelOffset.x;
    offsetMatrix.m[1][3] = param->mModelOffset.y;
    offsetMatrix.m[2][3] = param->mModelOffset.z;
    GetItemParam* param2 = mParam;
    s32 angleX = degToAngle(param2->mRotation.x);
    s32 angleY = degToAngle(param2->mRotation.y);
    s32 angleZ = degToAngle(param2->mRotation.z);
    position3.x = 0.0f;
    position3.y = 0.0f;
    position3.z = 0.0f;
    makeMatrix(&modelMatrix, angleX, angleY, &position3);
    makeRotation(&rotationZ, 0, 0, angleZ);
    multiplyMatrix(&modelMatrix, &modelMatrix, &rotationZ);
    multiplyMatrix(&modelMatrix, &modelMatrix, &offsetMatrix);
    scaleMatrix(&modelMatrix, scale);
    multiplyMatrix(&matrix, &positionMatrix, &modelMatrix);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, &matrix);
    if (mModel->mIsVisible) {
        Animator* skeletalAnimator = mSkeletalAnimator;
        if (skeletalAnimator) {
            skeletalAnimator->update();
            mSkeletalAnimator->apply(mModel, 0);
        }
        Animator* materialAnimators = mMaterialAnimators[0];
        if (materialAnimators) {
            materialAnimators->update();
            mMaterialAnimators[0]->apply(mModel, 0);
        }
        Animator* materialAnimators2 = mMaterialAnimators[1];
        if (materialAnimators2) {
            materialAnimators2->update();
            mMaterialAnimators[1]->apply(mModel, 0);
        }
    }
    mModel->updateMatrix();
}

namespace {

void initToken(sead::TokenIterator* token, sead::SafeString* string, s32 index, const char* delimiter)
{
    token->mString = string;
    token->mIndex = index;
    token->mDelimiter = delimiter;
}

bool contains(const sead::SafeString& string, char letter)
{
    const char* top = string.cstr();
    for (s32 i = 0; i <= sead::SafeString::cMaximumLength && top[i] != '\0'; i++) {
        if (top[i] == letter) return true;
    }
    return false;
}

void forwardToken(sead::TokenIterator* token)
{
    s32 index = token->mIndex;
    s32 length = token->mString->calcLength();
    if (index < 0 || length < index) return;
    while (token->mString->mStringTop[index] != '\0' && !contains(token->mDelimiter, token->mString->mStringTop[index])) index++;
    token->mIndex = index + 1;
}

const char* getPart(const sead::SafeString& string, s32 start)
{
    s32 length = string.calcLength();
    return start < 0 || length < start ? sEmptyString.mStringTop : &string.mStringTop[start];
}

void getToken(const sead::TokenIterator& token, sead::BufferedSafeString* out)
{
    sead::TokenIterator next = token;
    forwardToken(&next);
    s32 length = next.mIndex - token.mIndex - 1;
    sead::SafeString part = getPart(*token.mString, token.mIndex);
    if (length < 0) length = part.calcLength();
    if (length >= out->bufferSize()) length = out->bufferSize() - 1;
    memcpy(out->buffer(), part.cstr(), length);
    out->buffer()[length] = '\0';
}

enum { cAnimFrame_Loop = -2, cAnimFrame_Once = -1 };

// At a frame of its own the animation stands still.
void startAnim(Animator* animator, s32 frame)
{
    AnimRequest request(0, 10, false);
    animator->play(&request);
    if (frame == cAnimFrame_Loop) {
        animator->setFrame(0.0f, 1.0f);
        animator->mTracks[0].mIsLoop = true;
    } else if (frame == cAnimFrame_Once) {
        animator->setFrame(0.0f, 1.0f);
        animator->mTracks[0].mIsLoop = false;
    } else if (frame >= 0) {
        animator->setFrame(frame, 0.0f);
        animator->mTracks[0].mIsLoop = false;
    }
}

} // namespace

void GetItemModel::load()
{
    sead::SafeString path = mParam->mModelName;
    if (path.mStringTop[0] == '\0') return;

    // The last part of the path is the name of the file.
    sead::FixedSafeString<64> name;
    sead::TokenIterator token;
    sead::TokenIterator end;
    initToken(&token, &path, 0, "/");
    initToken(&end, &path, path.calcLength() + 1, "/");
    for (; token.mIndex != end.mIndex; forwardToken(&token)) getToken(token, &name);
    sead::FixedSafeString<128> filePath("GetItem/");
    filePath.append(name, -1);

    ModelLoadArg loadArg;
    loadArg.mArchive = -1;
    loadArg.mCopiesData = true;
    loadArg.mIsUnlisted = true;
    loadArg.mName = filePath.mStringTop;
    loadArg.mHeap = sGameResourceMgr->resetGetItemHeap();
    ModelResource* resource = sModelResourceMgr->load(&loadArg);

    ModelCreateArg createArg;
    createArg.mModelData = (ModelData*)resource->mModels.at(0);
    createArg.mSource = NULL;
    createArg.mFlags = 1;
    createArg.mModelKind = 1;
    createArg.unk1D = 0;
    createArg.mMaterialHeap = NULL;
    createArg.mCommandHeap = NULL;
    createArg.unk28 = 0;
    createArg.unk2C = 0;
    createArg.mSkeletonState = NULL;
    createArg.mMaterialStates = NULL;
    createArg.mSharesMaterials = true;
    createArg.unk39 = 0xC4;
    mModel = createActorModel(&createArg);

    if (mParam->mSkeletalAnimName.mStringTop[0] != '\0') {
        mSkeletalAnimator = new Animator(1, mParam->mSkeletalAnimName.cstr(), 1);
        mSkeletalAnimator->loadResource_00169688(0, mParam->mSkeletalAnimName.cstr(), resource);
        mSkeletalAnimator->createBuffers(-1, -1, NULL);
        startAnim(mSkeletalAnimator, mParam->mSkeletalAnimFrame);
    }
    for (s32 i = 0; i < 2; i++) {
        if (mParam->mMaterialAnimNames[i].mStringTop[0] == '\0') continue;
        mMaterialAnimators[i] = new Animator(1, mParam->mMaterialAnimNames[i].cstr(), 1);
        mMaterialAnimators[i]->loadResource(0, mParam->mMaterialAnimNames[i].cstr(), resource);
        mMaterialAnimators[i]->createBuffers(-1, -1, NULL);
        startAnim(mMaterialAnimators[i], mParam->mMaterialAnimFrames[i]);
    }

    LightSlot* slot = sLightMgr->mCommonTransition.mSlots[0];
    u16 lightSet = slot != NULL ? slot->mIndex : 0;
    mModel->setLightSet(lightSet, true, false);
    sLightMgr->mEnvironment.mLightSets[lightSet].mFlags |= 1;
    if (mModel != NULL) {
        mWobbleAngle = 0;
        mWobble = 0.6f;
    }
    updateModel();
    mModel->setVisible(false);
}

void GetItemModel::update()
{
    f32 x4;
    if (mModel) {
        f32 newWobble = 0.0f;
        mWobbleAngle = sGetItemWobbleStep + mWobbleAngle;
        f32 wobble = mWobble;
        f32 step = -wobble * 0.065f;
        f32 target = newWobble;
        if (!(step > newWobble)) step = -step;
        if (step < 0.0005f) {
            step = 0.0005f;
        } else if (step > 3.40282347e38f) {
            step = 3.40282347e38f;
        }
        if (!(wobble < target)) {
            if (!(wobble > target)) goto L31;
            x4 = wobble - step;
            if (!(x4 <= target) && !(x4 > wobble)) goto L30;
        } else {
            x4 = wobble + step;
            if (!(target <= x4) && !(wobble > x4)) goto L30;
        }
        mWobble = target;
        goto L31;
    L30:;
        mWobble = x4;
    L31:;
        f32 wobble2 = mWobble;
        if (wobble2 > newWobble) newWobble = wobble2;
        mWobble = newWobble;
    }
    updateModel();
}

GetItemModel::GetItemModel(PlayerObject* player, GetItem item)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mModel = NULL;
    mPlayer = player;
    mSkeletalAnimator = NULL;
    mMaterialAnimators[0] = NULL;
    mMaterialAnimators[1] = NULL;
    mWobbleAngle = 0;
    mWobble = 1.0f;
    mItem = item;
    GetItemParam* getItemParams = sPlayerObjectMgr->mModelResources->mGetItemParams;
    mEffect.mEvent = NULL;
    mParam = &getItemParams[item];
}

GetItemModel::~GetItemModel()
{
    xlink::EventELink* event = mEffect.mEvent;
    if (event && event->mId == mEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}
