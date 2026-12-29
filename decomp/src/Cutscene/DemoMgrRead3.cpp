#include "Cutscene/DemoMgrRead3.hpp"

#include "Actor/ActorModel.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoMgrRead4.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/StringParse.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006E4F2C[];
extern u8 data_006E4F38[];
extern u8 data_006E4F44[];
extern u8 data_006E4F50[];
extern u8 data_006F6C1C[];

void DemoMgr::readBgmStart(DemoScript* script, sead::TokenIterator* token)
{
    s32 bgmName[12];
    s32 text2[3];
    s32 b34[3];
    s32 fadeOutFrames;
    s32 previousHeap;
    new (bgmName) sead::BufferedSafeString((char*)((s32)bgmName + 0xC), 0x22);
    field<u8>(field<s32>(bgmName, 0x4), 0x0) = 0;
    field<s32>(bgmName, 0x0) = (s32)data_006F5C20;
    token->getAndForward((sead::BufferedSafeString*)bgmName);
    const char* p = ((sead::SafeString*)bgmName)->cstr();
    s32 i = 0;
    while (p[i] != 0) {
        i++;
        if (i > 0x40000) break;
    }
    new (((sead::SafeString*)text2)) sead::BufferedSafeString((char*)b34, 0xA);
    *((char*)((sead::SafeString*)text2)->mStringTop) = 0;
    field<s32>(((sead::SafeString*)text2), 0x0) = (s32)data_006F5B58;
    fadeOutFrames = 0;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text2));
    if (*((sead::SafeString*)text2)->mStringTop != 0) parseS32(&fadeOutFrames, (*(sead::SafeString*)text2), -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x3C);
    if (command) {
        f32 fadeOutFrames2 = flt(fadeOutFrames);
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x28;
        field<s32>(command, 0x0) = (s32)data_006E4F2C;
        new ((u8*)command + 0xC) sead::BufferedSafeString((char*)((u8*)command + 0x18), 32);
        sead::BufferedSafeString* bufferedSafeString = (sead::BufferedSafeString*)((u8*)command + 0xC);
        field<s32>(bufferedSafeString, 0x0) = (s32)data_006F6BB8;
        copyText_00689894(bufferedSafeString, *(sead::SafeString*)bgmName, -1);
        command = (u8*)bufferedSafeString + -0xC;
        field<s32>(bufferedSafeString, 0x0) = (s32)data_006F5BF8;
        field<f32>(bufferedSafeString, 0x2C) = fadeOutFrames2;
    }
    mCommands.insert(0, command);
    if (previousHeap != 1) sHeapMgr->setCurrentHeap((sead::Heap*)previousHeap);
}

void DemoMgr::readFogSetup(DemoScript* script, sead::TokenIterator* token)
{
    s32 previousHeap;
    sead::FixedSafeString<48> fogName;
    token->getAndForward(&fogName);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x48);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x31;
        field<s32>(command, 0x0) = (s32)data_006E4F38;
        new ((u8*)command + 0xC) sead::BufferedSafeString((char*)((u8*)command + 0x18), 0x30);
        s32 nameField = (s32)((u8*)command + 0xC);
        field<s32>(command, 0xC) = (s32)data_006F6C1C;
        copyText_00689894((sead::BufferedSafeString*)((u8*)command + 0xC), fogName, -1);
        command = (void*)(nameField - 0xC);
        field<s32>(nameField, 0x0) = (s32)data_006F5C5C;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetPushA(DemoScript* script)
{
    s32 previousHeap;
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0xC);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x1E;
        field<s32>(command, 0x0) = (s32)data_006E4F44;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetScale(DemoScript* script, sead::TokenIterator* token)
{
    s32 scale[5];
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        parseF32((f32*)scale, text);
        if (script->mFrame == 0) {
            DemoActor* actor = mActors[safeIndex(actorIndex, 16)];
            if (actor) actor->mScale = field<f32>(scale, 0x0);
            return;
        }
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x14);
        if (command) {
            s32 v8 = field<s32>(scale, 0x0);
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 3;
            field<s32>(command, 0x0) = (s32)data_006E4F50;
            field<s32>(command, 0x10) = v8;
            field<s32>(command, 0xC) = actorIndex;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

// A painting takes the place of the actor's model, shadow and props, or they come back.
void DemoMgr::setPaintingVisible(s32 paintingIndex, bool isVisible, bool hasPosition, sead::Vector3f* position)
{
    DemoPainting* painting = mPaintings[safeIndex(paintingIndex, 4)];
    if (painting) {
        painting->setPaintingVisible(isVisible);
        if (!hasPosition) {
            painting->unk9E = 0;
        } else {
            painting->unk9E = 1;
            painting->mPosition = *position;
            painting->mPreviousPosition = *position;
        }
        s32 actorIndex = painting->mActorIndex;
        DemoActor* actor = mActors[safeIndex(actorIndex, 16)];
        if (actor) {
            actor->mModel->setVisible(isVisible ^ 1);
            actor->setShadowVisible(isVisible ^ 1);
            if (!isVisible) actor->fadeAfterImage();
            for (s32 i = 0; (u32)mPropNum > (u32)i; i++) {
                DemoModel* demoModel = &mProps[safeIndex(i, 6)];
                if (demoModel->mActorIndex == actorIndex) demoModel->setVisible(isVisible ^ 1);
            }
        }
    }
}
