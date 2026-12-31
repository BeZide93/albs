#include "Actor/Object/MassGrassUnit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Map/MassGrassBurnKind.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassBase.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "Actor/Object/MassGrassBreakKind.hpp"
#include "Actor/Object/MassGrassState.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/S_0069E748.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/ConstantColor.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/PackedColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 func_004CEAF0(void*);
extern f32 data_0069E71C;
extern f32 data_0069E720;
extern s32 data_0069E724;
extern f32 data_0069E728;
extern s32 data_0069E72C;
extern f32 data_0069E730;
extern f32 data_0069E734;
extern f32 data_0069E738;
extern MassGrassBurnKind sMassGrassBurnKinds[4];
extern S_0069E748* data_0069E748;
extern s32 sGrassEnemyKinds[3];
extern s32 sGrassEnemyRates[3];

void MassGrassBase::onUnitBreak(s32 index)
{

}

void MassGrassBase::dropContents(s32 index)
{
    s32 finder[6];
    if ((u32)mBlocks.mPtrNum > (u32)index) {
        MassBlock* block = mBlocks.unsafeAt(index);
        if (block) {
            if (block->mArgs[3] != 1) {
                spawnEnemyOrItem(block, ((u32)mUnits.mSize > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer)->mHidesNoEnemy);
                return;
            }
            s32 cActorId_ObjKinSta2 = cActorId_ObjKinSta;
            field<s32>(finder, 0x0) = (s32)data_006E8A20;
            field<s32>(finder, 0x4) = cActorId_ObjKinSta2;
            copy<3>((void*)((s32)finder + 8), &block->mPosition);
            field<f32>(finder, 0x14) = 0.5f;
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** end = sActorMgr2->mTable.mEnd;
            ActorBase** found = sActorMgr2->mTable.findNextIf(finder, sActorMgr2->mTable.mActors);
            if (found != end) {
                ActorBase* kinSta = *found;
                if (kinSta) ((ObjKinSta*)kinSta)->startBound();
            }
        }
    }
}

void MassGrassBase::spawnEnemyOrItem(MassBlock* block, bool hidesNoEnemy)
{
    s32 itemPosition[4];
    ActorProfile* actorProfile;
    s32 spawnKind;
    ActorProfile* actorProfile2;
    f32 x;
    if (!hidesNoEnemy) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
            field<s32>(itemPosition, 0xC) = (s32)&mSpawnedEnemyNum;
            if (mSpawnedEnemyNum < 5) {
                EventMgr* sEventMgr2 = sEventMgr;
                if (sEventMgr2 && sEventMgr2->isFlagOn(0x136) && (s32)sPadMgr->mRandom.getU32(0x64) < 2) {
                    s32 fallbackKind = -1;
                    u32 roll = sPadMgr->mRandom.getU32(0x64);
                    s32 rateSum = 0;
                    s32 actorId = getActorId();
                    if (actorId == cActorId_MassLawnLight || actorId == cActorId_MassGrass) {
                        s32 i = 0;
                        for (;;) {
                            rateSum += sGrassEnemyRates[i];
                            if (rateSum > 0x64) rateSum = 0x64;
                            if (rateSum <= (s32)roll) {
                                if (fallbackKind == -1 || sPadMgr->mRandom.getU32(0x64) > 0x32) {
                                    s32 kind = sGrassEnemyKinds[i];
                                    if (kind == 0) {
                                        actorProfile = ActorProfile::get(cActorId_EnemySoldierGreen);
                                    } else if (kind == 3) {
                                        actorProfile = ActorProfile::get(cActorId_EnemySoldierGreenSpear);
                                    } else {
                                        if (kind != 5) goto L88;
                                        actorProfile = ActorProfile::get(cActorId_EnemyShooterArrow);
                                    }
                                    if (actorProfile && actorProfile->mModelResources[0]) fallbackKind = sGrassEnemyKinds[i];
                                }
                            } else {
                                s32 chosenKind = sGrassEnemyKinds[i];
                                if (chosenKind == 0) {
                                    actorProfile2 = ActorProfile::get(cActorId_EnemySoldierGreen);
                                } else if (chosenKind == 3) {
                                    actorProfile2 = ActorProfile::get(cActorId_EnemySoldierGreenSpear);
                                } else {
                                    if (chosenKind != 5) goto L88;
                                    actorProfile2 = ActorProfile::get(cActorId_EnemyShooterArrow);
                                }
                                if (actorProfile2 && actorProfile2->mModelResources[0]) {
                                    spawnKind = sGrassEnemyKinds[i];
                                    if (spawnKind == -1) break;
                                    goto L5A;
                                }
                            }
                        L88:;
                            i++;
                            if (i < 3) continue;
                            break;
                        L5A:;
                            field<u8>(field<s32>(itemPosition, 0xC), 0x0) = mSpawnedEnemyNum + 1;
                            spawnGrassEnemy(&block->mPosition, spawnKind);
                            return;
                        }
                        if (fallbackKind != -1) {
                            spawnKind = fallbackKind;
                            goto L5A;
                        }
                    }
                }
            }
        }
    }
    s32 dropKind = 0x11;
    if (block->mArgs[2] == 1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MassGrass && actorId2 != cActorId_MassLawnLight) {
            if (actorId2 == cActorId_MassGrassDark || actorId2 == cActorId_MassLawnDark) dropKind = 0x18;
        } else {
            dropKind = 0x17;
        }
    }
    s32 y = bits(block->mPosition.y);
    s32 z = bits(block->mPosition.z);
    field<s32>(itemPosition, 0x0) = bits(block->mPosition.x);
    field<s32>(itemPosition, 0x4) = y;
    field<s32>(itemPosition, 0x8) = z;
    field<f32>(itemPosition, 0x4) = flt(y) + 0.5f;
    dropItem((sead::Vector3f*)itemPosition, block->mAngleY, dropKind);
}

