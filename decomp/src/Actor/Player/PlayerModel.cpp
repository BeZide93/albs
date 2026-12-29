#include "Actor/Player/PlayerModelParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerAnimInfo.hpp"
#include "Actor/Player/PlayerAnimResource.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StaticArrays14.hpp"
#include "Types.hpp"

void func_003E6760();
extern u8 data_006DA424[];
extern u8 data_006E5940[];

s32 func_0028C954(sead::IDisposer* a0)
{
    s32 ba0[4];
    s32 b88[23];
    f32 x;
    new (a0) sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap);
    field<s32>(a0, 0x0) = (s32)data_006DA424;
    f32 models = flt((s32)sPlayerObjectMgr->mModelResources->mModels[0]);
    ((AnimRequest*)b88)->mTrackNum = (s32)data_006F5988;
    ((AnimRequest*)b88)->mTrackNumMax = (s32)data_006C57E0;
    ((AnimRequest*)b88)->mTrackBuffer[0].mStartFrame = models;
    ((AnimRequest*)b88)->mTrackBuffer[0].mSpeed = 0.0f;
    ((AnimRequest*)b88)->mTracks = (AnimRequestTrack*)data_006F5988;
    ((AnimRequest*)b88)->mTrackBuffer[0].mAnim = (s32)data_006C57E0;
    ((AnimRequest*)b88)->mTrackBuffer[1].mLoops = 1;
    field<u8>(((AnimRequest*)b88), 0x1D) = 0;
    ((AnimRequest*)b88)->mTrackBuffer[1].mEndFrame = 0.0f;
    ((AnimRequest*)b88)->mTrackBuffer[1].mWeight = 0.0f;
    ((AnimRequest*)b88)->mTrackBuffer[1].mAnim = 0;
    ((AnimRequest*)b88)->mTrackBuffer[1].mSpeed = 0.0f;
    field<s32>(((AnimRequest*)b88), 0x20) = 0;
    ((AnimRequest*)b88)->mTrackBuffer[1].mStartFrame = 0.0f;
    field<u8>(((AnimRequest*)b88), 0x39) = 0xC4;
    (s32&)((AnimRequest*)b88)->mTrackBuffer[0].mEndFrame = 1;
    field<u8>(((AnimRequest*)b88), 0x1C) = 1;
    field<s32>(a0, 0x10) = (s32)createActorModel((ModelCreateArg*)((AnimRequest*)b88));
    field<s32>(a0, 0x14) = 0;
    void* p = operator new(0xA8);
    if (p) new (p) Animator(1, "\203\212\203\223\203\116\202\314\221\314\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* リンクの体のマテリアルアニメ */, 1);
    field<s32>(a0, 0x18) = (s32)p;
    void* p2 = operator new(0xA8);
    if (p2) new (p2) Animator(1, "\203\212\203\223\203\116\202\314\217\342\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* リンクの鞘のマテリアルアニメ */, 1);
    field<s32>(a0, 0x1C) = (s32)p2;
    void* p3 = operator new(0xA8);
    if (p3) new (p3) Animator(1, "\203\212\203\223\203\116\202\314\202\244\202\305\202\355\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* リンクのうでわのマテリアルアニメ */, 1);
    field<s32>(a0, 0x20) = (s32)p3;
    void* p4 = operator new(0xA8);
    void* p5 = p4;
    if (p5) {
        new (p5) Animator(1, "\203\212\203\223\203\116\202\314\203\117\203\215\201\133\203\165\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* リンクのグローブのマテリアルアニメ */, 1);
        p4 = p5;
    }
    field<s32>(a0, 0x24) = (s32)p4;
    void* p6 = operator new(0xA8);
    if (p6) new (p6) Animator(1, "\203\212\203\223\203\116\202\314\203\165\201\133\203\143\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* リンクのブーツのマテリアルアニメ */, 1);
    field<s32>(a0, 0x28) = (s32)p6;
    void* p7 = operator new(0xA8);
    if (p7) new (p7) Animator(1, "\203\212\203\223\203\116\202\314\225\134\217\356\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* リンクの表情のマテリアルアニメ */, 1);
    field<s32>(a0, 0x2C) = (s32)p7;
    void* p8 = operator new(0x18C);
    if (p8) new (p8) ModelTexture();
    field<s32>(a0, 0x30) = (s32)p8;
    field<s32>(a0, 0x34) = (s32)data_006E5940;
    field<s32>(a0, 0x38) = (s32)a0;
    new ((u8*)a0 + 0x3C) PlayerAnim((PlayerModel*)a0, (ActorModel*)field<s32>(a0, 0x10), true);
    new ((u8*)a0 + 0x5C) PlayerAnim((PlayerModel*)a0, (ActorModel*)field<s32>(a0, 0x10), false);
    field<s32>(a0, 0x7C) = -1;
    field<s32>(a0, 0x80) = -1;
    field<s32>(a0, 0x84) = -1;
    field<s32>(a0, 0x88) = -1;
    field<s32>(a0, 0x8C) = -1;
    field<s32>(a0, 0x90) = -1;
    field<s32>(a0, 0x94) = -1;
    field<s32>(a0, 0x98) = -1;
    field<s32>(a0, 0x9C) = -1;
    field<s32>(a0, 0xA0) = -1;
    field<s32>(a0, 0xA4) = -1;
    field<s32>(a0, 0xA8) = -1;
    field<s32>(a0, 0xAC) = 0;
    field<f32>(a0, 0xB0) = 0.0f;
    field<f32>(a0, 0xB4) = 0.0f;
    field<f32>(a0, 0xB8) = 0.0f;
    field<f32>(a0, 0xBC) = 0.0f;
    field<f32>(a0, 0xC0) = 1.0f;
    field<f32>(a0, 0xC4) = 0.0f;
    field<u8>(a0, 0xC8) = 0;
    field<u8>(a0, 0xC9) = 1;
    field<u8>(a0, 0xCA) = 0;
    field<u8>(a0, 0xCB) = 0;
    field<u8>(a0, 0xCC) = 0;
    field<u8>(a0, 0xCD) = 0;
    field<f32>(a0, 0xD0) = 0.0f;
    field<f32>(a0, 0xD4) = 0.0f;
    field<f32>(a0, 0xD8) = 0.0f;
    field<f32>(a0, 0xDC) = 0.0f;
    field<f32>(a0, 0xE0) = 0.0f;
    field<f32>(a0, 0xE4) = 0.0f;
    field<f32>(a0, 0xE8) = 0.0f;
    field<f32>(a0, 0xEC) = 0.0f;
    field<f32>(a0, 0xF0) = 0.0f;
    field<s32>(a0, 0xF8) = -1;
    field<s32>(a0, 0xF4) = 0;
    field<f32>(a0, 0xFC) = 1.0f;
    field<f32>(a0, 0x100) = 1.0f;
    field<f32>(a0, 0x104) = 1.0f;
    __aeabi_vec_ctor_nocookie_nodtor((u8*)a0 + 0x108, (void*)&func_003E6760, 4, 3);
    field<s32>(a0, 0x114) = 0;
    field<s32>(a0, 0x118) = 0;
    field<f32>(a0, 0x11C) = 0.1f;
    field<f32>(a0, 0x120) = 0.6f;
    field<s32>(a0, 0x124) = 0;
    field<s32>(a0, 0x128) = 0;
    field<f32>(a0, 0x12C) = 0.0f;
    field<f32>(a0, 0x130) = 1.0f;
    field<f32>(a0, 0x134) = 0.0f;
    field<f32>(a0, 0x138) = 0.0f;
    field<f32>(a0, 0x13C) = 1.0f;
    field<f32>(a0, 0x140) = 0.0f;
    field<s32>(ba0, 0x0) = 1;
    field<s32>(ba0, 0x4) = 0;
    field<s32>(ba0, 0x8) = 0;
    ((ModelTexture*)field<s32>(a0, 0x30))->create(sPlayerTextureWidth, sPlayerTextureHeight, 2, field<s32>(ba0, 0x0), (sead::Heap*)field<s32>(ba0, 0x4), field<s32>(ba0, 0x8));
    s32 v13 = field<s32>(a0, 0x30);
    field<s32>(v13, 0x16C) = bits(sPlayerTextureCenter.x);
    field<s32>(v13, 0x170) = bits(sPlayerTextureCenter.y);
    field<s32>(v13, 0x174) = bits(sPlayerTextureCenter.z);
    s32 v14 = field<s32>(a0, 0x30);
    if (field<f32>(v14, 0x164) != 1.1f) field<s32>(v14, 0x188) |= 8;
    field<f32>(v14, 0x164) = 1.1f;
    f32 silhouetteModels = flt((s32)sPlayerObjectMgr->mModelResources->mSilhouetteModels[0]);
    ((AnimRequest*)b88)->mTrackNum = (s32)data_006F5988;
    ((AnimRequest*)b88)->mTrackNumMax = (s32)data_006C57E0;
    ((AnimRequest*)b88)->mTrackBuffer[0].mStartFrame = silhouetteModels;
    ((AnimRequest*)b88)->mTrackBuffer[0].mSpeed = 0.0f;
    ((AnimRequest*)b88)->mTrackBuffer[0].mEndFrame = 0.0f;
    ((AnimRequest*)b88)->mTracks = (AnimRequestTrack*)data_006F5988;
    ((AnimRequest*)b88)->mTrackBuffer[0].mAnim = (s32)data_006C57E0;
    ((AnimRequest*)b88)->mTrackBuffer[1].mLoops = 1;
    ((AnimRequest*)b88)->mTrackBuffer[1].mEndFrame = 0.0f;
    ((AnimRequest*)b88)->mTrackBuffer[1].mWeight = 0.0f;
    ((AnimRequest*)b88)->mTrackBuffer[1].mAnim = 0;
    field<u8>(((AnimRequest*)b88), 0x1C) = 1;
    field<s32>(((AnimRequest*)b88), 0x20) = 0;
    ((AnimRequest*)b88)->mTrackBuffer[1].mSpeed = 0.0f;
    ((AnimRequest*)b88)->mTrackBuffer[1].mStartFrame = 0.0f;
    field<u8>(((AnimRequest*)b88), 0x39) = 0xC4;
    field<u8>(((AnimRequest*)b88), 0x1D) = 1;
    ((AnimRequest*)b88)->mTrackBuffer[1].mEndFrame = field<f32>(field<s32>(a0, 0x10), 0x24);
    ActorModel* actorModel = createActorModel((ModelCreateArg*)((AnimRequest*)b88));
    field<s32>(a0, 0x14) = (s32)actorModel;
    actorModel->setPriority(0xA0);
    s32 v18 = field<s32>(a0, 0x14);
    field<s32>(v18, 0x164) |= 0x90000;
    ModelResource* playerAnimResource = getPlayerAnimResource();
    ((Animator*)field<s32>(a0, 0x18))->loadResource(0, "Link_Change", playerAnimResource);
    ((Animator*)field<s32>(a0, 0x18))->createBuffers(-1, -1, NULL);
    ((Animator*)field<s32>(a0, 0x18))->bind(0, (ActorModel*)field<s32>(a0, 0x10));
    new (((AnimRequest*)b88)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(a0, 0x18))->play(((AnimRequest*)b88));
    field<f32>(field<s32>(field<s32>(a0, 0x18), 0x14), 0x10) = 0.0f;
    s32 v27 = field<s32>(field<s32>(a0, 0x18), 0x14);
    if (field<f32>(v27, 0x8) != 0.0f) {
        field<f32>(v27, 0x8) = 0.0f;
        field<u8>(v27, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x18))->update();
    ModelResource* playerAnimResource3 = getPlayerAnimResource();
    ((Animator*)field<s32>(a0, 0x1C))->loadResource(0, "Link_SheathChange", playerAnimResource3);
    ((Animator*)field<s32>(a0, 0x1C))->createBuffers(-1, -1, NULL);
    ((Animator*)field<s32>(a0, 0x1C))->bind(0, (ActorModel*)field<s32>(a0, 0x10));
    new (((AnimRequest*)b88)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(a0, 0x1C))->play(((AnimRequest*)b88));
    field<f32>(field<s32>(field<s32>(a0, 0x1C), 0x14), 0x10) = 0.0f;
    s32 v38 = field<s32>(field<s32>(a0, 0x1C), 0x14);
    if (field<f32>(v38, 0x8) != 0.0f) {
        field<f32>(v38, 0x8) = 0.0f;
        field<u8>(v38, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x1C))->update();
    field<s32>(a0, 0xA4) = ((ActorModel*)field<s32>(a0, 0x10))->findMesh("sheath_mesh");
    ModelResource* playerAnimResource5 = getPlayerAnimResource();
    ((Animator*)field<s32>(a0, 0x20))->loadResource(0, "Link_BraceletChange", playerAnimResource5);
    ((Animator*)field<s32>(a0, 0x20))->createBuffers(-1, -1, NULL);
    ((Animator*)field<s32>(a0, 0x20))->bind(0, (ActorModel*)field<s32>(a0, 0x10));
    new (((AnimRequest*)b88)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(a0, 0x20))->play(((AnimRequest*)b88));
    field<f32>(field<s32>(field<s32>(a0, 0x20), 0x14), 0x10) = 0.0f;
    s32 v50 = field<s32>(field<s32>(a0, 0x20), 0x14);
    if (field<f32>(v50, 0x8) != 0.0f) {
        field<f32>(v50, 0x8) = 0.0f;
        field<u8>(v50, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x20))->update();
    field<s32>(a0, 0xA8) = ((ActorModel*)field<s32>(a0, 0x10))->findMesh("bracelet_mesh");
    ModelResource* playerAnimResource7 = getPlayerAnimResource();
    ((Animator*)field<s32>(a0, 0x24))->loadResource(0, "Link_GloveChange", playerAnimResource7);
    ((Animator*)field<s32>(a0, 0x24))->createBuffers(-1, -1, NULL);
    ((Animator*)field<s32>(a0, 0x24))->bind(0, (ActorModel*)field<s32>(a0, 0x10));
    new (((AnimRequest*)b88)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(a0, 0x24))->play(((AnimRequest*)b88));
    field<f32>(field<s32>(field<s32>(a0, 0x24), 0x14), 0x10) = 0.0f;
    s32 v62 = field<s32>(field<s32>(a0, 0x24), 0x14);
    if (field<f32>(v62, 0x8) != 0.0f) {
        field<f32>(v62, 0x8) = 0.0f;
        field<u8>(v62, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x24))->update();
    ModelResource* playerAnimResource9 = getPlayerAnimResource();
    ((Animator*)field<s32>(a0, 0x28))->loadResource(0, "Link_BootsChange", playerAnimResource9);
    ((Animator*)field<s32>(a0, 0x28))->createBuffers(-1, -1, NULL);
    ((Animator*)field<s32>(a0, 0x28))->bind(0, (ActorModel*)field<s32>(a0, 0x10));
    new (((AnimRequest*)b88)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(a0, 0x28))->play(((AnimRequest*)b88));
    field<f32>(field<s32>(field<s32>(a0, 0x28), 0x14), 0x10) = 0.0f;
    s32 v73 = field<s32>(field<s32>(a0, 0x28), 0x14);
    if (field<f32>(v73, 0x8) != 0.0f) {
        field<f32>(v73, 0x8) = 0.0f;
        field<u8>(v73, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x28))->update();
    ModelResource* playerAnimResource11 = getPlayerAnimResource();
    ((Animator*)field<s32>(a0, 0x2C))->loadResource(0, "Link_FaceChange", playerAnimResource11);
    ((Animator*)field<s32>(a0, 0x2C))->createBuffers(-1, -1, NULL);
    ((Animator*)field<s32>(a0, 0x2C))->bind(0, (ActorModel*)field<s32>(a0, 0x10));
    new (((AnimRequest*)b88)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(a0, 0x2C))->play(((AnimRequest*)b88));
    field<f32>(field<s32>(field<s32>(a0, 0x2C), 0x14), 0x10) = 0.0f;
    s32 v84 = field<s32>(field<s32>(a0, 0x2C), 0x14);
    if (field<f32>(v84, 0x8) != 0.0f) {
        field<f32>(v84, 0x8) = 0.0f;
        field<u8>(v84, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x2C))->update();
    s32 v87 = field<s32>(field<s32>(a0, 0x2C), 0x14);
    if (field<f32>(v87, 0x8) != 0.0f) {
        field<f32>(v87, 0x8) = 0.0f;
        field<u8>(v87, 0x26) = 1;
    }
    ((Animator*)field<s32>(a0, 0x2C))->update();
    field<s32>(a0, 0x7C) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerRootJointName);
    field<s32>(a0, 0x80) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerCenterJointName);
    field<s32>(a0, 0x84) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerChestJointName);
    field<s32>(a0, 0x88) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerHeadJointName);
    field<s32>(a0, 0x8C) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerNeckJointName);
    field<s32>(a0, 0x90) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerLeftHandJointName);
    field<s32>(a0, 0x94) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerRightHandJointName);
    field<s32>(a0, 0x98) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerLeftShoulderJointName);
    field<s32>(a0, 0x9C) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerLeftLegJointName);
    field<s32>(a0, 0xA0) = ((ActorModel*)field<s32>(a0, 0x10))->findJoint(sPlayerRightLegJointName);
    s32 v100 = field<s32>(field<s32>(field<s32>(a0, 0x10), 0x24), 0xC) + (field<s32>(a0, 0x98) << 6);
    field<s32>(v100, 0x0) |= 16;
    s32 v101 = field<s32>(field<s32>(field<s32>(a0, 0x10), 0x24), 0xC) + (field<s32>(a0, 0x88) << 6);
    field<s32>(v101, 0x0) |= 16;
    s32 v102 = field<s32>(field<s32>(field<s32>(a0, 0x10), 0x24), 0xC) + (field<s32>(a0, 0x90) << 6);
    field<s32>(v102, 0x0) |= 16;
    s32 v103 = field<s32>(field<s32>(field<s32>(a0, 0x10), 0x24), 0xC) + (field<s32>(a0, 0x84) << 6);
    field<s32>(v103, 0x0) &= ~16;
    field<s32>(field<s32>(a0, 0x10), 0x16C) = (s32)((u8*)a0 + 0x34);
    ((ActorModel*)field<s32>(a0, 0x10))->updateMatrix();
    field<f32>(field<s32>(a0, 0x10), 0x134) = 1.0f;
    field<f32>(a0, 0x100) = 1.0f;
    field<f32>(a0, 0x104) = 1.0f;
    u32* constantColor = ((ActorModel*)field<s32>(a0, 0x10))->getConstantColor(0, 0);
    field<s32>(a0, 0x108) = *constantColor;
    u32* constantColor3 = ((ActorModel*)field<s32>(a0, 0x10))->getConstantColor(0, 1);
    field<s32>(a0, 0x10C) = *constantColor3;
    u32* constantColor5 = ((ActorModel*)field<s32>(a0, 0x10))->getConstantColor(0, 2);
    field<s32>(a0, 0x110) = *constantColor5;
    return (s32)a0;
}

