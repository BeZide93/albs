#include "Cutscene/DemoChangeLightParamCommand.hpp"
#include "Cutscene/DemoLightKind.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoMgrRead4.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CompareText.hpp"
#include "Library/StringParse.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006E825C[];
extern u8 data_006EA764[];
extern u8 data_006EA770[];
extern u8 data_006EA77C[];
extern u8 data_006EA788[];
extern u8 data_006EA794[];
extern u8 data_006EA7A0[];
extern u8 data_006EA7AC[];
extern u8 data_006EAC1C[];
extern u8 data_006EAC28[];

void DemoMgr::readSetLightPosChar(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    readSetLightPosCommon(script, token, end, cDemoLightKind_Character);
}

void DemoMgr::readChangeLightParam(DemoScript* script, sead::TokenIterator* token)
{
    s32 param;
    s32 slot;
    s32 frameNum[2];
    s32 previousHeap;
    sead::FixedSafeString<32> text;
    slot = -1;
    field<s32>(frameNum, 0x0) = 0;
    param = -1;
    token->getAndForward(&text);
    parseS32(&slot, text, -1);
    if ((u32)slot < 6) {
        token->getAndForward(&text);
        parseS32(&param, text, -1);
        if ((u32)param < sDemoLightParamNums[mNumber]) {
            token->getAndForward(&text);
            if (*text.mStringTop != 0) parseS32((s32*)frameNum, text, -1);
            sead::Heap* heap = mHeap;
            if (!heap) {
                previousHeap = 1;
            } else {
                previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
            }
            void* command = operator new(0x18);
            if (command) {
                f32 param2 = flt(param);
                f32 slot2 = flt(slot);
                f32 x17 = field<f32>(frameNum, 0x0);
                field<f32>(command, 0x4) = flt(script->mFrame);
                field<s32>(command, 0x8) = 0x22;
                field<s32>(command, 0x0) = (s32)data_006EA764;
                field<f32>(command, 0xC) = param2;
                field<f32>(command, 0x10) = slot2;
                field<f32>(command, 0x14) = x17;
            }
            mCommands.insert(0, command);
            sead::Heap* heap2 = (sead::Heap*)previousHeap;
            if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
        }
    }
}