bool MassGrassUnit::onArrowContact(ContactInfo* contact)
{
    s32 otherId = contact->mOtherId;
    if (otherId != 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            Actor* actor = sActorMgr2->mTable.findById(otherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_ObjArrow) mHitInfo->add(NULL, contact);
            }
        }
    }
    return true;
}

// Somebody who stands on the grass cuts it.
void MassGrassUnit::onTouch(s32* actorId, bool isTouching)
{
    Actor* actor;
    Actor* enemy;
    if (!isTouching) return;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 playerId = sPlayerMgr2->getPlayerId();
        if (*actorId == playerId) {
            if (sPlayerMgr2->isPreparingWallOut()) goto L79;
            f32 playerHeight = sPlayerMgr2->mPlayerPosition->y - (mBody->mShape->mPosition.y + 0.5f);
            if (!(playerHeight > 0.0f)) playerHeight = -playerHeight;
            if (playerHeight >= 0.1f) return;
            goto L79;
        }
    }
    actor = sActorMgr->mTable.findById(*actorId);
    if (!actor) return;
    enemy = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyBase::getRuntimeTypeInfoStatic());
    if (enemy) enemy = actor;
    if (!enemy) {
        s32 actorId2 = actor->getActorId();
        if (actorId2 != cActorId_MojPushPullStatue) return;
        CollisionBody* body = mBody;
        Actor* statue = sead::DynamicCast<Actor>(actor);
        f32 statueHeight = statue->mPosition.y - (body->mShape->mPosition.y + 0.5f);
        if (!(statueHeight > 0.0f)) statueHeight = -statueHeight;
        if (statueHeight >= 0.1f) return;
    } else {
        f32 enemyHeight = enemy->mPosition.y - (mBody->mShape->mPosition.y + 0.5f);
        if (!(enemyHeight > 0.0f)) enemyHeight = -enemyHeight;
        if (enemyHeight >= 0.1f) return;
    }
L79:;
    mState = cMassGrassState_CutWait;
}

bool MassGrassUnit::onActorContact(ContactInfo* contact)
{
    if (contact->mOtherAttr->mLayer == 2) {
        mHitInfo->add(NULL, contact);
        mIsActorTouching = true;
    }
    return true;
}

bool MassGrassUnit::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Bomb) mIsBombed = true;
    return false;
}

MassGrassUnit::MassGrassUnit()
{
    mState = cMassGrassState_Idle;
    unk4 = 0;
    mModel = NULL;
    mHoleModel = NULL;
    mColorHook = NULL;
    mTextureHook = NULL;
    mFrozenTextureHook = NULL;
    mShape = NULL;
    mHitInfo = NULL;
    mBody = NULL;
    f32 x = data_0069E71C;
    f32 x2 = data_0069E720;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x;
    (f32&)mHitDelegate.mFunction[1] = x2;
    s32 v = data_0069E724;
    f32 x3 = data_0069E728;
    mActorDelegate.mOwner = this;
    mActorDelegate.mFunction[0] = v;
    (f32&)mActorDelegate.mFunction[1] = x3;
    s32 v2 = data_0069E72C;
    f32 x4 = data_0069E730;
    mArrowDelegate.mOwner = this;
    mArrowDelegate.mFunction[0] = v2;
    (f32&)mArrowDelegate.mFunction[1] = x4;
    f32 x5 = data_0069E734;
    f32 x6 = data_0069E738;
    mTouchDelegate.mOwner = this;
    (f32&)mTouchDelegate.mFunction[0] = x5;
    (f32&)mTouchDelegate.mFunction[1] = x6;
    mSwordCheck.mPushFrames = 0;
    mSwordCheck.mIsHit = false;
    mTiltDirection = 0;
    mTwistAngle = 0;
    mTiltAngle = 0;
    mTargetTwist = 0;
    mTargetTilt = 0;
    mTiltSpeed = 0;
    mWaitFrames = 0;
    mVariation = 0;
    mFreezeFrames = 0;
    mFreezeFramesMax = 0;
    mFreezeStep = 1.0f;
    mOriginalColor = -1;
    mOriginalColor2 = -1;
    mIsSwaying = false;
    mHidesNoEnemy = false;
    mIsActorTouching = false;
    mIsBombed = false;
}

