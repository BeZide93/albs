#include "Actor/Object/MassRupee.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassFire.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupeeState.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/ConstantColor.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dAnimPrimitive.hpp"
#include "Gfx/H3dAnimTarget.hpp"
#include "Gfx/H3dAnimType.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Heap/AllocateAligned.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays9.hpp"
#include "Types.hpp"

void func_0038793C();
void func_00506FE4();
extern f32 data_0069E82C;
extern f32 data_0069E830;
extern f32 data_0069E834;
extern f32 data_0069E838;

bool AnimData::bind(H3dModel* model, H3dMaterialStates* materials)
{
    s32 newResult;
    H3dAnimation* animation = mAnimation;
    s32 result = 0;
    H3dAnimType type = animation->mType;
    if (type == cH3dAnimType_Skeletal) {
        newResult = mBinding.bindBones(animation, model);
    } else {
        if (type == cH3dAnimType_Material) {
            s32 v4 = mBinding.bindMaterials(animation, model);
            s32 elementNum = animation->mElementNum;
            result = v4;
            s32 i = 0;
            if (elementNum != 0) {
                H3dAnimElement** elements = animation->mElements;
                while (elements[i]->mPrimitive != cH3dAnimPrimitive_Texture) {
                    i++;
                    if ((u32)elementNum <= (u32)i) goto L26;
                }
                mTextures.bind(animation, model->mResource);
            }
        L26:;
            if (!materials) return 1 & ~((u32)result >> 0xF);
            ::markAnimatedMaterials(animation, materials, &mBinding);
            return 1 & ~((u32)result >> 0xF);
        }
        if (type != cH3dAnimType_Visibility) return 1 & ~((u32)result >> 0xF);
        newResult = mBinding.bindMeshes(animation, model);
    }
    result = newResult;
    return 1 & ~((u32)result >> 0xF);
}

// Also marks the model if the actor has a shadow.
ActorModel* createActorModel(ActorProfile* profile, ModelCreateArg* arg)
{
    ActorModel* actorModel = createActorModel(arg);
    if (profile) {
        s32 i = 0;
        for (;;) {
            if (profile->mShapeTable.hasShadow(i)) {
                ActorShadowParam* shadow = profile->mShapeTable.getShadow(i);
                if (shadow->mIsValid && shadow->unk3 != 0) break;
            }
            i++;
            if (i >= 4) return actorModel;
        }
        actorModel->mFlags |= 0x100000;
    }
    return actorModel;
}

void applyMaterialAnim(H3dMaterialStates* materials, AnimData* anim, AnimKeyCaches* caches, f32 frame)
{
    H3dAnimation* animation = anim->mAnimation;
    f32 x = animation->mFrameNum - 1.0f;
    if (frame < 0.0f) {
        frame = 0.0f;
    } else if (frame > x) {
        frame = x;
    }
    if (animation->mType == cH3dAnimType_Material) {
        if (!caches) {
            applyMaterialAnim(animation, materials, &anim->mBinding, &anim->mTextures, frame, 0.0f);
            return;
        }
        applyMaterialAnim(animation, materials, &anim->mBinding, &anim->mTextures, frame, 0.0f, caches);
    }
}

// True if at least two torches burn, or if the light around the player or another light reaches the rupee.
bool MassRupee::isLit(s32 index, MassRupeeUnit* units)
{
    s32 lightSphere[23];
    MassRupeeUnit* unit;
    bool isHit;
    LightMgr* sLightMgr2 = sLightMgr;
    LightTransition* transition = sLightMgr2->mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights && darkLights->mLevel >= 2) goto L4E;
    }
    ((CollisionShapeSphere*)lightSphere)->mPosition.x = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPosition.y = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPosition.z = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPrevPosition.x = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPrevPosition.y = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPrevPosition.z = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mLastPosition.x = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mLastPosition.y = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mLastPosition.z = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mFlags = 0;
    ((CollisionShapeSphere*)lightSphere)->mIsPlaced = false;
    ((CollisionShapeSphere*)lightSphere)->mAttribute = 0;
    ((CollisionShapeSphere*)lightSphere)->mMin.x = 3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMin.y = 3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMin.z = 3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMax.x = -3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMax.y = -3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMax.z = -3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mType = cCollisionShapeType_Sphere;
    ((CollisionShapeSphere*)lightSphere)->unk50 = 0;
    ((CollisionShapeSphere*)lightSphere)->unk4C = 0;
    field<s32>(((CollisionShapeSphere*)lightSphere), 0x0) = (s32)data_006F0EAC;
    ((CollisionShapeSphere*)lightSphere)->mRadius = 0.0f;
    unit = &units[index];
    if (sLightMgr2->getKandelaarLight(((CollisionShapeSphere*)lightSphere))) {
        f32 radius = ((CollisionShapeSphere*)lightSphere)->mRadius + -2.3f;
        if (radius < 0.0f) radius = 0.0f;
        ((CollisionShapeSphere*)lightSphere)->mRadius = radius;
        if (checkShapes(((CollisionShapeSphere*)lightSphere), unit->mShape, NULL)) goto L4E;
    }
    isHit = checkHitInRoom(unit->mShape, NULL, 2, NULL, NULL);
    if (!isHit) return isHit;
