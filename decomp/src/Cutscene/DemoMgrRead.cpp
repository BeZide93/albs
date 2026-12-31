#include "Cutscene/DemoMgrRead.hpp"

#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/NameTree.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/CompareText.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/StringParse.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006E11AC[];
extern u8 data_006E11B8[];
extern u8 data_006E11C4[];
extern u8 data_006E11D0[];
extern u8 data_006E11DC[];

bool DemoScreenFade::update(sead::Color4f* color)
{
    s32 isFading;
    s32 fadeInEnd = mFadeInEnd;
    s32 frame = mFrame + 1;
    f32 amount = 0.0f;
    mFrame = frame;
    if (frame >= fadeInEnd) {
        s32 fadeOutStart = mFadeOutStart;
        if (frame < fadeOutStart) {
            color->a = cColorElementMax;
        } else {
            s32 fadeOutEnd = mFadeOutEnd;
            if (frame >= fadeOutEnd) {
                color->a = amount;
                isFading = 0;
                return isFading;
            }
            f32 outRate = ((f32)frame - (f32)fadeOutStart) / (f32)(fadeOutEnd - fadeOutStart);
            f32 cColorElementMax2 = cColorElementMax;
            if (!(outRate <= amount)) amount = outRate < 1.0f ? amount + cColorElementMax2 * outRate : cColorElementMax2;
            color->a = cColorElementMax2 - amount;
        }
    } else {
        f32 inRate = (f32)frame / (f32)fadeInEnd;
        f32 cColorElementMax3 = cColorElementMax;
        if (!(inRate <= amount)) amount = inRate < 1.0f ? amount + cColorElementMax3 * inRate : cColorElementMax3;
        color->a = amount;
    }
    isFading = 1;
    return isFading;
}

void DemoMgr::readCamera(DemoScript* script, sead::TokenIterator* token)
{
    s32 prevHeap;
    sead::FixedSafeString<30> name;
    token->getAndForward(&name);
    H3dResource* h3dResource = mResource->mH3dResource;
    const char* nameTop = name.cstr();
    H3dCameraAnimation*** cameraAnims = &h3dResource->mContents->mCameraAnims;
    s32 cameraAnim = (s16)((NameTree*)&cameraAnims[1])->find(nameTop, getStringLength(nameTop));
    if (cameraAnim >= 0) {
        if (script->mFrame == 0) {
            mCameraAnim.startDemoAnimation(cameraAnim);
            return;
        }
        sead::Heap* heap = mHeap;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(16);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 4;
            field<s32>(command, 0x0) = (s32)data_006E11AC;
            field<s32>(command, 0xC) = cameraAnim;
        }
        mCommands.insert(0, command);
        sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    }
}

// A line "Create name, model archive, model, shadow shape, its size": makes one of the cutscene's actors.
static void trimEnd(sead::BufferedSafeString* text)
{
    s32 last = text->calcLength() - 1;
    for (s32 i = last; i >= 0; i--) {
        s8 c = text->buffer()[i];
        if (c > ' ' && c != 0x7F) break;
        text->buffer()[i] = '\0';
    }
}

static void resetActor(DemoActor* actor)
{
    actor->mResource = NULL;
    actor->mModel = NULL;
    actor->mBaseAnimator = NULL;
    actor->mVisibilityAnimator = NULL;
    actor->mMaterialAnimator = NULL;
    actor->mNextBaseAnim = -1;
    actor->mNextBaseAnimBlend = 0;
    actor->mNextMaterialAnim = -1;
    actor->mFrontTilt = 0;
    actor->mCenterNode = -1;
    actor->mBackTilt = 0;
    actor->mIsMaterialPlaying = false;
    actor->mIsVisibilityPlaying = false;
    actor->mIsBasePlaying = false;
    actor->mShadowVolume = NULL;
    actor->mSoundSource = NULL;
    actor->mTransModel = NULL;
    actor->mTransAnimator = NULL;
    actor->mPosition.x = 0.0f;
    actor->mPosition.y = 0.0f;
    actor->mPosition.z = 0.0f;
    copyText_00689894(&actor->mEventPlayerName, "Demo", -1);
    actor->mSoundPrefix.buffer()[0] = '\0';
    actor->mTransAnimMask = 0;
    actor->mTransNode = -1;
    actor->mIsTransPlaying = false;
    actor->mFollowsTransNode = true;
    actor->mFadeStart = 1.0f;
    actor->mFadeEnd = 1.0f;
    actor->mFade = 1.0f;
    actor->mFadeFrameNum = 0;
    actor->mFadeFrame = 0;
    actor->mIsFading = false;
}

void DemoMgr::readCreate(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    sead::FixedSafeString<16> name;
    token->getAndForward(&name);
    if (isEqual(name, "Link")) {
        if (isEqual(script->mActorNames[15], "Link")) return;
        copyText_00689894(&script->mActorNames[15], name, -1);
    } else {
        for (s32 i = 0; i < script->mActorNum; i++) {
            if (isEqual(name, script->mActorNames[safeIndex(i, 16)])) return;
        }
        copyText_00689894(&script->mActorNames[safeIndex(script->mActorNum, 16)], name, -1);
        script->mActorNum++;
    }

    sead::FixedSafeString<64> resourceName;
    token->getAndForward(&resourceName);
    sead::FixedSafeString<24> modelName;
    token->getAndForward(&modelName);
    trimEnd(&modelName);

    bool isLink = isEqual(name, "Link");
    s32 index = script->findActor(name);
    DemoActor* actor = isLink ? &mLink : &mActorBuffer[safeIndex(index, 15)];
    resetActor(actor);
    actor->loadModel(resourceName);
    if (!actor->mResource || !actor->createModel(modelName) || !actor->createTransModel(mResource)) return;

    if (isLink) {
        mActors[15] = actor;
    } else {
        mActors[safeIndex(mActorNum, 16)] = actor;
        mActorNum++;
    }
    if (end->mIndex <= token->mIndex) return;

    sead::FixedSafeString<16> shapeName;
    token->getAndForward(&shapeName);
    if (shapeName.mStringTop[0] == '\0') return;
    s32 shape;
    if (isEqual(shapeName, "Cone")) {
        shape = 0;
    } else if (isEqual(shapeName, "Pyramid")) {
        shape = 1;
    } else if (isEqual(shapeName, "Cube")) {
        shape = 2;
    } else if (isEqual(shapeName, "Cylinder")) {
        shape = 3;
    } else {
        return;
    }

    sead::FixedSafeString<16> value;
    sead::Vector3f size;
    token->getAndForward(&value);
    parseF32(&size.x, value);
    token->getAndForward(&value);
    parseF32(&size.y, value);
    token->getAndForward(&value);
    parseF32(&size.z, value);
    actor->createShadowVolume(shape, &size);
}