void MassGrassBase::calc()
{
    sead::Vector3f toPlayer2;
    s32 soundHandle[24];
    sead::Vector3f toPlayer;
    sead::Matrix34f twistMatrix;
    s32 tiltDirectionToActor;
    s32 hitMask;
    s32 breakKind;
    s32 hitMask2;
    f32 z;
    s32 tiltDirectionToPlayer;
    s32 breakKind2;
    s32 v69;
    s32 tiltDirectionToPlayer2;
    f32 x;
    f32 squaredSpeed;
    f32 y;
    MassGrassUnit* massGrassUnit5;
    ActorModel* model2;
    s32 v;
    s32 actorId;
    s32* p3;
    s32 i = 0;
    s32 size = mUnits.mSize;
    MassGrassUnit* buffer = mUnits.mBuffer;
    bool v2 = sPlayerMgr->isCutting();
    if (!v2) unk61C = -1.0f;
    s32 j = -1;
    if (i != size) {
        for (;;) {
            s32 v4 = i * 0x41;
            j++;
            ActorModel* actorModel = (ActorModel*)field<s32>(buffer, v4 * 4 + 0x8);
            if (!actorModel || (u32)mBlocks.mPtrNum <= (u32)j) return;
            MassBlock* block = mBlocks.unsafeAt(j);
            if (!block) return;
            u8 state = field<u8>(buffer, v4 * 4);
            if (state == 1) {
                if (field<u16>(buffer, v4 * 4 + 0xE8) != 0) {
                    s32 v6 = (s32)((u8*)buffer + v4 * 4);
                    field<u16>(v6, 0xE8)--;
                    if (buffer[i].mWaitFrames != 0) goto L4E0;
                }
                sPlayerMgr->startSwordCompete();
                breakUnit(j, cMassGrassBreakKind_Cut);
            } else if (state == 2) {
                s32 v11 = (s32)((u8*)buffer + v4 * 4);
                u16 burnFrames = field<u16>(v11, 0xE8);
                s32 nextBurnFrames = (u16)(burnFrames + 1);
                field<u16>(v11, 0xE8) = nextBurnFrames;
                if (burnFrames <= 0x3C) {
                    s32 easing = ((s32*)&data_0069E748)[mBurnColorKind * 2];
                    f32 rate = vcall<f32>(easing, 0x0, (f32)(u32)nextBurnFrames * 0.016666668f);
                    ConstantColorHook* colorHook = buffer[i].mColorHook;
                    PackedColor* burnColor = sMassGrassBurnKinds[mBurnColorKind].mColor;
                    u8 r = colorHook->mColors[2].mColor.r;
                    colorHook->mColors[2].mColor.r = toInt((f32)r + (f32)(burnColor->r - r) * rate);
                    u8 g = colorHook->mColors[2].mColor.g;
                    colorHook->mColors[2].mColor.g = toInt((f32)g + (f32)(burnColor->g - g) * rate);
                    u8 b = colorHook->mColors[2].mColor.b;
                    colorHook->mColors[2].mColor.b = toInt((f32)b + (f32)(burnColor->b - b) * rate);
                    u8 a = colorHook->mColors[2].mColor.a;
                    colorHook->mColors[2].mColor.a = toInt((f32)a + (f32)(burnColor->a - a) * rate);
                } else {
                    buffer[i].mState = cMassGrassState_Gone;
                }
                MassGrassUnit* massGrassUnit = &buffer[i];
                ActorModel* model = massGrassUnit->mModel;
                model->setPriority((u8)(massGrassUnit->mVariation + 0x26));
            } else if (state == 3) {
                ((HitInfo*)field<s32>(buffer, v4 * 4 + 0x84))->reset();
                s32 v20 = i * 0x41;
                s32 v21 = (s32)((u8*)buffer + v20 * 4);
                if ((field<s32>(field<s32>(v21, 0x8), 0x164) & 0x20000) == 0) {
                    StageMgr* sStageMgr2 = sStageMgr;
                    CollisionShape* collisionShape = (CollisionShape*)field<s32>(buffer, v20 * 4 + 0x1C);
                    if (sStageMgr2) {
                        Course course = sStageMgr2->mLocation.mCourse;
                        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
                            hitMask = 0x1F08;
                            goto LB4;
                        }
                    }
                    hitMask = 0x1F00;
                LB4:;
                    ((SwordCutCheck*)(v21 + 0xCC))->update(&block->mPosition);
                    checkHitInRoom(collisionShape, (ContactDelegate*)&buffer[i].mHitDelegate, hitMask, NULL, NULL);
                    HitKind kind = buffer[i].mHitInfo->mKind;
                    switch (kind) {
                    case cHitKind_Fire: case cHitKind_Rod: case cHitKind_Sword: case cHitKind_SwordBeam: case cHitKind_Hammer: case cHitKind_Boomerang: case cHitKind_Lantern: case cHitKind_Bomb:
                        breakKind = 3;
                        buffer[i].mHidesNoEnemy = true;
                        if (kind == cHitKind_Rod) {
                            if (buffer[i].mHitInfo->mElement != 1) break;
                        } else if (kind != cHitKind_Fire && kind != cHitKind_Bomb && kind != cHitKind_Lantern) {
                            goto LEC;
                        }
                        breakKind = 2;
                    LEC:;
                        breakUnit(j, (MassGrassBreakKind)(u8)breakKind);
                        break;
                    case cHitKind_Object: case cHitKind_Ice: case cHitKind_Shield: case cHitKind_Arrow: case cHitKind_HookShot: case cHitKind_Tornado: case cHitKind_ShockWave: case cHitKind_Net: default:
                        break;
                    }
                }
                MassGrassUnit* massGrassUnit2 = &buffer[i];
                s32 freezeFrames = massGrassUnit2->mFreezeFrames;
                if ((u32)freezeFrames < (u32)massGrassUnit2->mFreezeFramesMax) {
                    massGrassUnit2->mFreezeFrames = freezeFrames + 1;
                } else {
                    massGrassUnit2->mHidesNoEnemy = true;
                    breakUnit(j, cMassGrassBreakKind_BreakIce);
                }
            } else if (state == 4) {
                breakUnit(j, cMassGrassBreakKind_Lift);
            } else if (state == 0) {
                if (field<u16>(buffer, v4 * 4 + 0xE8) != 0) {
                    s32 v34 = (s32)((u8*)buffer + v4 * 4);
                    field<u16>(v34, 0xE8)--;
                }
                buffer[i].mHitInfo->reset();
                s32 v36 = i * 0x41;
                CollisionShape* collisionShape2 = (CollisionShape*)field<s32>(buffer, v36 * 4 + 0x1C);
                s32 v37 = (s32)((u8*)buffer + v36 * 4);
                if ((field<s32>(field<s32>(v37, 0x8), 0x164) & 0x20000) == 0) {
                    StageMgr* sStageMgr3 = sStageMgr;
                    if (sStageMgr3) {
                        Course course2 = sStageMgr3->mLocation.mCourse;
                        if (course2 == cCourse_CrossBattle || course2 == cCourse_TestCrossBattle) {
                            hitMask2 = 0x1F08;
                            goto L131;
                        }
                    }
                    hitMask2 = 0x1F00;
                L131:;
                    s32 hitMask3 = hitMask2;
                    ((SwordCutCheck*)(v37 + 0xCC))->update(&block->mPosition);
                    s32 v42 = i * 0x41;
                    if (!mIsLawn) {
                        s32 v43 = (s32)((u8*)buffer + v42 * 4);
                        checkHitInRoom(collisionShape2, (ContactDelegate*)(v43 + 0x8C), hitMask3, (ContactDelegate*)(v43 + 0xAC), NULL);
                    } else {
                        checkHitInRoom(collisionShape2, (ContactDelegate*)((u8*)buffer + v42 * 4 + 0x8C), hitMask3, NULL, NULL);
                    }
                    MassGrassUnit* massGrassUnit3 = &buffer[i];
                    HitInfo* hitInfo3 = massGrassUnit3->mHitInfo;
                    HitKind v48 = hitInfo3->mKind;
                    bool wasCut = massGrassUnit3->mSwordCheck.isCut(v48, (u32)hitInfo3->mSwordBits >> 0x1C, &block->mPosition, !mIsLawn ? 1 : 0);
                    if (wasCut) break;
                    MassGrassUnit* massGrassUnit4 = &buffer[i];
                    if (massGrassUnit4->mSwordCheck.mPushFrames != 0) {
                        massGrassUnit4->mIsSwaying = true;
                        buffer[i].mTiltSpeed = (s32)(s32)0xF1C71C72;
                        toPlayer.x = 0.0f;
                        toPlayer.y = 0.0f;
                        toPlayer.z = 0.0f;
                        toPlayer.setSub(*Actor::getPlayerPosition(), block->mPosition);
                        s32* tiltDirection = &buffer[i].mTiltDirection;
                        z = toPlayer.z;
                        f32 x57 = toPlayer.x;
                        if (z == 0.0f && x57 == 0.0f) {
                            tiltDirectionToPlayer = 0;
                        } else if (!(z >= 0.0f)) {
                            if (!(x57 >= 0.0f)) {
                                if (!(z <= x57)) {
                                    tiltDirectionToPlayer = (s32)(s32)0xC0000000 - atanTable(z / x57);
                                } else {
                                    tiltDirectionToPlayer = atanTable(x57 / z) + (s32)(s32)0x80000000;
                                }
                            } else if (!(-z >= x57)) {
                                tiltDirectionToPlayer = atanTable(-z / x57) + 0x40000000;
                            } else {
                                tiltDirectionToPlayer = (s32)(s32)0x80000000 - atanTable(x57 / -z);
                            }
                        } else if (!(x57 >= 0.0f)) {
                            if (!(z >= -x57)) {
                                tiltDirectionToPlayer = atanTable(z / -x57) + (s32)(s32)0xC0000000;
                            } else {
                                tiltDirectionToPlayer = -atanTable(-x57 / z);
                            }
                        } else if (!(z >= x57)) {
                            tiltDirectionToPlayer = 0x40000000 - atanTable(z / x57);
                        } else {
                            tiltDirectionToPlayer = atanTable(x57 / z);
                        }
                        *tiltDirection = tiltDirectionToPlayer;
                    }
                    switch (v48) {
                    case cHitKind_Fire: case cHitKind_Rod: case cHitKind_SwordBeam: case cHitKind_Boomerang: case cHitKind_Lantern: case cHitKind_Bomb:
                        breakKind2 = 0;
                        if (v48 == cHitKind_Boomerang) {
                            buffer[i].mHidesNoEnemy = true;
                        } else {
                            if (v48 == cHitKind_Rod) {
                                if (buffer[i].mHitInfo->mElement != 1) break;
                            } else if (v48 != cHitKind_Fire && v48 != cHitKind_Bomb && v48 != cHitKind_Lantern) {
                                goto L1FD;
                            }
                            breakKind2 = 2;
                        }
                    L1FD:;
                        breakUnit(j, (MassGrassBreakKind)(u8)breakKind2);
                        break;
                    case cHitKind_Ice:
                        massGrassUnit5 = (u32)mUnits.mSize > (u32)j ? &mUnits.mBuffer[j] : mUnits.mBuffer;
                        attachMaterialHook(massGrassUnit5->mModel, 1, (MaterialHook*)massGrassUnit5->mColorHook);
                        model2 = massGrassUnit5->mModel;
                        model2->setPriority((u8)(massGrassUnit5->mVariation + 0x28));
                        actorId = getActorId();
                        if (actorId != cActorId_MassLawnLight) {
                            s32 actorId2 = getActorId();
                            if (actorId2 != cActorId_MassLawnDark) {
                                u8* iceColor0 = getIceColor0(actorId2);
                                s32 color0 = (((iceColor0[3] | j & ~0xFF) & ~0xFF00 | iceColor0[2] << 8 & 0xFF00) & ~0xFF0000 | iceColor0[1] << 16 & 0xFF0000) & 0xFFFFFF | *iceColor0 << 0x18;
                                ConstantColorHook* colorHook2 = massGrassUnit5->mColorHook;
                                colorHook2->mColors[0].mIsUsed = true;
                                field<s32>(colorHook2, 0x39) = color0;
                                u8* iceColor = getIceColor((s32)colorHook2);
                                s32 color1 = (((iceColor[3] | j & ~0xFF) & ~0xFF00 | iceColor[2] << 8 & 0xFF00) & ~0xFF0000 | iceColor[1] << 16 & 0xFF0000) & 0xFFFFFF | *iceColor << 0x18;
                                ConstantColor* constantColor = &massGrassUnit5->mColorHook->mColors[1];
                                constantColor->mIsUsed = true;
                                field<s32>(constantColor, 0x0) = color1;
                            } else {
                                ConstantColor* constantColor2 = &massGrassUnit5->mColorHook->mColors[1];
                                constantColor2->mIsUsed = true;
                                field<s32>(constantColor2, 0x0) = (((u32)v >> 16 << 16 | 0x7F | 0xBF00 & 0xFF00) & ~0xFF0000 | 0xFF0000 & 0xFF0000) & 0xFFFFFF | 0;
                            }
                        } else {
                            ConstantColor* constantColor3 = &massGrassUnit5->mColorHook->mColors[1];
                            constantColor3->mIsUsed = true;
                            field<s32>(constantColor3, 0x0) = (((u32)v >> 16 << 16 | 0xA5 | 0xBF00 & 0xFF00) & ~0xFF0000 | 0xFF0000 & 0xFF0000) & 0xFFFFFF | 0;
                        }
                        p3 = &buffer[i].mFreezeFrames;
                        p3[1] = 0x78;
                        (f32&)p3[2] = 0.008333334f;
                        *p3 = 0;
                        buffer[i].mState = cMassGrassState_Frozen;
                        break;
                    case cHitKind_Arrow: case cHitKind_Hammer: case cHitKind_HookShot: case cHitKind_Tornado: case cHitKind_ShockWave: case cHitKind_Body:
                        v69 = i * 0x41;
                        if (field<u8>(buffer, v69 * 4 + 0x103) == 0) {
                            if (v48 == cHitKind_Hammer && !mIsLawn) {
                                breakUnit(j, cMassGrassBreakKind_Break);
                            } else {
                                s32 unit = (s32)((u8*)buffer + v69 * 4);
                                s32 tiltAngle = field<s32>(unit, 0xE4);
                                if (tiltAngle < 0x16C16C1 && (0x16C16C1 >> 0x19) + (s32)(s32)0xFE93E93F < tiltAngle) {
                                    if (v48 == cHitKind_Body) {
                                        if (field<u16>(unit, 0xE8) != 0) break;
                                        sead::Vector3f* playerVelocity = sPlayerMgr->mPlayerVelocity;
                                        if (playerVelocity->x == 0.0f && playerVelocity->y == 0.0f && playerVelocity->z == 0.0f) break;
                                    }
                                    field<u16>(unit, 0xE8) = mIsLawn ? 0 : 0x14;
                                    field<u8>(buffer, v69 * 4 + 0x100) = 1;
                                    buffer[i].mTiltSpeed = (s32)(v48 == cHitKind_HookShot ? (void*)(s32)0xE71C71C8 : (void*)(s32)0xF3333334);
                                    (f32&)((SoundHandle*)soundHandle)->mSndObj = 0.0f;
                                    (f32&)((SoundHandle*)soundHandle)->mStartInfo.mEnableFlags = 0.0f;
                                    field<f32>(((SoundHandle*)soundHandle), 0x18) = 0.0f;
                                    ((sead::Vector3f*)&((SoundHandle*)soundHandle)->mSndObj)->setSub(*Actor::getPlayerPosition(), block->mPosition);
                                    s32* tiltDirection2 = &buffer[i].mTiltDirection;
                                    f32 x98 = field<f32>(((SoundHandle*)soundHandle), 0x18);
                                    f32 sndObj = flt((s32)((SoundHandle*)soundHandle)->mSndObj);
                                    if (x98 == 0.0f && sndObj == 0.0f) {
                                        tiltDirectionToPlayer2 = 0;
                                    } else if (!(x98 >= 0.0f)) {
                                        if (!(sndObj >= 0.0f)) {
                                            if (!(x98 <= sndObj)) {
                                                tiltDirectionToPlayer2 = (s32)(s32)0xC0000000 - atanTable(x98 / sndObj);
                                            } else {
                                                tiltDirectionToPlayer2 = atanTable(sndObj / x98) + (s32)(s32)0x80000000;
                                            }
                                        } else if (!(-x98 >= sndObj)) {
                                            tiltDirectionToPlayer2 = atanTable(-x98 / sndObj) + 0x40000000;
                                        } else {
                                            tiltDirectionToPlayer2 = (s32)(s32)0x80000000 - atanTable(sndObj / -x98);
                                        }
                                    } else if (!(sndObj >= 0.0f)) {
                                        if (!(x98 >= -sndObj)) {
                                            tiltDirectionToPlayer2 = atanTable(x98 / -sndObj) + (s32)(s32)0xC0000000;
                                        } else {
                                            tiltDirectionToPlayer2 = -atanTable(-sndObj / x98);
                                        }
                                    } else if (!(x98 >= sndObj)) {
                                        tiltDirectionToPlayer2 = 0x40000000 - atanTable(x98 / sndObj);
                                    } else {
                                        tiltDirectionToPlayer2 = atanTable(sndObj / x98);
                                    }
                                    *tiltDirection2 = tiltDirectionToPlayer2;
                                }
                                if (!mIsLawn) goto L45E;
                                if (v48 != cHitKind_Body) goto L2F3;
                                f32 touchSpeed = 0.0f;
                                HitInfo* hitInfo4 = buffer[i].mHitInfo;
                                if (hitInfo4->mLayer == 3) {
                                    ActorMgr* sActorMgr2 = sActorMgr;
                                    if (!sActorMgr2) goto L2CB;
                                    Actor* actor = sActorMgr2->mTable.findById(hitInfo4->mAttackerId);
                                    if (!actor) goto L2CB;
                                    f32 x124 = actor->mVelocity.x;
                                    y = actor->mVelocity.y;
                                    f32 z2 = actor->mVelocity.z;
                                    squaredSpeed = x124 * x124 + y * y + z2 * z2;
                                } else {
                                    bool v83 = isPlayerId(&hitInfo4->mAttackerId);
                                    if (!v83) goto L2CB;
                                    sead::Vector3f* playerVelocity2 = sPlayerMgr->mPlayerVelocity;
                                    f32 x126 = playerVelocity2->x;
                                    f32 y2 = playerVelocity2->y;
                                    f32 z3 = playerVelocity2->z;
                                    squaredSpeed = x126 * x126 + y2 * y2 + z3 * z3;
                                }
                                touchSpeed = __builtin_sqrtf(squaredSpeed);
                            L2CB:;
                                if (touchSpeed > 0.0f) {
                                    new (((SoundHandle*)soundHandle)) SoundHandle();
                                    sSoundMgr->playPlayerSE("SE_Lawn_MOVE", ((SoundHandle*)soundHandle));
                                    bool isPlaying = ((SoundHandle*)soundHandle)->isAttached();
                                    if (isPlaying) {
                                        f32 volume = touchSpeed * 18.0f;
                                        if (volume < 0.0f) {
                                            volume = 0.0f;
                                        } else if (volume > 1.0f) {
                                            volume = 1.0f;
                                        }
                                        ((SoundHandle*)soundHandle)->setVolume(0, volume);
                                    }
                                    ((SoundHandle*)soundHandle)->SoundHandle::~SoundHandle();
                                }
                            }
                        } else {
                            breakUnit(j, cMassGrassBreakKind_Burn);
                        }
                        break;
                    case cHitKind_Object: case cHitKind_Shield: case cHitKind_Sword: case cHitKind_Net: case cHitKind_Bomber: default:
                        break;
                    }
                    if (!mIsLawn) goto L45E;
                L2F3:;
                    s32 v94 = (s32)(((s64)0x66666667 * j) >> 32);
                    s32 v95 = -((v94 >> 1) - (v94 >> 0x1F));
                    if (v95 * 5 + j == mCheckPhase) {
                        MassGrassUnit* massGrassUnit6 = &buffer[i];
                        s32 tiltSpeed = massGrassUnit6->mTiltSpeed;
                        if (tiltSpeed < 0x123456 && (0x123456 >> 0x15) + (s32)(s32)0xFFEDCBAA < tiltSpeed) {
                            massGrassUnit6->mHitInfo->reset();
                            s32 v97 = i * 0x41;
                            s32 v98 = (s32)((u8*)buffer + v97 * 4);
                            checkHitInRoom((CollisionShape*)field<s32>(buffer, v97 * 4 + 0x1C), (ContactDelegate*)(v98 + 0x8C), 4, (ContactDelegate*)(v98 + 0x9C), NULL);
                            s32 v101 = i * 0x41;
                            s32 v102 = field<s32>(buffer, v101 * 4 + 0x84);
                            u8 touchLayer = field<u8>(v102, 0x20);
                            if (field<u8>(buffer, v101 * 4 + 0x102) != 0) {
                                if (touchLayer == 2) {
                                    Actor* actor2 = sActorMgr->mTable.findById(field<s32>(v102, 0x4));
                                    if (actor2) {
                                        Actor* actor3 = (Actor*)actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)Actor::getRuntimeTypeInfoStatic());
                                        if (actor3) actor3 = actor2;
                                        if (actor3 && (actor3->mVelocity.x != 0.0f || actor3->mVelocity.z != 0.0f)) {
                                            buffer[i].mIsSwaying = true;
                                            buffer[i].mTiltSpeed = (s32)(s32)0xF3333334;
                                            toPlayer2.x = 0.0f;
                                            toPlayer2.y = 0.0f;
                                            toPlayer2.z = 0.0f;
                                            toPlayer2.setSub(actor3->mPosition, block->mPosition);
                                            s32* tiltDirection3 = &buffer[i].mTiltDirection;
                                            f32 z4 = toPlayer2.z;
                                            f32 x154 = toPlayer2.x;
                                            if (z4 == 0.0f && x154 == 0.0f) {
                                                tiltDirectionToActor = 0;
                                            } else if (!(z4 >= 0.0f)) {
                                                if (!(x154 >= 0.0f)) {
                                                    if (!(z4 <= x154)) {
                                                        tiltDirectionToActor = (s32)(s32)0xC0000000 - atanTable(z4 / x154);
                                                    } else {
                                                        tiltDirectionToActor = atanTable(x154 / z4) + (s32)(s32)0x80000000;
                                                    }
                                                } else if (!(-z4 >= x154)) {
                                                    tiltDirectionToActor = atanTable(-z4 / x154) + 0x40000000;
                                                } else {
                                                    tiltDirectionToActor = (s32)(s32)0x80000000 - atanTable(x154 / -z4);
                                                }
                                            } else if (!(x154 >= 0.0f)) {
                                                if (!(z4 >= -x154)) {
                                                    tiltDirectionToActor = atanTable(z4 / -x154) + (s32)(s32)0xC0000000;
                                                } else {
                                                    tiltDirectionToActor = -atanTable(-x154 / z4);
                                                }
                                            } else if (!(z4 >= x154)) {
                                                tiltDirectionToActor = 0x40000000 - atanTable(z4 / x154);
                                            } else {
                                                tiltDirectionToActor = atanTable(x154 / z4);
                                            }
                                            *tiltDirection3 = tiltDirectionToActor;
                                        }
                                    }
                                }
                                buffer[i].mIsActorTouching = false;
                            }
                        }
                    }
                    s32 checkPhase = mCheckPhase;
                    mCheckPhase = (u32)checkPhase < (u32)mCheckPhaseMax ? checkPhase + 1 : 0;
                }
            L45E:;
                if (buffer[i].mIsSwaying) {
                    MassGrassUnit* massGrassUnit7 = (u32)mUnits.mSize > (u32)j ? &mUnits.mBuffer[j] : mUnits.mBuffer;
                    s32 tiltSpeed2 = massGrassUnit7->mTiltSpeed;
                    if (tiltSpeed2 != 0) {
                        s32 targetTilt = massGrassUnit7->mTargetTilt;
                        s32 nextTiltSpeed = toInt((f32)(toInt((f32)-targetTilt * 0.3f) + tiltSpeed2) * 0.75f);
                        massGrassUnit7->mTiltSpeed = nextTiltSpeed;
                        massGrassUnit7->mTargetTwist = targetTilt + nextTiltSpeed;
                        massGrassUnit7->mTargetTilt = targetTilt + nextTiltSpeed;
                    }
                    s32 isMoving = 0;
                    if (massGrassUnit7->mTiltAngle != massGrassUnit7->mTargetTilt || (u32)absAngle(&massGrassUnit7->mTiltAngle) > 0x2222222) {
                        isMoving = 1;
                        chaseRate(&massGrassUnit7->mTiltAngle, massGrassUnit7->mTargetTilt, 0x16C16C1 >> 2, 0x16C16C1, 0.1f);
                    }
                    if (mCanTwist) {
                        s32 targetTwist = massGrassUnit7->mTargetTwist;
                        if (massGrassUnit7->mTwistAngle != targetTwist) {
                            chaseRate(&massGrassUnit7->mTwistAngle, targetTwist, 0x16C16C1, 0x4444444, 0.001f);
                            goto L4B4;
                        }
                    }
                    if (isMoving == 0) {
                        MassGrassUnit* massGrassUnit8 = &buffer[i];
                        if (massGrassUnit8->mSwordCheck.mPushFrames == 0) massGrassUnit8->mIsSwaying = false;
                    }
                L4B4:;
                    actorModel->mFlags |= 0x40000000;
                    makeMatrixY(&actorModel->mMatrix, buffer[i].mTiltDirection, &block->mPosition);
                    makeRotation((sead::Matrix34f*)((SoundHandle*)soundHandle), buffer[i].mTiltAngle, 0, 0);
                    multiplyMatrix(&actorModel->mMatrix, &actorModel->mMatrix, (sead::Matrix34f*)((SoundHandle*)soundHandle));
                    MassGrassUnit* massGrassUnit9 = &buffer[i];
                    makeRotation(&twistMatrix, 0, massGrassUnit9->mTwistAngle - massGrassUnit9->mTiltDirection + block->mAngleY, 0);
                    multiplyMatrix(&actorModel->mMatrix, &actorModel->mMatrix, &twistMatrix);
                    actorModel->updateMatrix();
                }
            }
        L4E0:;
            i++;
            if (i == size) return;
        }
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && !sPlayerMgr2->isBracingSword()) {
            breakUnit(j, cMassGrassBreakKind_Cut);
            return;
        }
        buffer[i].mState = cMassGrassState_CutWait;
        buffer[i].mWaitFrames = 5;
    }
}

