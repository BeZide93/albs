#include "Cutscene/DemoMgrRead5.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Event/LMS_Color.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CompareText.hpp"
#include "Library/StringParse.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006E7440[];
extern u8 data_006E744C[];
extern u8 data_006E7458[];
extern u8 data_006E7464[];
extern u8 data_006E7470[];

void DemoMgr::readCameraStop(DemoScript* script, sead::TokenIterator* token)
{
    s32 previousHeap;
    sead::FixedSafeString<16> text;
    token->getAndForward(&text);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(16);
    if (command) {
        f32 frame = flt(script->mFrame);
        void* p2 = command;
        bool isStop = isEqual(text, "Stop");
        field<f32>(p2, 0x4) = frame;
        field<s32>(p2, 0x8) = 5;
        command = p2;
        field<s32>(p2, 0x0) = (s32)data_006E7440;
        field<u8>(p2, 0xC) = isStop;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readCreateItem(DemoScript* script, sead::TokenIterator* token)
{
    sead::FixedSafeString<16> itemName;
    token->getAndForward(&itemName);
    sead::FixedSafeString<64> resourceName;
    sead::FixedSafeString<24> modelName;
    token->getAndForward(&resourceName);
    token->getAndForward(&modelName);
    bool isSword = isEqual(itemName, "Sword");
    if (!isSword) {
        bool isShield = isEqual(itemName, "Shield");
        if (isShield) {
            char stringTop = *modelName.mStringTop;
            if (*resourceName.mStringTop == 0) {
                if (stringTop != 0) return;
                copyText_00689894(&resourceName, "Actor/Shield", -1);
                copyText_00689894(&modelName, "Shield", -1);
                s32 itemLevel = sPlayerMgr->getItemLevel(1);
                if (itemLevel == 0) return;
                if ((u32)itemLevel > 2) {
                    resourceName.append("B.bch", -1);
                    modelName.append("B", -1);
                } else {
                    resourceName.append("A.bch", -1);
                    modelName.append("A", -1);
                }
            } else if (stringTop == 0) {
                return;
            }
        }
    } else {
        char stringTop2 = *modelName.mStringTop;
        if (*resourceName.mStringTop == 0) {
            if (stringTop2 != 0) return;
            copyText_00689894(&resourceName, "Actor/Sword", -1);
            copyText_00689894(&modelName, "Sword", -1);
            s32 swordLevel = sPlayerMgr->getSwordLevel();
            if (swordLevel == 0) {
                resourceName.append("A.bch", -1);
                modelName.append("A", -1);
            } else if (swordLevel == 1) {
                resourceName.append("B.bch", -1);
                modelName.append("B", -1);
            } else if (swordLevel == 2) {
                resourceName.append("C.bch", -1);
                modelName.append("C", -1);
            } else {
                if (swordLevel != 3) return;
                resourceName.append("D.bch", -1);
                modelName.append("D", -1);
            }
        } else if (stringTop2 == 0) {
            return;
        }
    }
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        sead::FixedSafeString<24> jointName;
        token->getAndForward(&jointName);
        DemoActor* actor = mActors[safeIndex(actorIndex, 16)];
        if (actor) {
            s32 joint = actor->mModel->findJoint(jointName);
            if (joint - 0xFF00 != 0xFF) {
                s32 i = 0;
                if (script->mPropNum > 0) {
                    sead::FixedSafeString<16>* fixedSafeString = &script->mPropNames[0];
                    for (;;) {
                        fixedSafeString = &fixedSafeString[i];
                        do {
                            bool isTaken = isEqual(itemName, *fixedSafeString);
                            if (isTaken) return;
                            i++;
                            if (script->mPropNum <= i) goto L141;
                            fixedSafeString = &script->mPropNames[0];
                        } while ((u32)i >= 6);
                    }
                }
            L141:;
                s32 propNum = script->mPropNum;
                copyText_00689894(&script->mPropNames[safeIndex(propNum, 6)], itemName, -1);
                s32 j = 0;
                script->mPropNum++;
                if (script->mPropNum > 0) {
                    sead::FixedSafeString<16>* fixedSafeString2 = &script->mPropNames[0];
                    for (;;) {
                        fixedSafeString2 = &fixedSafeString2[j];
                        do {
                            bool isSame = isEqual(itemName, *fixedSafeString2);
                            if (isSame) goto L163;
                            j++;
                            if (script->mPropNum <= j) goto L163;
                            fixedSafeString2 = &script->mPropNames[0];
                        } while ((u32)j >= 6);
                    }
                }
            L163:;
                s32 propNum2 = mPropNum;
                DemoModel* demoModel = &mProps[safeIndex(propNum2, 6)];
                demoModel->loadModel(resourceName);
                if (demoModel->mResource && demoModel->createModel(modelName)) {
                    demoModel->mActorIndex = actorIndex;
                    demoModel->mActorNode = joint;
                    mPropNum++;
                }
            }
        }
    }
}

void DemoMgr::readSetBasePos(DemoScript* script, sead::TokenIterator* token)
{
    f32 b58[17];
    s32 previousHeap;
    new (&b58[3]) sead::BufferedSafeString((char*)&b58[6], 32);
    field<u8>((s32&)b58[4], 0x0) = 0;
    (s32&)b58[3] = (s32)data_006F5BF8;
    token->getAndForward((sead::BufferedSafeString*)&b58[3]);
    parseF32((f32*)b58, *(sead::SafeString*)&b58[3]);
    token->getAndForward((sead::BufferedSafeString*)&b58[3]);
    parseF32(&b58[1], *(sead::SafeString*)&b58[3]);
    token->getAndForward((sead::BufferedSafeString*)&b58[3]);
    parseF32(&b58[2], *(sead::SafeString*)&b58[3]);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x18);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x2E;
        field<s32>(command, 0x0) = (s32)data_006E744C;
        copy<3>((u8*)command + 0xC, b58);
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetFlatDir(DemoScript* script, sead::TokenIterator* token)
{
    s32 isMirrored;
    s32 previousHeap;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    if (paintingIndex >= 0) {
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        if (!isEqual(text, "true") && !isEqual(text, "TRUE") && !isEqual(text, "True")) {
            isMirrored = 0;
        } else {
            isMirrored = 1;
        }
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x14);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x18;
            field<s32>(command, 0x0) = (s32)data_006E7458;
            field<s32>(command, 0xC) = paintingIndex;
            field<u8>(command, 0x10) = isMirrored;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readSetItemPos(DemoScript* script, sead::TokenIterator* token)
{
    f32 b84[25];
    s32 previousHeap;
    new (&b84[14]) sead::BufferedSafeString((char*)&b84[17], 16);
    field<u8>((s32&)b84[15], 0x0) = 0;
    (s32&)b84[14] = (s32)data_006F5B94;
    token->getAndForward((sead::BufferedSafeString*)&b84[14]);
    s32 i = 0;
    if (script->mPropNum > 0) {
        sead::FixedSafeString<16>* fixedSafeString = &script->mPropNames[0];
    L19:;
        for (;;) {
            fixedSafeString = &fixedSafeString[i];
            while (!isEqual(*(sead::SafeString*)&b84[14], *fixedSafeString)) {
                i++;
                if (script->mPropNum <= i) return;
                fixedSafeString = &script->mPropNames[0];
                if ((u32)i < 6) goto L19;
            }
            if (i < 0) return;
        L22:;
            new (&b84[3]) sead::BufferedSafeString((char*)&b84[6], 32);
            field<u8>((s32&)b84[4], 0x0) = 0;
            (s32&)b84[3] = (s32)data_006F5BF8;
            token->getAndForward((sead::BufferedSafeString*)&b84[3]);
            parseF32((f32*)b84, *(sead::SafeString*)&b84[3]);
            token->getAndForward((sead::BufferedSafeString*)&b84[3]);
            parseF32(&b84[1], *(sead::SafeString*)&b84[3]);
            token->getAndForward((sead::BufferedSafeString*)&b84[3]);
            parseF32(&b84[2], *(sead::SafeString*)&b84[3]);
            sead::Heap* heap = mHeap;
            if (!heap) {
                previousHeap = 1;
            } else {
                previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
            }
            void* command = operator new(0x1C);
            if (command) {
                field<s32>(command, 0x4) = script->mFrame;
                field<s32>(command, 0x8) = 32;
                field<s32>(command, 0x0) = (s32)data_006E7464;
                field<s32>(command, 0xC) = i;
                copy<3>((u8*)command + 0x10, b84);
            }
            mCommands.insert(0, command);
            sead::Heap* heap2 = (sead::Heap*)previousHeap;
            if (previousHeap == 1) return;
            sHeapMgr->setCurrentHeap(heap2);
            return;
        }
        if (i >= 0) goto L22;
    }
}

void DemoMgr::readStopEffect(DemoScript* script, sead::TokenIterator* token)
{
    s32 effectName[12];
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        new (effectName) sead::BufferedSafeString((char*)((s32)effectName + 0xC), 0x22);
        field<u8>(field<s32>(effectName, 0x4), 0x0) = 0;
        field<s32>(effectName, 0x0) = (s32)data_006F5C20;
        token->getAndForward((sead::BufferedSafeString*)effectName);
        const char* nameChars = ((sead::SafeString*)effectName)->cstr();
        s32 i = 0;
        while (nameChars[i] != 0) {
            i++;
            if (i > 0x40000) break;
        }
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x3C);
        if (command) {
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x12;
            field<s32>(command, 0x0) = (s32)data_006E7470;
            field<s32>(command, 0xC) = actorIndex;
            new ((u8*)command + 0x10) sead::BufferedSafeString((char*)((u8*)command + 0x1C), 32);
            sead::BufferedSafeString* bufferedSafeString = (sead::BufferedSafeString*)((u8*)command + 0x10);
            field<s32>(bufferedSafeString, 0x0) = (s32)data_006F6BB8;
            copyText_00689894(bufferedSafeString, *(sead::SafeString*)effectName, -1);
            command = (u8*)bufferedSafeString + -0x10;
            field<s32>(bufferedSafeString, 0x0) = (s32)data_006F5BF8;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}