void DemoMgr::readFinish(DemoScript* script, sead::TokenIterator* token)
{
    s32 prevHeap;
    sead::FixedSafeString<32> value;
    token->getAndForward(&value);
    parseS32(&mNextCourse, value, -1);
    token->getAndForward(&value);
    parseS32(&mNextStage, value, -1);
    token->getAndForward(&value);
    parseS32(&mNextEntrance, value, -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0xC);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x35;
        field<s32>(command, 0x0) = (s32)data_006E11B8;
    }
    mCommands.insert(0, command);
    sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
}

void DemoMgr::readSetPos(DemoScript* script, sead::TokenIterator* token)
{
    s32 b80[26];
    s32 prevHeap;
    new ((void*)((s32)b80 + 0x44)) sead::BufferedSafeString((char*)((s32)b80 + 0x50), 16);
    field<u8>(field<s32>(b80, 0x48), 0x0) = 0;
    field<s32>(b80, 0x44) = (s32)data_006F5B94;
    token->getAndForward((sead::BufferedSafeString*)((s32)b80 + 0x44));
    s32 actorIndex = script->findActor(*(sead::SafeString*)((s32)b80 + 0x44));
    if (actorIndex >= 0) {
        new (b80) sead::BufferedSafeString((char*)((s32)b80 + 0xC), 32);
        field<u8>(field<s32>(b80, 0x4), 0x0) = 0;
        field<s32>(b80, 0x0) = (s32)data_006F5BF8;
        token->getAndForward((sead::BufferedSafeString*)b80);
        parseF32((f32*)((s32)b80 + 0x34), *(sead::SafeString*)b80);
        token->getAndForward((sead::BufferedSafeString*)b80);
        parseF32((f32*)((s32)b80 + 0x38), *(sead::SafeString*)b80);
        token->getAndForward((sead::BufferedSafeString*)b80);
        parseF32((f32*)((s32)b80 + 0x3C), *(sead::SafeString*)b80);
        sead::Heap* heap = mHeap;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x1C);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x1F;
            field<s32>(command, 0x0) = (s32)data_006E11C4;
            field<s32>(command, 0xC) = actorIndex;
            copy<3>((u8*)command + 0x10, (void*)((s32)b80 + 0x34));
        }
        mCommands.insert(0, command);
        sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    }
}

void DemoMgr::readStopSe(DemoScript* script, sead::TokenIterator* token)
{
    s32 seName[12];
    s32 prevHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        new (seName) sead::BufferedSafeString((char*)((s32)seName + 0xC), 0x22);
        field<u8>(field<s32>(seName, 0x4), 0x0) = 0;
        field<s32>(seName, 0x0) = (s32)data_006F5C20;
        token->getAndForward((sead::BufferedSafeString*)seName);
        const char* seNameTop = ((sead::SafeString*)seName)->cstr();
        s32 length = 0;
        while (seNameTop[length] != 0) {
            length++;
            if (length > 0x40000) break;
        }
        sead::Heap* heap = mHeap;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x3C);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x14;
            field<s32>(command, 0x0) = (s32)data_006E11D0;
            field<s32>(command, 0xC) = actorIndex;
            new ((u8*)command + 0x10) sead::BufferedSafeString((char*)((u8*)command + 0x1C), 32);
            sead::BufferedSafeString* commandSeName = (sead::BufferedSafeString*)((u8*)command + 0x10);
            field<s32>(commandSeName, 0x0) = (s32)data_006F6BB8;
            copyText_00689894(commandSeName, *(sead::SafeString*)seName, -1);
            command = (u8*)commandSeName + -0x10;
            field<s32>(commandSeName, 0x0) = (s32)data_006F5BF8;
        }
        mCommands.insert(0, command);
        sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    }
}

void DemoMgr::readToFlat(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    f32 position[3];
    s32 prevHeap;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    if (paintingIndex >= 0) {
        s32 hasPosition = 0;
        sead::FixedSafeString<32> value;
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
        token->getAndForward(&value);
        if (*value.mStringTop != 0) {
            parseF32((f32*)position, value);
            token->getAndForward(&value);
            if (*value.mStringTop != 0) {
                parseF32(&position[1], value);
                token->getAndForward(&value);
                if (*value.mStringTop != 0) {
                    parseF32(&position[2], value);
                    hasPosition = 1;
                }
            }
        }
        sead::Heap* heap = mHeap;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(32);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x15;
            field<s32>(command, 0x0) = (s32)data_006E11DC;
            copy<3>((u8*)command + 0xC, position);
            field<s32>(command, 0x18) = paintingIndex;
            field<u8>(command, 0x1C) = hasPosition;
        }
        mCommands.insert(0, command);
        sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    }
}