L4E:;
    isHit = true;
    return isHit;
}

// Rupees of the same color share the state of their materials, which the animation "color" sets once.
void MassRupee::createColorStates()
{
    void* states;
    mColorStates[0] = NULL;
    mColorStates[1] = NULL;
    mColorStates[2] = NULL;
    mColorStates[3] = NULL;
    mColorStates[4] = NULL;
    mColorStates[5] = NULL;
    mColorStates[6] = NULL;
    mColorStates[7] = NULL;
    ModelResource* resource = mProfile->mModelResources[0];
    s32 v = resource->mModels.mPtrNum;
    if (v != 0) resource = (ModelResource*)resource->mModels.ptrs();
    ModelData* modelData = v != 0 ? (ModelData*)field<s32>(resource, 0x0) : NULL;
    mModelData = modelData;
    AnimData* animData = mProfile->mModelResources[0]->findAnim("color", 1);
    MassBlock** p = mBlocks.ptrs();
    MassBlock** p2 = &p[mBlocks.mPtrNum];
    while (p != p2) {
        MassBlock* block = *p;
        f32 rupeeColorFrame = getRupeeColorFrame((u8)block->mArgs[1], (u8)block->mArgs[2]);
        s32 v3 = toInt(rupeeColorFrame);
        if ((f32)v3 != rupeeColorFrame && !(0.0f <= rupeeColorFrame)) v3--;
        f32 frame = (f32)v3;
        if (frame < 0.0f) {
            frame = 0.0f;
        } else if (frame > 7.0f) {
            frame = 7.0f;
        }
        s32 colorFrame = toInt(frame);
        H3dMaterialStates** p4 = &mColorStates[safeIndex(colorFrame, 8)];
        if (!*p4) {
            void* p5 = operator new(8);
            if (!p5) {
                states = NULL;
            } else {
                field<s32>(p5, 0x0) = 0;
                states = p5;
                field<s32>(p5, 0x4) = 0;
            }
            mColorStates[safeIndex(colorFrame, 8)] = (H3dMaterialStates*)states;
            modelData->createMaterialStates((H3dMaterialStates*)states, NULL, NULL);
            animData->bind(modelData->mModel, (H3dMaterialStates*)states);
            applyMaterialAnim((H3dMaterialStates*)states, animData, NULL, (f32)colorFrame);
        }
        p = &p[1];
    }
    AnimData* animData2 = mProfile->mModelResources[0]->findAnim("twinkle", 1);
    mTwinkleAnim = animData2;
    u16 curveNum = animData2->mAnimation->mCurveNum;
    mTwinkleCaches.initialize((AnimKeyCache*)allocateAligned(curveNum << 5, 16), curveNum);
    mTwinkleEndFrame = mTwinkleAnim->mAnimation->mFrameNum - 1.0f;
    mIsTwinkleLoop = true;
    mTwinklePrevFrame = 0.0f;
    mTwinkleFrame = 0.0f;
    mTwinkleSpeed = 1.0f;
    mTwinkleLoopNum = 0;
}

