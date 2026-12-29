#include "Cutscene/DemoMgrRead2.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoAnimKind.hpp"
#include "Cutscene/DemoAnimList.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006E34B8[];
extern u8 data_006E34D0[];
extern u8 data_006E34DC[];

void DemoMgr::readEndFlat(DemoScript* script, sead::TokenIterator* token)
{
    s32 prevHeap;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    if (paintingIndex >= 0) {
        sead::Heap* heap = mHeap;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(16);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x16;
            field<s32>(command, 0x0) = (s32)data_006E34B8;
            field<s32>(command, 0xC) = paintingIndex;
        }
        mCommands.insert(0, command);
        sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    }
}

void DemoMgr::readMessage(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    readMessageCommon(script, token, end, false);
}

void DemoMgr::readSetAnim(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    DemoAnimSetting setting;
    s32 prevHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    sead::FixedSafeString<30> animName;
    token->getAndForward(&animName);
    if (actorIndex >= 0) {
        DemoAnimList* animLists = &script->mActorAnims[0];
        DemoAnimKind kind = cutAnimKind(&animName);
        if (kind == cDemoAnimKind_Visibility) {
            animLists = &script->mActorVisibilityAnims[0];
        } else if (kind == cDemoAnimKind_Material) {
            animLists = &script->mActorMaterialAnims[0];
        }
        DemoAnimList* anims = &animLists[safeIndex(actorIndex, 16)];
        if (!anims->mResource) {
            DemoActor** actors = &mActors[0];
            DemoActor** actor = &actors[safeIndex(actorIndex, 16)];
            if (!*actor) return;
            if ((u32)actorIndex < 16) actors = &actors[actorIndex];
            anims->mResource = (*actors)->mResource;
        }
        setting.mAnims = anims;
        setting.mKind = cDemoAnimKind_Base;
        setting.mAnim = -1;
        setting.mNextAnim = -1;
        setting.mNextKind = cDemoAnimKind_Base;
        setting.mBlendFrame = 0;
        setting.mNextBlendFrame = 0;
        setting.mAnim = anims->add(animName, NULL);
        setting.mKind = kind;
        readAnimEnd(&setting, token, end);
        sead::Heap* heap = mHeap;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(32);
        if (command) {
            s32 anim = setting.mAnim | sDemoAnimKindFlags[setting.mKind];
            s32 nextAnim = setting.mNextAnim | sDemoAnimKindFlags[setting.mNextKind];
            f32 blendFrame = flt(setting.mBlendFrame);
            f32 nextBlendFrame = flt(setting.mNextBlendFrame);
            field<f32>(command, 0x4) = flt(script->mFrame);
            field<s32>(command, 0x8) = 8;
            field<s32>(command, 0x10) = anim;
            field<s32>(command, 0x0) = (s32)data_006E34D0;
            field<s32>(command, 0xC) = actorIndex;
            field<f32>(command, 0x14) = blendFrame;
            field<s32>(command, 0x18) = nextAnim;
            field<f32>(command, 0x1C) = nextBlendFrame;
        }
        mCommands.insert(0, command);
        sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    }
}

void DemoMgr::readStartSe(DemoScript* script, sead::TokenIterator* token)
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
            field<s32>(command, 0x8) = 0x13;
            field<s32>(command, 0x0) = (s32)data_006E34DC;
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