PlayerModel::~PlayerModel()
{

}

// With the shield, a package or the lantern out, the animation made for it is played instead.
void PlayerAnim::play(PlayerAnimId anim, bool isRestarted, bool isBlended, s32 blendFrames)
{
    PlayerAnimId v5;
    PlayerAnimId chosen = anim;
    PlayerAnimId nextAnim = (PlayerAnimId)mStateMgr->showsShield();
    if (nextAnim == cPlayerAnim_Wait) {
        nextAnim = (PlayerAnimId)mStateMgr->showsPackage();
        if (nextAnim == cPlayerAnim_Wait) {
            nextAnim = (PlayerAnimId)mStateMgr->hasKandelaarOut();
            if (nextAnim == cPlayerAnim_Wait) goto L40;
            if (chosen == cPlayerAnim_Wait) {
                chosen = cPlayerAnim_WaitK;
                goto L46;
            }
            if (chosen == cPlayerAnim_Walk) {
                chosen = cPlayerAnim_WalkK;
                goto L46;
            }
            if (chosen != cPlayerAnim_Dash) goto L40;
            chosen = cPlayerAnim_DashK;
            goto L46;
        }
    }
    v5 = chosen;
    if (v5 == cPlayerAnim_CutRFtoKeep) {
        chosen = cPlayerAnim_CutRFStoKeep;
        goto L46;
    }
    if (v5 >= cPlayerAnim_CutRFtoKeep) {
        if (chosen == cPlayerAnim_KeepWait) {
            chosen = cPlayerAnim_KeepWaitS;
            goto L46;
        }
        if (chosen == cPlayerAnim_Compete) {
            chosen = cPlayerAnim_CompeteS;
            goto L46;
        }
        if (chosen == cPlayerAnim_CutTurn) {
            chosen = cPlayerAnim_CutTurnL;
            goto L46;
        }
        if (chosen == cPlayerAnim_CutTurnB) {
            chosen = cPlayerAnim_CutTurnB2;
            goto L46;
        }
    } else {
        PlayerAnimId plain = chosen;
        if (plain == cPlayerAnim_Walk) {
            chosen = cPlayerAnim_WalkS;
            goto L46;
        }
        if (plain >= cPlayerAnim_Walk) {
            if (chosen == cPlayerAnim_Dash) {
                chosen = cPlayerAnim_DashS;
                goto L46;
            }
            if (chosen == cPlayerAnim_CutRF) {
                chosen = cPlayerAnim_CutRFS;
                goto L46;
            }
        } else {
            if (chosen == cPlayerAnim_Wait) {
                chosen = cPlayerAnim_WaitS;
                goto L46;
            }
            if (chosen == cPlayerAnim_WalkSlow) {
                chosen = cPlayerAnim_WalkSlowS;
                goto L46;
            }
        }
    }
L40:;
    if (chosen == (PlayerAnimId)-2) return;
    if (chosen == (PlayerAnimId)-1) {
        nextAnim = (PlayerAnimId)-1;
        mNextAnim = nextAnim;
        return;
    }
L46:;
    s32 anim2 = mAnim;
    if (anim2 == chosen) {
        anim2 = sPlayerAnimInfos[chosen].mLoops;
        if (anim2 != 0) {
            nextAnim = mNextAnim;
            if (nextAnim == (PlayerAnimId)-2) return;
            nextAnim = cPlayerAnim_Wait;
            mNextAnim = (PlayerAnimId)-2;
            mIsRestarted = nextAnim;
            mIsBlended = nextAnim;
            return;
        }
    }
    mNextAnim = chosen;
    mBlendFrames = blendFrames;
    mIsRestarted = isRestarted;
    mIsBlended = isBlended;
    return;
}