s32 MassGrassBase::breakUnit(s32 index, MassGrassBreakKind kind)
{
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 size = mUnits.mSize;
    s32 isBurnt = kind == cMassGrassBreakKind_Burn ? 1 : 0;
    MassGrassUnit* unit = mUnits.mBuffer;
    s32 v2 = size;
    if ((u32)v2 > (u32)index) size = index * 0x41;
    if ((u32)v2 > (u32)index) unit = (MassGrassUnit*)((u8*)unit + size * 4);
    ActorModel* model = unit->mModel;
    s32 ptrNum = mBlockEvents.mPtrNum;
    MassBlock* block = mBlocks.at(index);
    if (isBurnt == 0) {
        if (block->mArgs[1] == 0) {
            ((EventPlayer*)((u8*)((u32)ptrNum > (u32)index ? mBlockEvents.mPtrs[index] : NULL) + 0x4))->setVariation(0);
        } else {
            ((EventPlayer*)((u8*)((u32)ptrNum > (u32)index ? mBlockEvents.mPtrs[index] : NULL) + 0x4))->setVariation(2);
        }
    } else {
        ((EventPlayer*)((u8*)((u32)ptrNum > (u32)index ? mBlockEvents.mPtrs[index] : NULL) + 0x4))->setVariation(1);
    }
    s32 ptrNum2 = mBlockEvents.mPtrNum;
    if (unit->mState == cMassGrassState_Frozen) {
        void* blockEvent = (u32)ptrNum2 > (u32)index ? mBlockEvents.mPtrs[index] : NULL;
        vcall<void>(blockEvent, 0x40);
        ConstantColorHook* colorHook = unit->mColorHook;
        colorHook->mColors[0].mIsUsed = true;
        field<s32>(colorHook, 0x39) = unit->mOriginalColor;
        ConstantColor* constantColor = &unit->mColorHook->mColors[1];
        constantColor->mIsUsed = true;
        field<s32>(constantColor, 0x0) = unit->mOriginalColor2;
        attachMaterialHook(unit->mModel, 0, (MaterialHook*)unit->mColorHook);
        ActorModel* model2 = unit->mModel;
        model2->setPriority((u8)(unit->mVariation + 0x28));
    } else {
        void* blockEvent2 = (u32)ptrNum2 > (u32)index ? mBlockEvents.mPtrs[index] : NULL;
        vcall<void>(blockEvent2, 0x30);
        attachMaterialHook(unit->mModel, 0, (MaterialHook*)unit->mColorHook);
        ActorModel* model3 = unit->mModel;
        model3->setPriority((u8)(unit->mVariation + (isBurnt << 1) + 0x24));
    }
    unit->mWaitFrames = 0;
    unit->mIsSwaying = false;
    unit->mState = (MassGrassState)(isBurnt != 0 ? 2 : 5);
    onUnitBreak(index);
    model->mFlags |= 0x40000000;
    sead::Matrix34f* matrix34f = &model->mMatrix;
    if (block) matrix34f = (sead::Matrix34f*)((s32 (*)(void*, s32, void*))&makeMatrixY)(matrix34f, 0, &block->mPosition);
    if (model) matrix34f = (sead::Matrix34f*)func_004CEAF0(model);
    if (block) {
        matrix34f = (sead::Matrix34f*)data_006F5988;
        switch (kind) {
        case cMassGrassBreakKind_Break:
            field<s32>(((sead::SafeString*)string), 0x0) = (s32)matrix34f;
            ((sead::SafeString*)string)->mStringTop = "SE_Grass_BREAK";
            return playSEAt((*(sead::SafeString*)string), &block->mPosition, NULL);
        case cMassGrassBreakKind_Cut:
            field<s32>(((sead::SafeString*)string2), 0x0) = (s32)matrix34f;
            ((sead::SafeString*)string2)->mStringTop = "SE_Grass_CUT";
            matrix34f = (sead::Matrix34f*)playSEAt((*(sead::SafeString*)string2), &block->mPosition, NULL);
            break;
        case cMassGrassBreakKind_Burn:
            field<s32>(((sead::SafeString*)string3), 0x0) = (s32)matrix34f;
            ((sead::SafeString*)string3)->mStringTop = "SE_Grass_BURN";
            return playSEAt((*(sead::SafeString*)string3), &block->mPosition, NULL);
        case cMassGrassBreakKind_BreakIce:
            field<s32>(((sead::SafeString*)string4), 0x0) = (s32)matrix34f;
            ((sead::SafeString*)string4)->mStringTop = "SE_Grass_BREAK_ICE";
            return playSEAt((*(sead::SafeString*)string4), &block->mPosition, NULL);
        case cMassGrassBreakKind_Lift:
            field<s32>(((sead::SafeString*)string5), 0x0) = (s32)matrix34f;
            ((sead::SafeString*)string5)->mStringTop = "SE_Grass_LIFT";
            return playSEAt((*(sead::SafeString*)string5), &block->mPosition, NULL);
        default:
            break;
        }
    }
    return (s32)matrix34f;
}