void DemoMgr::readChangeMapVisible(DemoScript* script, sead::TokenIterator* token)
{
    s32 b30[3];
    s32 isVisible;
    s32 previousHeap;
    sead::FixedSafeString<32> modelName;
    token->getAndForward(&modelName);
    sead::FixedSafeString<32> text;
    token->getAndForward(&text);
    if (!isEqual(text, "true") && !isEqual(text, "TRUE") && !isEqual(text, "True")) {
        isVisible = 0;
    } else {
        isVisible = 1;
    }
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    field<s32>(b30, 0x8) = (s32)&mCommands;
    void* command = operator new(0x3C);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x2F;
        field<s32>(command, 0x0) = (s32)data_006EA770;
        new ((u8*)command + 0xC) sead::BufferedSafeString((char*)((u8*)command + 0x18), 32);
        s32 nameField = (s32)((u8*)command + 0xC);
        field<s32>(command, 0xC) = (s32)data_006F6BB8;
        copyText_00689894((sead::BufferedSafeString*)((u8*)command + 0xC), modelName, -1);
        field<s32>(nameField, 0x0) = (s32)data_006F5BF8;
        command = (void*)(nameField - 0xC);
        field<u8>(nameField, 0x2C) = isVisible;
    }
    ((sead::PtrArrayImpl*)field<s32>(b30, 0x8))->insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetFlatAnimSpeed(DemoScript* script, sead::TokenIterator* token)
{
    s32 speed[5];
    s32 previousHeap;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    if (paintingIndex >= 0) {
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        parseF32((f32*)speed, text);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x14);
        if (command) {
            s32 v8 = field<s32>(speed, 0x0);
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x19;
            field<s32>(command, 0x0) = (s32)data_006EA77C;
            field<s32>(command, 0x10) = v8;
            field<s32>(command, 0xC) = paintingIndex;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readSetFlatMoveSpeed(DemoScript* script, sead::TokenIterator* token)
{
    s32 speed[5];
    s32 previousHeap;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    if (paintingIndex >= 0) {
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        parseF32((f32*)speed, text);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x14);
        if (command) {
            s32 v8 = field<s32>(speed, 0x0);
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x1A;
            field<s32>(command, 0x0) = (s32)data_006EA788;
            field<s32>(command, 0x10) = v8;
            field<s32>(command, 0xC) = paintingIndex;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readSetItemConstrain(DemoScript* script, sead::TokenIterator* token)
{
    s32 isMoved;
    s32 previousHeap;
    sead::FixedSafeString<16>* fixedSafeString;
    s32 isAttached;
    sead::FixedSafeString<16> itemName;
    token->getAndForward(&itemName);
    s32 i = 0;
    if (script->mPropNum > 0) {
    L1C:;
        for (;;) {
            fixedSafeString = &script->mPropNames[i];
            while (!isEqual(itemName, *fixedSafeString)) {
                i++;
                if (script->mPropNum <= i) return;
                fixedSafeString = &script->mPropNames[0];
                if ((u32)i < 6) goto L1C;
            }
            if (i < 0) return;
        L25:;
            sead::FixedSafeString<16> text;
            token->getAndForward(&text);
            if (!isEqual(text, "true") && !isEqual(text, "TRUE") && !isEqual(text, "True")) {
                isAttached = 0;
            } else {
                isAttached = 1;
            }
            token->getAndForward(&text);
            if (!isEqual(text, "true") && !isEqual(text, "TRUE") && !isEqual(text, "True")) {
                isMoved = 0;
            } else {
                isMoved = 1;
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
                field<s32>(command, 0x8) = 0xF;
                field<s32>(command, 0x0) = (s32)data_006EA794;
                field<s32>(command, 0xC) = i;
                field<u8>(command, 0x10) = isAttached;
                field<u8>(command, 0x11) = isMoved;
            }
            mCommands.insert(0, command);
            sead::Heap* heap2 = (sead::Heap*)previousHeap;
            if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
            return;
        }
        if (i >= 0) goto L25;
    }
}

void DemoMgr::readSetLinkEquipment(DemoScript* script, sead::TokenIterator* token)
{
    s32 part;
    s32 previousHeap;
    sead::FixedSafeString<32> partName;
    token->getAndForward(&partName);
    if (isEqual(partName, "Cloth")) {
        part = 0;
    } else if (isEqual(partName, "Sheath")) {
        part = 1;
    } else if (isEqual(partName, "Bracelet")) {
        part = 2;
    } else if (isEqual(partName, "Glove")) {
        part = 3;
    } else {
        if (!isEqual(partName, "Boots")) return;
        part = 4;
    }
    sead::FixedSafeString<32> lookName;
    token->getAndForward(&lookName);
    s32 look = -1;
    switch (part) {
    case 0:
        if (isEqual(lookName, "Lv0")) goto LF7;
        if (isEqual(lookName, "Lv1")) goto L102;
        if (!isEqual(lookName, "Lv2")) {
            if (!isEqual(lookName, "Lv3")) return;
            look = 3;
            goto L103;
        }
        break;
    case 1:
        if (isEqual(lookName, "None")) goto LF7;
        if (isEqual(lookName, "Normal")) goto L102;
        if (!isEqual(lookName, "Master")) return;
        break;
    case 2:
        if (isEqual(lookName, "None")) goto LF7;
        if (isEqual(lookName, "Normal")) goto L102;
        if (!isEqual(lookName, "Glow")) return;
        break;
    case 3:
        if (isEqual(lookName, "None")) goto LF7;
        if (isEqual(lookName, "Normal")) goto L102;
        if (!isEqual(lookName, "Power")) return;
        break;
    case 4:
        if (isEqual(lookName, "Normal")) goto LF7;
        if (!isEqual(lookName, "Pegasus")) return;
        goto L102;
    default:
        if (part == 5 || look == -1) return;
        goto L103;
    }
    look = 2;
    goto L103;
L102:;
    look = 1;
    goto L103;
LF7:;
    look = 0;
L103:;
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(16);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0xD;
        field<s32>(command, 0x0) = (s32)data_006EA7A0;
        field<u8>(command, 0xC) = part;
        field<u8>(command, 0xD) = look;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    return;
}

void DemoMgr::readSetShadowVisible(DemoScript* script, sead::TokenIterator* token)
{
    s32 isVisible;
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        if (!isEqual(text, "true") && !isEqual(text, "TRUE") && !isEqual(text, "True")) {
            isVisible = 0;
        } else {
            isVisible = 1;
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
            field<s32>(command, 0x8) = 0xE;
            field<s32>(command, 0x0) = (s32)data_006EA7AC;
            field<s32>(command, 0xC) = actorIndex;
            field<u8>(command, 0x10) = isVisible;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readChangeTrackVolume(DemoScript* script, sead::TokenIterator* token)
{
    u32 frameNum;
    s32 text[3];
    s32 b34[3];
    u32 track;
    s32 volume[4];
    s32 previousHeap;
    new (((sead::SafeString*)text)) sead::BufferedSafeString((char*)b34, 0xA);
    *((char*)((sead::SafeString*)text)->mStringTop) = 0;
    field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F5B58;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseU32(&track, (*(sead::SafeString*)text), -1);
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseF32((f32*)volume, (*(sead::SafeString*)text));
    const char* stringTop = ((sead::SafeString*)text)->mStringTop;
    frameNum = 0;
    *((char*)stringTop) = 0;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    if (*((sead::SafeString*)text)->mStringTop != 0) parseU32(&frameNum, (*(sead::SafeString*)text), -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x18);
    if (command) {
        f32 track2 = flt(track);
        f32 frameNum2 = flt(frameNum);
        f32 x17 = field<f32>(volume, 0x0);
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x2B;
        field<s32>(command, 0x0) = (s32)data_006EAC1C;
        field<f32>(command, 0xC) = track2;
        field<f32>(command, 0x10) = x17;
        field<f32>(command, 0x14) = frameNum2;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetLightDirection(DemoScript* script, sead::TokenIterator* token)
{
    f32 angleX;
    f32 angleY;
    s32 light[2];
    s32 previousHeap;
    sead::FixedSafeString<32> text;
    field<s32>(light, 0x0) = -1;
    token->getAndForward(&text);
    parseS32((s32*)light, text, -1);
    token->getAndForward(&text);
    parseF32(&angleX, text);
    token->getAndForward(&text);
    parseF32(&angleY, text);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x18);
    if (command) {
        f32 angleX2 = angleX;
        f32 angleY2 = angleY;
        f32 x17 = field<f32>(light, 0x0);
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x26;
        field<s32>(command, 0x0) = (s32)data_006EAC28;
        field<f32>(command, 0xC) = x17;
        field<f32>(command, 0x10) = angleX2;
        field<f32>(command, 0x14) = angleY2;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetLightPosCommon(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end, DemoLightKind lights)
{
    f32 b60[17];
    s32 previousHeap;
    new (&b60[3]) sead::BufferedSafeString((char*)&b60[6], 32);
    field<u8>((s32&)b60[4], 0x0) = 0;
    (s32&)b60[3] = (s32)data_006F5BF8;
    token->getAndForward((sead::BufferedSafeString*)&b60[3]);
    parseF32((f32*)b60, *(sead::SafeString*)&b60[3]);
    token->getAndForward((sead::BufferedSafeString*)&b60[3]);
    parseF32(&b60[1], *(sead::SafeString*)&b60[3]);
    token->getAndForward((sead::BufferedSafeString*)&b60[3]);
    parseF32(&b60[2], *(sead::SafeString*)&b60[3]);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x1C);
    if (command) {
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x23;
        field<s32>(command, 0x0) = (s32)data_006E825C;
        copy<3>((u8*)command + 0xC, b60);
        field<s32>(command, 0x18) = lights;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}