void PlayerAnim::setFrame(f32 frame, f32 speed)
{
    Animator* animator = mAnimator;
    s32 i = 0;
    if (animator->mTrackNum > 0) {
        do {
            AnimTrack* tracks = animator->mTracks;
            if ((u32)animator->mTrackNum > (u32)i) tracks = &tracks[i];
            f32* p = &tracks->mFrame;
            if (!(speed >= 0.0f) && frame == 0.0f) {
                f32 p2 = p[3];
                p[1] = p2;
                *p = p2;
            } else {
                p[1] = frame;
                *p = frame;
            }
            i++;
            p[2] = speed;
            p[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        } while (animator->mTrackNum > i);
    }
}

void PlayerAnim::setSpeed(f32 speed)
{
    mAnimator->mTracks->mSpeed = speed;
}

void PlayerAnim::resetBlend()
{
    f32* p = &mAnimator->mPrevWeight;
    *p = 0.0f;
    p[1] = 1.0f;
    mIsBlended = false;
}

PlayerAnim::PlayerAnim(PlayerModel* owner, ActorModel* model, bool isUpperBody)
{
    AnimRequest request;
    mIsUpperBody = isUpperBody;
    mModel = model;
    mStateMgr = NULL;
    mIsRestarted = false;
    mIsBlended = false;
    mBlendFrames = 0;
    mAnimator = new Animator(0xB0, isUpperBody ? "\217\343\224\274\220\147\202\314\203\101\203\152\203\201" /* 上半身のアニメ */ : "\211\272\224\274\220\147\202\314\203\101\203\152\203\201" /* 下半身のアニメ */, 1);
    mNextAnim = (PlayerAnimId)-2;
    mAnim = cPlayerAnim_Wait;
    mWallFrames = 0;
    mEventPlayer = NULL;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    for (s32 i = 0; i < 0xB0; i++) {
        mAnimator->setResource(i, modelResources->mAnims[(s16)i]);
    }
    mAnimator->createBuffers(32, 128, NULL);
    if (!isUpperBody) {
        mModel->excludeBones(mAnimator, sPlayerUpperBodyJointName);
    } else {
        mModel->excludeBones(mAnimator, sPlayerLowerBodyJointName);
        for (s32 j = 0; j < 2; j++) {
            s32 joint = (u16)mModel->findJoint(sPlayerRootJointNames[j]);
            s32* p2 = &mAnimator->mExcludedBoneNum;
            s32 p22 = *p2;
            if (p22 < p2[1]) {
                s32 p23 = p2[2];
                *p2 = p22 + 1;
                field<u16>(p23, p22 * 2) = joint;
            }
        }
    }
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mTrackNum = 0;
    request.mKeepsPrevMoving = false;
    PlayerAnimId anim = mAnim;
    f32 x21 = 0.0f;
    PlayerAnimInfo* playerAnimInfo = &sPlayerAnimInfos[anim];
    f32 x22 = -1.0f;
    f32 startFrame = playerAnimInfo->mStartFrame;
    f32 speed = playerAnimInfo->mSpeed;
    bool isBlended = mIsBlended;
    if (x21 <= startFrame) x21 = startFrame;
    f32 endFrame = playerAnimInfo->mEndFrame;
    bool loops = playerAnimInfo->mLoops;
    request.mTrackBuffer[0].mAnim = anim;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = x21;
    request.mTrackBuffer[0].mSpeed = speed;
    if (endFrame >= 0.0f) x22 = endFrame;
    request.mTrackBuffer[0].mEndFrame = x22;
    request.mTrackBuffer[0].mWeight = 1.0f;
    field<s32>(&request, 0x20) = ((s32)request.mTrackBuffer | 0xFF) & ~0xFF | loops;
    if (!isBlended) request.mBlendFrames = 0;
    mAnimator->play(&request);
    mAnimator->apply(mModel, 0);
}