void MassRupee::createUnits()
{
    MassRupeeUnit* buffer4;
    MassRupeeUnit* buffer5;
    HitInfo* newHitInfo;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* p = operator new[](ptrNum * 0x30, NULL, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_00506FE4, 0x30, ptrNum);
        if (p) {
            mUnits.mBuffer = (MassRupeeUnit*)p;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = -1;
    MassBlock** p4 = &p3[mBlocks.mPtrNum];
    while (p3 != p4) {
        i++;
        CollisionShape* shape = createShape(0);
        sead::Vector3f* blockPosition = &(*p3)->mPosition;
        f32 y = blockPosition->y;
        f32 z = blockPosition->z;
        shape->mPosition.x = blockPosition->x;
        shape->mPosition.y = y;
        shape->mPosition.z = z;
        shape->update();
        s32 v6 = i;
        shape->mFlags |= 1;
        shape->mAttribute = 7;
        MassRupeeUnit* buffer = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)v6) buffer = &buffer[v6];
        buffer->mModel = mModels.at(i);
        void* hook = operator new(0x58);
        void* newHook = hook;
        if (newHook) {
            __aeabi_memclr(hook, 0x58);
            new (newHook) sead::IDisposer();
            field<s32>(newHook, 0x10) = 0;
            field<s32>(newHook, 0x14) = 0;
            field<s32>(newHook, 0x18) = (s32)newHook;
            field<s32>(newHook, 0x1C) = 0;
            field<s32>(newHook, 0x20) = 0;
            field<u8>(newHook, 0x38) = 0;
            field<s32>(newHook, 0x0) = (s32)data_006E83AC;
            f32 x25 = data_0069E834;
            f32 x26 = data_0069E838;
            if ((s32)((u8*)newHook + 0x24) != 0) {
                field<s32>(newHook, 0x28) = (s32)newHook;
                field<f32>(newHook, 0x2C) = x25;
                field<f32>(newHook, 0x30) = x26;
                field<s32>(newHook, 0x24) = (s32)data_006F7B6C;
            }
            field<s32>(newHook, 0x20) = (s32)((u8*)newHook + 0x24);
            field<s32>(newHook, 0x0) = (s32)data_006E62C8;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)newHook + 0x39, (void*)&func_0038793C, 5, 6);
            hook = newHook;
        }
        MassRupeeUnit* buffer2 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer2 = &buffer2[i];
        buffer2->mColorHook = (ConstantColorHook*)hook;
        s32 v12 = mUnits.mSize;
        ConstantColorHook* colorHook = ((u32)v12 > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mColorHook;
        MassRupeeUnit* buffer3 = mUnits.mBuffer;
        if ((u32)v12 > (u32)i) buffer3 = &buffer3[i];
        u32* constantColor_ = buffer3->mModel->getConstantColor(0, 5);
        colorHook->mColors[5].mIsUsed = true;
        field<s32>(colorHook, 0x52) = *constantColor_;
        if ((u32)mUnits.mSize > (u32)i) {
            buffer4 = &mUnits.mBuffer[i];
            buffer5 = &mUnits.mBuffer[i];
        } else {
            buffer4 = mUnits.mBuffer;
            buffer5 = mUnits.mBuffer;
        }
        attachMaterialHook(buffer4->mModel, 0, (MaterialHook*)buffer5->mColorHook);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mShape = shape;
        newHitInfo = new HitInfo();
        p3 = &p3[1];
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mHitInfo = newHitInfo;
    }
}

ActorModel* MassRupee::createBlockModel(MassBlock* block, s32 type, s32 resourceKind, s32 index)
{
    s32 modelCreateArg[15];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ModelResource* modelResources = mProfile->mModelResources[resourceKind];
    ((ModelCreateArg*)modelCreateArg)->mModelData = (u32)modelResources->mModels.mPtrNum > (u32)index ? (ModelData*)modelResources->mModels.unsafeAt(index) : NULL;
    f32 rupeeColorFrame = getRupeeColorFrame((u8)block->mArgs[1], (u8)block->mArgs[2]);
    H3dMaterialStates** statesOfColor = &mColorStates[0];
    s32 frame = toInt(rupeeColorFrame);
    if ((f32)frame != rupeeColorFrame && !(0.0f <= rupeeColorFrame)) frame--;
    if ((u32)frame < 8) statesOfColor = &statesOfColor[frame];
    H3dMaterialStates* states = *statesOfColor;
    ((ModelCreateArg*)modelCreateArg)->mFlags = type;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = states;
    return createActorModel(mProfile, ((ModelCreateArg*)modelCreateArg));
}

// Fades a rupee out while no light falls on it, 16 of 255 each frame.
void MassRupee::updateAlpha(s32 index, MassRupeeUnit* units)
{
    s32 newColor;
    s32 v = index * 3;
    s32 hook = field<s32>(units, v * 16 + 0x8);
    s32 color = field<s32>(hook, 0x52);
    if (field<u8>(units, v * 16 + 0x2D) == 0) {
        if ((s32)((u32)color >> 0x18) == 0xFF) return;
        newColor = color & 0xFFFFFF | ((u32)color >> 0x18 >= 0xEF ? 0xFF : (s32)((s32)((u32)color >> 0x18) + 16)) << 0x18;
    } else {
        if ((s32)((u32)color >> 0x18) == 0) return;
        newColor = color & 0xFFFFFF | ((u32)color >> 0x18 > 16 ? (s32)((s32)((u32)color >> 0x18) - 16) : 0) << 0x18;
    }
    field<u8>(hook, 0x56) = 1;
    field<s32>(hook, 0x52) = (u32)newColor >> 0x18 << 0x18 | (u32)newColor >> 0x18 >> 8 << 16 | (u32)newColor >> 0x18 >> 16 << 8 | (u32)newColor >> 0x18 >> 0x18;
}