MassGrassBase::MassGrassBase(ActorParam* param)
    : MassBase(param)
{
    unk61C = -1.0f;
    mShapeOffsetY = 0.55f;
    mCheckPhase = 0;
    mCheckPhaseMax = 5;
    unk62C = 1.0f;
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    mRandom.init();
    s32 colorKind = 1;
    mCanTwist = colorKind;
    mIsLawn = false;
    mSpawnedEnemyNum = 0;
    s32 actorId = getActorId();
    if (actorId != cActorId_MassGrass) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MassLawnLight) {
            s32 actorId3 = getActorId();
            colorKind = 2;
            if (actorId3 != cActorId_MassGrassDark) {
                s32 actorId4 = getActorId();
                if (actorId4 != cActorId_MassGrassHole) {
                    s32 actorId5 = getActorId();
                    if (actorId5 != cActorId_MassLawnDark) goto L40;
                    mBurnColorKind = 3;
                    return;
                }
            }
        }
        mBurnColorKind = colorKind;
        return;
    }
L40:;
    mBurnColorKind = 0;
}

void spawnGrassEnemy(sead::Vector3f* position, s32 kind)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(sGrassEnemyActorIds[kind]);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mArgs[1] = -1;
    ((ActorParam*)param)->mArgs[2] = 2;
    ((ActorParam*)param)->mArgs[3] = 1;
    sActorMgr->requestSpawn(((ActorParam*)param));
}