bool MassRupeeUnit::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

MassRupeeUnit::MassRupeeUnit()
{
    mState = cMassRupeeState_Wait;
    mModel = NULL;
    mShape = NULL;
    mHitInfo = NULL;
    f32 x = data_0069E82C;
    f32 x2 = data_0069E830;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x;
    (f32&)mHitDelegate.mFunction[1] = x2;
    mShadow = NULL;
    mAmount = 1;
    mColorFrame = 0;
    mKind = 0;
}

void MassRupee::calc()
{
    s32 b48[4];
    sead::Vector3f vector;
    s32 newState;
    MassRupeeUnit* massRupeeUnit3;
    MassBlock* p;
    LightTransition* transition;
    MassBlock* p2;
    f32 x;
    s32 i = -1;
    s32 index = 0;
    s32 size = mUnits.mSize;
    MassRupeeUnit* buffer = mUnits.mBuffer;
    if (size != 0) {
        field<s32>(b48, 0xC) = (s32)data_006F5988;
        do {
            s32 ptrNum = mBlocks.mPtrNum;
            i++;
            MassRupeeUnit* unit = &buffer[index];
            MassBlock* block = mBlocks.at(i);
            MassRupeeState state = unit->mState;
            if (state == cMassRupeeState_Wait) {
                unit->mHitInfo->reset();
                s32 v3 = index * 3;
                checkHitInRoom((CollisionShape*)field<s32>(buffer, v3 * 16 + 0xC), (ContactDelegate*)((u8*)buffer + v3 * 16 + 0x14), 0x1F00, NULL, NULL);
                MassRupeeUnit* massRupeeUnit2 = &buffer[index];
                HitKind kind = massRupeeUnit2->mHitInfo->mKind;
                if (kind == cHitKind_Body || kind == cHitKind_Sword) {
                    ((EventPlayer*)((u8*)((u32)mBlockEvents.mPtrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL) + 0x4))->setVariation((s16)((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mColorFrame);
                    xlink::UserInstanceELink* userInstanceELink = (xlink::UserInstanceELink*)field<s32>((u32)mBlockEvents.mPtrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL, 0x24);
                    if (userInstanceELink) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b48, userInstanceELink, "Get");
                    newState = 1;
                    massRupeeUnit3 = &buffer[index];
                } else {
                    if (kind != cHitKind_HookShot && kind != cHitKind_Boomerang) {
                        s32 ptrNum2 = mBlocks.mPtrNum;
                        MassBlock* massBlock2 = mBlocks.at(i);
                        if (massBlock2->mFlagNums[1] == 0) goto L113;
                        MassBlock* massBlock3 = (u32)ptrNum2 > (u32)i ? mBlocks.unsafeAt(i) : NULL;
                        if (massBlock3->mArgs[3] != 0) goto L113;
                        s32 v17 = i;
                        if ((u32)ptrNum2 > (u32)v17) {
                            p = mBlocks.unsafeAt(i);
                        } else {
                            p = NULL;
                        }
                        bool isReleased = ((u32)ptrNum2 > (u32)v17 ? mBlocks.unsafeAt(i) : NULL)->isFlagOn(((u32)ptrNum2 > (u32)v17 ? mBlocks.unsafeAt(i) : NULL)->mFlagNums[1], p->mFlagKinds[1]);
                        if (!isReleased) goto L113;
                        MassRupeeUnit* massRupeeUnit4 = &buffer[index];
                        massRupeeUnit4->mModel->setVisible(false);
                        massRupeeUnit4->mShadow->setVisible(false);
                        (mBlocks.at(i))->setFlag(0, true);
                        vector.x = 0.0f;
                        vector.y = 0.3f;
                        vector.z = 0.0f;
                        spawnRupee(&block->mPosition, ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mKind, 4, &vector, -1);
                        buffer[index].mState = cMassRupeeState_Gone;
                        goto L113;
                    }
                    massRupeeUnit2->mModel->setVisible(false);
                    massRupeeUnit2->mShadow->setVisible(false);
                    (mBlocks.at(i))->setFlag(0, true);
                    spawnRupee(&block->mPosition, ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mKind, 0, (sead::Vector3f*)&sead::Vector3f::zero, -1);
                    newState = 2;
                    massRupeeUnit3 = &buffer[index];
                }
                massRupeeUnit3->mState = (MassRupeeState)newState;
            } else if (state == cMassRupeeState_Taken) {
                s32 isAdded = sPlayerMgr->addRupees((s16)((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mAmount);
                if (isAdded != 0) {
                    MassRupeeUnit* massRupeeUnit5 = &buffer[index];
                    massRupeeUnit5->mModel->setVisible(false);
                    massRupeeUnit5->mShadow->setVisible(false);
                    field<s32>(b48, 0x0) = field<s32>(b48, 0xC);
                    field<s32>(b48, 0x4) = (s32)"SE_PL_RUPEE_GET";
                    sSoundMgr->playSystemSE(*(sead::SafeString*)b48, NULL);
                    (mBlocks.at(i))->setFlag(0, true);
                    buffer[index].mState = cMassRupeeState_Gone;
                }
            } else {
                if (state == cMassRupeeState_Gone) goto L129;
                if (state == cMassRupeeState_Hidden) {
                    s32 v37 = i;
                    if ((u32)ptrNum > (u32)v37) {
                        p2 = mBlocks.unsafeAt(i);
                    } else {
                        p2 = NULL;
                    }
                    bool hasAppeared = ((u32)ptrNum > (u32)v37 ? mBlocks.unsafeAt(i) : NULL)->isFlagOn(((u32)ptrNum > (u32)v37 ? mBlocks.unsafeAt(i) : NULL)->mFlagNums[1], p2->mFlagKinds[1]);
                    if (hasAppeared) {
                        MassRupeeUnit* massRupeeUnit6 = &buffer[index];
                        massRupeeUnit6->mModel->setVisible(true);
                        massRupeeUnit6->mShadow->setVisible(true);
                        buffer[index].mState = cMassRupeeState_Wait;
                    }
                }
            }
        L113:;
            transition = sLightMgr->mTransition;
            if (transition) {
                DarkLightFollower* darkLights = transition->mDarkLights;
                if (darkLights && darkLights->mEntryNum != 0) {
                    bool canBeSeen = isLit(index, buffer);
                    MassRupeeUnit* massRupeeUnit7 = &buffer[index];
                    if (!canBeSeen) {
                        massRupeeUnit7->mIsUnlit = true;
                    } else {
                        massRupeeUnit7->mIsUnlit = false;
                    }
                    updateAlpha(index, buffer);
                }
            }
        L129:;
            index++;
        } while (index != size);
    }
    f32 twinkleFrame = mTwinkleFrame;
    bool v48 = mIsTwinkleLoop;
    f32 frame = twinkleFrame + mTwinkleSpeed;
    mTwinklePrevFrame = twinkleFrame;
    mTwinkleFrame = frame;
    f32 twinkleEndFrame = mTwinkleEndFrame;
    if (!v48) {
        if (frame > twinkleEndFrame) {
            mTwinkleFrame = twinkleEndFrame;
        } else {
            if (!(frame > 0.0f)) frame = 0.0f;
            mTwinkleFrame = frame;
        }
    } else if (!(frame > twinkleEndFrame)) {
        if (frame < 0.0f) {
            mTwinkleLoopNum++;
            mTwinkleFrame = frame + twinkleEndFrame;
        }
    } else {
        mTwinkleLoopNum++;
        mTwinkleFrame = frame - twinkleEndFrame;
    }
    for (s32 j = 0; j < 8; j++) {
        H3dMaterialStates** states = &mColorStates[safeIndex(j, 8)];
        if (*states) {
            mTwinkleAnim->bind(mModelData->mModel, mColorStates[safeIndex(j, 8)]);
            applyMaterialAnim(mColorStates[safeIndex(j, 8)], mTwinkleAnim, &mTwinkleCaches, mTwinkleFrame);
        }
    }
}

MassRupee::MassRupee(ActorParam* param)
    : MassBase(param)
{
    f32 x;
    MassBlock* p8;
    s32 amount;
    s32 index;
    MassBlock* block;
    MassBlock* p6;
    s32 newColor;
    MassBlock* p7;
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    mTwinkleAnim = NULL;
    mTwinkleCaches.mCaches = NULL;
    mTwinkleCaches.mNum = 0;
    mTwinkleFrame = 0.0f;
    mTwinklePrevFrame = 0.0f;
    mTwinkleSpeed = 1.0f;
    mTwinkleEndFrame = 0.0f;
    mTwinkleLoopNum = 0;
    mIsTwinkleLoop = false;
    createColorStates();
    sActorMgr->mCourseWork->mRupeeFlags.initStage(param);
    createModels(param, 0, 0, 0);
    createUnits();
    MassBlock** p = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** p2 = &p[mBlocks.mPtrNum];
    while (p != p2) {
        MassRupeeUnit* unit = (u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i];
        Shadow* shadow = createShadow(0);
        unit->mShadow = shadow;
        if (shadow) {
            shadow->setPosition(&(*p)->mPosition);
            unit->mShadow->updateScale();
            unit->mShadow->setVisible(true);
        }
        p = &p[1];
        i++;
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 j = 0;
    MassBlock** p4 = &p3[mBlocks.mPtrNum];
    while (p3 != p4) {
        MassRupeeUnit* massRupeeUnit2 = (u32)mUnits.mSize <= (u32)j ? mUnits.mBuffer : &mUnits.mBuffer[j];
        MassBlock* p32 = *p3;
        s32 kind = (u8)p32->mArgs[1];
        s32 frame = toInt(getRupeeColorFrame(kind, (u8)p32->mArgs[2]));
        massRupeeUnit2->mKind = kind;
        massRupeeUnit2->mColorFrame = frame;
        if (kind == 0) {
            massRupeeUnit2->mAmount = 1;
        } else if (kind == 1) {
            massRupeeUnit2->mAmount = 5;
        } else {
            if (kind == 2) {
                amount = 0x14;
            } else {
                if (kind != 3) goto L75;
                amount = 0x32;
            }
            massRupeeUnit2->mAmount = amount;
        }
    L75:;
        p3 = &p3[1];
        j++;
    }
    s32 size = mUnits.mSize;
    MassRupeeUnit* buffer = mUnits.mBuffer;
    s32 k = -1;
    for (index = 0; index != size; index++) {
        k++;
        ActorModel* model = buffer[index].mModel;
        if ((u32)mBlocks.mPtrNum > (u32)k) {
            block = mBlocks.unsafeAt(k);
            p6 = mBlocks.unsafeAt(k);
        } else {
            block = NULL;
            p6 = NULL;
        }
        bool isGone = p6->isFlagOn(0);
        if (!isGone) {
            s32 ptrNum = mBlocks.mPtrNum;
            MassBlock* massBlock = mBlocks.at(k);
            if (massBlock->mFlagNums[1] != 0) {
                MassBlock* args = (MassBlock*)((u32)ptrNum > (u32)k ? mBlocks.unsafeAt(k) : NULL)->mArgs[3];
                if ((u32)(s32)args == (u32)1) {
                    s32 v22 = k;
                    if ((u32)ptrNum > (u32)v22) {
                        p7 = mBlocks.unsafeAt(k);
                        args = mBlocks.unsafeAt(k);
                        p8 = mBlocks.unsafeAt(k);
                    } else {
                        p7 = NULL;
                    }
                    u8 flagKinds = p7->mFlagKinds[1];
                    if ((u32)ptrNum <= (u32)v22) {
                        args = NULL;
                        p8 = NULL;
                    }
                    bool hasAppeared = p8->isFlagOn(args->mFlagNums[1], flagKinds);
                    if (!hasAppeared) {
                        MassRupeeUnit* massRupeeUnit3 = &buffer[index];
                        massRupeeUnit3->mModel->setVisible(false);
                        massRupeeUnit3->mShadow->setVisible(false);
                        buffer[index].mState = cMassRupeeState_Hidden;
                        goto LBA;
                    }
                    MassRupeeUnit* massRupeeUnit4 = &buffer[index];
                    massRupeeUnit4->mModel->setVisible(true);
                    massRupeeUnit4->mShadow->setVisible(true);
                    buffer[index].mState = cMassRupeeState_Wait;
                    goto LBA;
                }
            }
            model->mFlags |= 0x40000000;
            model->mMatrix.m[0][3] = block->mPosition.x;
            model->mMatrix.m[1][3] = block->mPosition.y;
            model->mMatrix.m[2][3] = block->mPosition.z;
            model->updateMatrix();
        } else {
            MassRupeeUnit* massRupeeUnit5 = &buffer[index];
            massRupeeUnit5->mModel->setVisible(false);
            massRupeeUnit5->mShadow->setVisible(false);
            buffer[index].mState = cMassRupeeState_Gone;
        }
    LBA:;
        LightTransition* transition = sLightMgr->mTransition;
        if (transition) {
            DarkLightFollower* darkLights = transition->mDarkLights;
            if (darkLights && darkLights->mEntryNum != 0) {
                s32 color = field<s32>(buffer[index].mColorHook, 0x52);
                bool canBeSeen = isLit(index, buffer);
                if (!canBeSeen) {
                    buffer[index].mIsUnlit = true;
                    newColor = color & 0xFFFFFF | 0;
                } else {
                    buffer[index].mIsUnlit = false;
                    newColor = color & 0xFFFFFF | (s32)0xFF000000;
                }
                p8 = (MassBlock*)(0xFF & (u32)newColor >> 0x18 >> 16);
                ConstantColor* constantColor = &buffer[index].mColorHook->mColors[5];
                constantColor->mIsUsed = true;
                field<s32>(constantColor, 0x0) = (u32)newColor >> 0x18 << 0x18 | (0xFF & (u32)newColor >> 0x18 >> 8) << 16 | (s32)p8 << 8 | (u32)newColor >> 0x18 >> 0x18;
            }
        }
    }
}

MassRupee::~MassRupee()
{

}

bool MassBlock::isFlagOn(s32 index)
{
    return sMapMgr->isFlagOn(mFlagNums[index], mFlagKinds[index]);
}

bool MassBlock::isFlagOn(s32 num, s32 kind)
{
    return sMapMgr->isFlagOn(num, kind);
}

void MassBlock::setFlag(s32 index, bool isOn)
{
    sMapMgr->setFlag(mFlagNums[index], mFlagKinds[index], isOn);
}

// Writes the values of this frame into the materials.
void applyMaterialAnim(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding, TextureBinding* textures, f32 frame, f32 defaultValue)
{
    s32 value[9];
    f32 x16;
    f32 x17;
    f32 component;
    f32 x7;
    f32 x8;
    sead::Vector2f* target_;
    f32 x;
    f32* texCoord;
    s32 etc1Textures4;
    f32 colorComponent;
    sead::Vector2f* current;
    field<f32>(value, 0x1C) = frame;
    field<f32>(value, 0x20) = defaultValue;
    field<f32>(value, 0x14) = x16;
    field<f32>(value, 0x18) = x17;
    for (s32 i = 0; (u32)animation->mElementNum > (u32)i; i++) {
        u16 material = binding->mIndices[i];
        if (material - 0xFF00 != 0xFF) {
            s32 v = material * 0x11;
            H3dMaterialState* state = (H3dMaterialState*)((u8*)materials->mStates + v * 20);
            H3dAnimElement* element = animation->mElements[i];
            H3dAnimPrimitive primitive = element->mPrimitive;
            if (primitive == cH3dAnimPrimitive_Float) {
                u32 flags = element->mFlags;
                if ((s32)(flags & 0x100) == 0) {
                    if ((s32)(flags & 1) != 0) {
                        defaultValue = flt((s32)element->mCurves[0]);
                    } else {
                        defaultValue = element->mCurves[0]->evaluate(frame);
                    }
                }
                H3dAnimTarget target = element->mTarget;
                if (target == cH3dAnimTarget_TexCoordRotation0) {
                    state->mTexCoordRotation0 = defaultValue;
                } else {
                    if (target == cH3dAnimTarget_TexCoordRotation1) {
                        texCoord = &state->mTextureMatrices.mRows[1].z;
                    } else {
                        if (target != cH3dAnimTarget_TexCoordRotation2) goto LCD;
                        texCoord = &state->mTextureMatrices.mRows[3].x;
                    }
                    texCoord[40] = defaultValue;
                }
            } else if (primitive == cH3dAnimPrimitive_Vector2) {
                switch (element->mTarget - 0x13) {
                case 0:
                    current = &state->mTexCoordScale0;
                    break;
                case 2:
                    current = &state->mTexCoordTranslation0;
                    break;
                case 3:
                    current = &state->mTexCoordScale1;
                    break;
                case 5:
                    current = &state->mTexCoordTranslation1;
                    break;
                case 6:
                    current = &state->mTexCoordScale2;
                    break;
                case 8:
                    current = &state->mTexCoordTranslation2;
                    break;
                case 1: case 4: case 7: default:
                    current = NULL;
                    break;
                }
                copy<2>(value, current);
                for (s32 j = 0; j < 2; j++) {
                    u32 flags2 = element->mFlags;
                    if ((s32)(flags2 & lsl(0x100, j)) == 0) {
                        s32 v4 = (s32)((u8*)element + j * 4);
                        if ((s32)(flags2 & lsl(1, j)) != 0) {
                            component = field<f32>(v4, 0xC);
                        } else {
                            component = ((H3dCurve*)field<s32>(v4, 0xC))->evaluate(frame);
                        }
                        field<f32>(value, j * 4) = component;
                    }
                }
                switch (element->mTarget - 0x13) {
                case 0:
                    x7 = field<f32>(value, 0x0);
                    x8 = field<f32>(value, 0x4);
                    target_ = &state->mTexCoordScale0;
                    break;
                case 2:
                    x7 = field<f32>(value, 0x0);
                    x8 = field<f32>(value, 0x4);
                    target_ = &state->mTexCoordTranslation0;
                    break;
                case 3:
                    x7 = field<f32>(value, 0x0);
                    x8 = field<f32>(value, 0x4);
                    target_ = &state->mTexCoordScale1;
                    break;
                case 5:
                    x7 = field<f32>(value, 0x0);
                    x8 = field<f32>(value, 0x4);
                    target_ = &state->mTexCoordTranslation1;
                    break;
                case 6:
                    x7 = field<f32>(value, 0x0);
                    x8 = field<f32>(value, 0x4);
                    target_ = &state->mTexCoordScale2;
                    break;
                case 8:
                    x7 = field<f32>(value, 0x0);
                    x8 = field<f32>(value, 0x4);
                    target_ = &state->mTexCoordTranslation2;
                    break;
                case 1: case 4: case 7: default:
                    goto LCD;
                }
                target_->x = x7;
                target_->y = x8;
            } else if (primitive == cH3dAnimPrimitive_Color) {
                for (s32 k = 0; k < 4; k++) {
                    u32 flags3 = element->mFlags;
                    if ((s32)(flags3 & lsl(0x100, k)) == 0) {
                        s32 v7 = (s32)((u8*)element + k * 4);
                        if ((s32)(flags3 & lsl(1, k)) != 0) {
                            colorComponent = field<f32>(v7, 0xC);
                        } else {
                            colorComponent = ((H3dCurve*)field<s32>(v7, 0xC))->evaluate(frame);
                        }
                        field<f32>(value, k * 4) = colorComponent;
                    }
                }
                setMaterialColor(state, (sead::Color4f*)value, ~(element->mFlags & 0xF00) << 8, element->mTarget);
            } else if (primitive == cH3dAnimPrimitive_Texture) {
                u32 flags4 = element->mFlags;
                if ((s32)(flags4 & 0x100) == 0) {
                    if ((s32)(flags4 & 1) != 0) {
                        defaultValue = flt((s32)element->mCurves[0]);
                    } else {
                        defaultValue = element->mCurves[0]->evaluate(frame);
                    }
                }
                H3dAnimTarget target2 = element->mTarget;
                H3dTexture* texture = textures->mTextures[toInt(defaultValue)];
                if (target2 == cH3dAnimTarget_Texture0) {
                    u32* unit0Commands = texture->mUnit0Commands;
                    u8 v14 = texture->mFormat;
                    state->mTexture0CommandNum = texture->mUnit0CommandNum;
                    state->mTexture0Commands = unit0Commands;
                    u8 etc1Textures = state->mEtc1Textures;
                    s32 v15 = v14 != 0xC ? 0 : 1;
                    etc1Textures4 = v15 != 0 ? etc1Textures | 1 : etc1Textures & ~1;
                } else if (target2 == cH3dAnimTarget_Texture1) {
                    u32* unit1Commands = texture->mUnit1Commands;
                    u8 v17 = texture->mFormat;
                    state->mTexture1CommandNum = texture->mUnit1CommandNum;
                    state->mTexture1Commands = unit1Commands;
                    u8 etc1Textures2 = state->mEtc1Textures;
                    s32 v18 = v17 != 0xC ? 0 : 1;
                    etc1Textures4 = v18 != 0 ? etc1Textures2 | 2 : etc1Textures2 & ~2;
                } else {
                    if (target2 != cH3dAnimTarget_Texture2) goto LCD;
                    u32* unit2Commands = texture->mUnit2Commands;
                    u8 v19 = texture->mFormat;
                    state->mTexture2CommandNum = texture->mUnit2CommandNum;
                    state->mTexture2Commands = unit2Commands;
                    u8 etc1Textures3 = state->mEtc1Textures;
                    s32 v20 = v19 != 0xC ? 0 : 1;
                    etc1Textures4 = v20 != 0 ? etc1Textures3 | 4 : etc1Textures3 & ~4;
                }
                state->mEtc1Textures = etc1Textures4;
            }
        }
    LCD:;
    }
}
