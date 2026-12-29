#include "Cutscene/DemoMgrRead6.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoAnimKind.hpp"
#include "Cutscene/DemoAnimList.hpp"
#include "Cutscene/DemoChangeGAParamCommand.hpp"
#include "Cutscene/DemoLightKind.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoMgrRead4.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CompareText.hpp"
#include "Library/StringParse.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006E34C4[];
extern u8 data_006E822C[];
extern u8 data_006E8238[];
extern u8 data_006E8244[];
extern u8 data_006E8250[];
extern u8 data_006E8268[];
extern u8 data_006E8AE4[];
extern u8 data_006E8AF0[];
extern u8 data_006E8AFC[];
extern u8 data_006E8B08[];
extern u8 data_006E8B14[];
extern u8 data_006E8B20[];
extern u8 data_006E8B2C[];
extern u8 data_006E913C[];
extern u8 data_006E99EC[];
extern u8 data_006E99F8[];
extern u8 data_006E9A04[];
extern u8 data_006F5BBC[];

bool isDemo10Stage()
{
    StageMgr* sStageMgr2 = sStageMgr;
    bool v = isEqual(sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage)->mName, "Demo10");
    if (v) v = true;
    return v;
}

void DemoMgr::readChangeAlpha(DemoScript* script, sead::TokenIterator* token)
{
    f32 start;
    f32 end;
    s32 frameNum[2];
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        sead::FixedSafeString<32> text;
        token->getAndForward(&text);
        start = -1.0f;
        if (*text.mStringTop != 0) parseF32(&start, text);
        if (start > 1.0f) start = 1.0f;
        token->getAndForward(&text);
        parseF32(&end, text);
        if (end > 1.0f) end = 1.0f;
        token->getAndForward(&text);
        parseS32((s32*)frameNum, text, -1);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x1C);
        if (command) {
            f32 x21 = field<f32>(frameNum, 0x0);
            f32 start2 = start;
            f32 end2 = end;
            field<f32>(command, 0x4) = flt(script->mFrame);
            field<s32>(command, 0x8) = 16;
            field<s32>(command, 0x0) = (s32)data_006E822C;
            field<s32>(command, 0xC) = actorIndex;
            field<f32>(command, 0x10) = start2;
            field<f32>(command, 0x14) = end2;
            field<f32>(command, 0x18) = x21;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readChangeUseTR(DemoScript* script, sead::TokenIterator* token)
{
    s32 followsTransNode;
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        if (!isEqual(text, "true") && !isEqual(text, "TRUE") && !isEqual(text, "True")) {
            followsTransNode = 0;
        } else {
            followsTransNode = 1;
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
            field<s32>(command, 0x8) = 0xC;
            field<s32>(command, 0x0) = (s32)data_006E8238;
            field<s32>(command, 0xC) = actorIndex;
            field<u8>(command, 0x10) = followsTransNode;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readMessageWait(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    readMessageCommon(script, token, end, true);
}

void DemoMgr::readSetFlatAnim(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    DemoAnimSetting setting;
    s32 b58[9];
    DemoAnimList* demoAnimList;
    s32 previousHeap;
    const char* lastChar;
    const char* suffix;
    s32 isMaterial;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    sead::FixedSafeString<30> animName;
    token->getAndForward(&animName);
    if (paintingIndex >= 0) {
        field<s32>(b58, 0xC) = 0;
        field<s32>(b58, 0x10) = (s32)script->mPaintingAnims;
        const char* nameChars = animName.cstr();
        s32 i = 0;
        while (nameChars[i] != 0) {
            i++;
            if (i <= 0x40000) continue;
        L5B:;
            isMaterial = 0;
        L5C:;
            if (isMaterial != 0) {
                field<s32>(b58, 0xC) = 3;
                demoAnimList = &script->mPaintingMaterialAnims[0];
                field<s32>(b58, 0x10) = (s32)demoAnimList;
            } else {
                demoAnimList = (DemoAnimList*)field<s32>(b58, 0x10);
            }
            if ((u32)paintingIndex < 4) demoAnimList = &demoAnimList[paintingIndex];
            if (!demoAnimList->mResource) {
                DemoPainting** paintingSlots = &mPaintings[0];
                DemoPainting** paintingSlot = &paintingSlots[safeIndex(paintingIndex, 4)];
                if (!*paintingSlot) return;
                if ((u32)paintingIndex < 4) paintingSlots = &paintingSlots[paintingIndex];
                demoAnimList->mResource = (*paintingSlots)->mResource;
            }
            setting.mAnims = demoAnimList;
            setting.mKind = cDemoAnimKind_Base;
            setting.mNextKind = cDemoAnimKind_Base;
            setting.mBlendFrame = 0;
            setting.mAnim = -1;
            setting.mNextBlendFrame = 0;
            setting.mNextAnim = -1;
            setting.mAnim = demoAnimList->add(animName, NULL);
            setting.mKind = (DemoAnimKind)field<s32>(b58, 0xC);
            readAnimEnd(&setting, token, end);
            sead::Heap* heap = mHeap;
            if (!heap) {
                previousHeap = 1;
            } else {
                previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
            }
            void* command = operator new(32);
            if (command) {
                s32 anim = setting.mAnim | sDemoAnimKindFlags[setting.mKind];
                s32 nextAnim = setting.mNextAnim | sDemoAnimKindFlags[setting.mNextKind];
                f32 blendFrame = flt(setting.mBlendFrame);
                f32 nextBlendFrame = flt(setting.mNextBlendFrame);
                field<f32>(command, 0x4) = flt(script->mFrame);
                field<s32>(command, 0x8) = 0xA;
                field<s32>(command, 0x10) = anim;
                field<s32>(command, 0x0) = (s32)data_006E8244;
                field<s32>(command, 0xC) = paintingIndex;
                field<f32>(command, 0x14) = blendFrame;
                field<s32>(command, 0x18) = nextAnim;
                field<f32>(command, 0x1C) = nextBlendFrame;
            }
            mCommands.insert(0, command);
            sead::Heap* heap2 = (sead::Heap*)previousHeap;
            if (previousHeap == 1) return;
            sHeapMgr->setCurrentHeap(heap2);
            return;
        }
        if (i > 0x40000 || i == 0) goto L5B;
        s32 last = i - 1;
        s32 j = 0;
        if (i - 1 < 0) goto L5B;
    L42:;
        for (;;) {
            lastChar = &nameChars[last];
            suffix = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":MT"))->cstr();
            for (s32 k = 0; k <= 0x40000; k++) {
                s32 suffixChar = (s8)suffix[k];
                if (suffixChar == 0) break;
                if (suffixChar == (s8)*lastChar) {
                    ((char*)nameChars)[last] = 0;
                    last--;
                    j++;
                    if (last >= 0) goto L42;
                    break;
                }
            }
            if (j <= 0) goto L5B;
        L59_1:;
            isMaterial = 1;
            goto L5C;
        }
        if (j > 0) goto L59_1;
        goto L5B;
    }
}

void DemoMgr::readSetItemAnim(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    s32 bac[30];
    s32 previousHeap;
    new ((void*)((s32)bac + 0x48)) sead::BufferedSafeString((char*)((s32)bac + 0x54), 16);
    field<u8>(field<s32>(bac, 0x4C), 0x0) = 0;
    field<s32>(bac, 0x48) = (s32)data_006F5B94;
    token->getAndForward((sead::BufferedSafeString*)((s32)bac + 0x48));
    s32 i = 0;
    if (script->mPropNum > 0) {
        sead::FixedSafeString<16>* fixedSafeString = &script->mPropNames[0];
        for (;;) {
            fixedSafeString = &fixedSafeString[i];
            do {
                bool isSame = isEqual(*(sead::SafeString*)((s32)bac + 0x48), *fixedSafeString);
                if (isSame) goto L2B;
                i++;
                if (script->mPropNum <= i) goto L2A;
                fixedSafeString = &script->mPropNames[0];
            } while ((u32)i >= 6);
        }
    }
L2A:;
    i = -1;
L2B:;
    new ((void*)((s32)bac + 0x1C)) sead::BufferedSafeString((char*)((s32)bac + 0x28), 0x1E);
    field<u8>(field<s32>(bac, 0x20), 0x0) = 0;
    field<s32>(bac, 0x1C) = (s32)data_006F5BE4;
    token->getAndForward((sead::BufferedSafeString*)((s32)bac + 0x1C));
    if (i >= 0) {
        DemoAnimList* demoAnimList = &script->mPropAnims[0];
        DemoAnimKind animKind = cutAnimKind((sead::BufferedSafeString*)((s32)bac + 0x1C));
        if (animKind == cDemoAnimKind_Visibility) {
            demoAnimList = &script->mPropVisibilityAnims[0];
        } else if (animKind == cDemoAnimKind_Material) {
            demoAnimList = &script->mPropMaterialAnims[0];
        }
        DemoAnimList* demoAnimList2 = &demoAnimList[safeIndex(i, 6)];
        if (!demoAnimList2->mResource) demoAnimList2->mResource = mProps[safeIndex(i, 6)].mResource;
        field<s32>(bac, 0x0) = (s32)demoAnimList2;
        field<s32>(bac, 0x4) = 0;
        field<s32>(bac, 0x8) = 0;
        field<s32>(bac, 0xC) = 0;
        field<s32>(bac, 0x14) = -1;
        field<s32>(bac, 0x10) = 0;
        field<s32>(bac, 0x18) = -1;
        field<s32>(bac, 0x14) = demoAnimList2->add(*(sead::SafeString*)((s32)bac + 0x1C), NULL);
        field<s32>(bac, 0x4) = animKind;
        readAnimEnd((DemoAnimSetting*)bac, token, end);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(32);
        if (command) {
            s32 anim = field<s32>(bac, 0x14) | sDemoAnimKindFlags[field<s32>(bac, 0x4)];
            s32 nextAnim = field<s32>(bac, 0x18) | sDemoAnimKindFlags[field<s32>(bac, 0x8)];
            f32 x21 = field<f32>(bac, 0xC);
            f32 x22 = field<f32>(bac, 0x10);
            field<f32>(command, 0x4) = flt(script->mFrame);
            field<s32>(command, 0x8) = 9;
            field<s32>(command, 0x10) = anim;
            field<s32>(command, 0x0) = (s32)data_006E8250;
            field<s32>(command, 0xC) = i;
            field<f32>(command, 0x14) = x21;
            field<s32>(command, 0x18) = nextAnim;
            field<f32>(command, 0x1C) = x22;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readSetLightPos(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    readSetLightPosCommon(script, token, end, cDemoLightKind_All);
}

void DemoMgr::readStartEffect(DemoScript* script, sead::TokenIterator* token)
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
            field<s32>(command, 0x8) = 0x11;
            field<s32>(command, 0x0) = (s32)data_006E8268;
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

void DemoMgr::readAngleSetting(DemoScript* script, sead::TokenIterator* token)
{
    s32 frontTilt;
    s32 backTilt;
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
        sead::FixedSafeString<32> text;
        token->getAndForward(&text);
        parseS32(&frontTilt, text, -1);
        frontTilt = degToAngle((f32)frontTilt);
        token->getAndForward(&text);
        parseS32(&backTilt, text, -1);
        backTilt = degToAngle((f32)backTilt);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x18);
        if (command) {
            f32 frontTilt2 = flt(frontTilt);
            f32 backTilt2 = flt(backTilt);
            field<f32>(command, 0x4) = flt(script->mFrame);
            field<s32>(command, 0x8) = 0x21;
            field<s32>(command, 0x0) = (s32)data_006E8AE4;
            field<s32>(command, 0xC) = actorIndex;
            field<f32>(command, 0x10) = frontTilt2;
            field<f32>(command, 0x14) = backTilt2;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readChangeVolume(DemoScript* script, sead::TokenIterator* token)
{
    f32 volume;
    s32 text[3];
    s32 b34[3];
    s32 frameNum[5];
    s32 previousHeap;
    new (((sead::SafeString*)text)) sead::BufferedSafeString((char*)b34, 0xA);
    *((char*)((sead::SafeString*)text)->mStringTop) = 0;
    field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F5B58;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseF32(&volume, (*(sead::SafeString*)text));
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseU32((u32*)frameNum, (*(sead::SafeString*)text), -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x14);
    if (command) {
        f32 x13 = field<f32>(frameNum, 0x0);
        f32 volume2 = volume;
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x2A;
        field<s32>(command, 0x0) = (s32)data_006E8AF0;
        field<f32>(command, 0xC) = volume2;
        field<f32>(command, 0x10) = x13;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readForceCulling(DemoScript* script)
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
        field<s32>(command, 0x8) = 0x34;
        field<s32>(command, 0x0) = (s32)data_006E8AFC;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readMessageClose(DemoScript* script)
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
        field<s32>(command, 0x8) = 0x1D;
        field<s32>(command, 0x0) = (s32)data_006E8B08;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetAnimSpeed(DemoScript* script, sead::TokenIterator* token)
{
    s32 speed[5];
    s32 previousHeap;
    sead::FixedSafeString<16> actorName;
    token->getAndForward(&actorName);
    s32 actorIndex = script->findActor(actorName);
    if (actorIndex >= 0) {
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
            field<s32>(command, 0x8) = 0xB;
            field<s32>(command, 0x0) = (s32)data_006E8B14;
            field<s32>(command, 0x10) = v8;
            field<s32>(command, 0xC) = actorIndex;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

// Sets the flag while the script is read, not at a frame of it.
void DemoMgr::readSetEventFlag(DemoMgr* mgr, DemoScript* script, sead::TokenIterator* token)
{
    s32 text[3];
    s32 b1c[3];
    s32 flag;
    new (((sead::SafeString*)text)) sead::BufferedSafeString((char*)b1c, 0xA);
    *((char*)((sead::SafeString*)text)->mStringTop) = 0;
    field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F5B58;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    flag = 0;
    parseS32(&flag, (*(sead::SafeString*)text), -1);
    sEventMgr->setFlag((u16)flag, true);
}

void DemoMgr::readSetFlatParam(DemoScript* script, sead::TokenIterator* token)
{
    f32 width;
    f32 height;
    s32 scale[3];
    f32 values[7];
    f32& b3c = values[0];
    f32* b38 = &values[1];
    s32 previousHeap;
    sead::FixedSafeString<16> paintingName;
    token->getAndForward(&paintingName);
    s32 paintingIndex = script->mPaintingNames.find(paintingName);
    if (paintingIndex >= 0) {
        b3c = 0.0f;
        b38[0] = 0.0f;
        b38[1] = 0.0f;
        sead::FixedSafeString<16> text;
        token->getAndForward(&text);
        parseF32(&b3c, text);
        token->getAndForward(&text);
        parseF32((f32*)b38, text);
        token->getAndForward(&text);
        parseF32(&b38[1], text);
        token->getAndForward(&text);
        parseF32((f32*)scale, text);
        token->getAndForward(&text);
        parseF32(&width, text);
        token->getAndForward(&text);
        parseF32(&height, text);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x28);
        if (command) {
            f32 x33 = field<f32>(scale, 0x0);
            f32 width2 = width;
            f32 height2 = height;
            field<s32>(command, 0x4) = script->mFrame;
            field<s32>(command, 0x8) = 0x17;
            field<s32>(command, 0x0) = (s32)data_006E8B20;
            field<s32>(command, 0xC) = paintingIndex;
            s32 v18 = bits(b38[0]);
            s32 v19 = bits(b38[1]);
            field<s32>(command, 0x10) = bits(b3c);
            field<s32>(command, 0x14) = v18;
            field<s32>(command, 0x18) = v19;
            field<f32>(command, 0x1C) = x33;
            field<f32>(command, 0x20) = width2;
            field<f32>(command, 0x24) = height2;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void DemoMgr::readSetNearParam(DemoScript* script, sead::TokenIterator* token)
{
    s32 nearParam[2];
    s32 previousHeap;
    sead::FixedSafeString<16> text;
    token->getAndForward(&text);
    parseF32((f32*)nearParam, text);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(16);
    if (command) {
        s32 v6 = field<s32>(nearParam, 0x0);
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 7;
        field<s32>(command, 0x0) = (s32)data_006E8B2C;
        field<s32>(command, 0xC) = v6;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readChangeGAParam(DemoScript* script, sead::TokenIterator* token)
{
    s32 param;
    s32 frameNum;
    s32 previousHeap;
    sead::FixedSafeString<32> text;
    param = -1;
    frameNum = 0;
    token->getAndForward(&text);
    parseS32(&param, text, -1);
    if (sDemoActorLightNums[mNumber] > (u32)param) {
        token->getAndForward(&text);
        parseS32(&frameNum, text, -1);
        sead::Heap* heap = mHeap;
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* command = operator new(0x14);
        if (command) {
            f32 param2 = flt(param);
            f32 frameNum2 = flt(frameNum);
            field<f32>(command, 0x4) = flt(script->mFrame);
            field<s32>(command, 0x8) = 0x27;
            field<s32>(command, 0x0) = (s32)data_006E913C;
            field<f32>(command, 0xC) = param2;
            field<f32>(command, 0x10) = frameNum2;
        }
        mCommands.insert(0, command);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

// The speaker follows from the message's label; with pausing the script waits until the message is closed.
void DemoMgr::readMessageCommon(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end, bool isPausing)
{
    s32 waitFrame[2];
    s32 frameNum;
    bool isMiddle;
    s32 prevWaitHeap;
    s32 isZelda;
    s32 isHilda;
    s32 isMediumGanon;
    s32 isRent;
    s32 isSister;
    s32 prevHeap;
    bool isUpper;
    s32 doesPause = isPausing;
    sead::FixedSafeString<32> file;
    token->getAndForward(&file);
    sead::FixedSafeString<32> label;
    token->getAndForward(&label);
    s32 position = 0;
    sead::FixedSafeString<32> positionName;
    if (token->mIndex < end->mIndex) token->getAndForward(&positionName);
    if (*positionName.mStringTop != 0) {
        if (!isEqual(positionName, "Upper") && !isEqual(positionName, "UPPER")) {
            isUpper = isEqual(positionName, "upper");
            if (!isUpper) goto L4E;
        }
        isUpper = true;
    L4E:;
        if (isUpper) {
            position = 1;
        } else {
            if (!isEqual(positionName, "Middle") && !isEqual(positionName, "MIDDLE")) {
                isMiddle = isEqual(positionName, "middle");
                if (!isMiddle) goto L6D;
            }
            isMiddle = true;
        L6D:;
            if (isMiddle) position = 2;
        }
    }
    frameNum = -1;
    sead::FixedSafeString<32> value;
    if (token->mIndex < end->mIndex) token->getAndForward(&value);
    char firstChar = *value.mStringTop;
    if (doesPause == 0) {
        if (firstChar != 0) parseS32(&frameNum, value, -1);
    } else if (firstChar != 0) {
        parseS32((s32*)waitFrame, value, -1);
        field<s32>(waitFrame, 0x0) = script->mFrame + field<s32>(waitFrame, 0x0);
        sead::Heap* waitHeap = mWaitHeap;
        if (!waitHeap) {
            prevWaitHeap = 1;
        } else {
            prevWaitHeap = (s32)sHeapMgr->setCurrentHeap(waitHeap);
        }
        void* waitCommand = operator new(0xC);
        if (waitCommand) {
            field<s32>(waitCommand, 0x4) = field<s32>(waitFrame, 0x0);
            field<s32>(waitCommand, 0x8) = 0x33;
            field<s32>(waitCommand, 0x0) = (s32)data_006E5F78;
        }
        s32 ptrNum = mWaitCommands.mPtrNum;
        if (ptrNum < mWaitCommands.mPtrNumMax) {
            mWaitCommands.mPtrs[ptrNum] = waitCommand;
            mWaitCommands.mPtrNum++;
        }
        doesPause = 0;
        sead::Heap* restoredWaitHeap = (sead::Heap*)prevWaitHeap;
        if (prevWaitHeap != 1) sHeapMgr->setCurrentHeap(restoredWaitHeap);
    }
    s32 speaker = 0;
    if (findText(label, "Zelda") != -1) {
        isZelda = 1;
    } else {
        isZelda = 0;
    }
    if (isZelda != 0) {
        speaker = 1;
    } else {
        if (findText(label, "Hilda") != -1) {
            isHilda = 1;
        } else {
            isHilda = 0;
        }
        if (isHilda != 0) {
            speaker = 2;
        } else {
            if (findText(label, "Medium") == -1 && findText(label, "MGanon") == -1) {
                isMediumGanon = 0;
            } else {
                isMediumGanon = 1;
            }
            if (isMediumGanon != 0) {
                speaker = 3;
            } else {
                if (findText(label, "Rent") != -1) {
                    isRent = 1;
                } else {
                    isRent = 0;
                }
                if (isRent != 0) {
                    speaker = 4;
                } else {
                    if (findText(label, "Sister") != -1) {
                        isSister = 1;
                    } else {
                        isSister = 0;
                    }
                    if (isSister != 0) speaker = 0xE;
                }
            }
        }
    }
    sead::Heap* heap3 = mHeap;
    if (!heap3) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(heap3);
    }
    void* command = operator new(0x74);
    if (command) {
        f32 frameNum2 = flt(frameNum);
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x1B;
        field<s32>(command, 0x0) = (s32)data_006E34C4;
        new ((u8*)command + 0xC) sead::BufferedSafeString((char*)((u8*)command + 0x18), 32);
        field<s32>(command, 0xC) = (s32)data_006F6BB8;
        copyText_00689894((sead::BufferedSafeString*)((u8*)command + 0xC), file, -1);
        field<s32>(command, 0xC) = (s32)data_006F5BF8;
        new ((u8*)command + 0x38) sead::BufferedSafeString((char*)((u8*)command + 0x44), 32);
        s32 v38 = (s32)((u8*)command + 0x38);
        field<s32>(command, 0x38) = (s32)data_006F6BB8;
        copyText_00689894((sead::BufferedSafeString*)((u8*)command + 0x38), label, -1);
        field<s32>(v38, 0x0) = (s32)data_006F5BF8;
        field<s32>(v38, 0x2C) = position;
        field<f32>(v38, 0x30) = frameNum2;
        field<s32>(v38, 0x34) = speaker;
        command = (void*)(v38 - 0x38);
        field<u8>(v38, 0x38) = doesPause;
    }
    mCommands.insert(0, command);
    sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
}

// What the animation commands have in common after the first animation: the next one and how many frames each blends in.
void DemoMgr::readAnimEnd(DemoAnimSetting* setting, sead::TokenIterator* token, sead::TokenIterator* end)
{
    s32 blendFrame;
    s32 nextBlendFrame[2];
    s32 clothesFrame;
    sead::FixedSafeString<30> nextAnimName;
    setting->mNextKind = cDemoAnimKind_Base;
    setting->mNextAnim = -1;
    if (token->mIndex < end->mIndex) {
        token->getAndForward(&nextAnimName);
        const char* nextAnimNameTop = nextAnimName.cstr();
        s32 length = 0;
        while (nextAnimNameTop[length] != 0) {
            length++;
            if (length <= 0x40000) continue;
        L33:;
            if (*nextAnimName.mStringTop == 0) goto L40;
            setting->mNextKind = cutAnimKind(&nextAnimName);
            setting->mNextAnim = setting->mAnims->add(nextAnimName, NULL);
            goto L40;
        }
        if (length > 0x40000 || length == 0) goto L33;
        s32 last = length - 1;
        if (last <= -1) goto L33;
        for (;;) {
            s32 lastChar = (s8)nextAnimNameTop[last];
            if (lastChar > 32 && lastChar != 0x7F) goto L33;
            ((char*)nextAnimNameTop)[last] = 0;
            last--;
            if (last <= -1) goto L33;
        }
    }
L40:;
    blendFrame = -1;
    field<s32>(nextBlendFrame, 0x0) = -1;
    DemoAnimKind kind = setting->mKind;
    if (kind != cDemoAnimKind_Visibility && kind != cDemoAnimKind_Material) {
        blendFrame = 0xA;
        field<s32>(nextBlendFrame, 0x0) = 0xA;
    }
    if (token->mIndex < end->mIndex) {
        sead::FixedSafeString<30> value;
        token->getAndForward(&value);
        const char* valueTop = value.cstr();
        for (s32 valueLength = 0; valueLength <= 0x40000; valueLength++) {
            if (valueTop[valueLength] == 0) {
                if (valueLength > 0x40000 || valueLength == 0) break;
                s32 lastValue = valueLength - 1;
                if (lastValue <= -1) break;
                for (;;) {
                    s32 lastValueChar = (s8)valueTop[lastValue];
                    if (lastValueChar > 32 && lastValueChar != 0x7F) goto L75;
                    ((char*)valueTop)[lastValue] = 0;
                    lastValue--;
                    if (lastValue <= -1) goto L75;
                }
            }
        }
    L75:;
        if (*value.mStringTop == 0) {
            DemoAnimKind kind2 = setting->mKind;
            if (kind2 == cDemoAnimKind_Visibility || kind2 == cDemoAnimKind_Material) blendFrame = -1;
        } else {
            parseS32(&blendFrame, value, -1);
            if (blendFrame == -1 && setting->mKind == cDemoAnimKind_Material) {
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if (sPlayerMgr2) {
                    s32 itemLevel = sPlayerMgr2->getItemLevel(0x1F);
                    if (itemLevel == 3) {
                        clothesFrame = 1;
                    } else {
                        if (itemLevel != 4) goto L9A;
                        clothesFrame = 2;
                    }
                    blendFrame = clothesFrame;
                    goto L9D;
                }
            L9A:;
                blendFrame = 0;
            }
        }
    L9D:;
        if (token->mIndex < end->mIndex) {
            token->getAndForward(&value);
            if (*value.mStringTop == 0) {
                DemoAnimKind nextKind = setting->mNextKind;
                if (nextKind == cDemoAnimKind_Visibility || nextKind == cDemoAnimKind_Material) field<s32>(nextBlendFrame, 0x0) = -1;
            } else {
                parseS32((s32*)nextBlendFrame, value, -1);
            }
        }
    }
    setting->mBlendFrame = blendFrame;
    setting->mNextBlendFrame = field<s32>(nextBlendFrame, 0x0);
}

void DemoMgr::readSetLightPosBg(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    readSetLightPosCommon(script, token, end, cDemoLightKind_Background);
}

void DemoMgr::readChangeFogColor(DemoScript* script, sead::TokenIterator* token)
{
    u32 red;
    u32 green;
    u32 blue;
    s32 frameNum[2];
    sead::FixedSafeString<16> text;
    token->getAndForward(&text);
    parseS32((s32*)frameNum, text, -1);
    token->getAndForward(&text);
    parseU32(&red, text, -1);
    token->getAndForward(&text);
    parseU32(&green, text, -1);
    token->getAndForward(&text);
    parseU32(&blue, text, -1);
    sead::Heap* heap = mHeap;
    s32 color = ((green << 8 & 0xFF00 | ((u8)red | (s32)token & ~0xFF) & ~0xFF00) & ~0xFF0000 | blue << 16 & 0xFF0000) & 0xFFFFFF | (s32)0xFF000000;
    s32 previousHeap = 1;
    if (heap) previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    void* command = operator new(0x14);
    if (command) {
        f32 x21 = field<f32>(frameNum, 0x0);
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x32;
        field<s32>(command, 0x0) = (s32)data_006E99EC;
        field<f32>(command, 0xC) = x21;
        field<s32>(command, 0x10) = color << 0x18 | (u32)(color << 16) >> 0x18 << 16 | (u32)(color << 8) >> 0x18 << 8 | (u32)color >> 0x18;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSetStereoParam(DemoScript* script, sead::TokenIterator* token)
{
    f32 levelDistance;
    s32 factor[2];
    s32 isOn[3];
    s32 previousHeap;
    sead::FixedSafeString<16> distanceText;
    token->getAndForward(&distanceText);
    parseF32(&levelDistance, distanceText);
    sead::FixedSafeString<16> factorText;
    token->getAndForward(&factorText);
    parseF32((f32*)factor, factorText);
    sead::FixedSafeString<16> isOnText;
    token->getAndForward(&isOnText);
    parseU32((u32*)isOn, isOnText, -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x18);
    if (command) {
        s32 v10 = field<s32>(isOn, 0x0);
        f32 levelDistance2 = levelDistance;
        f32 x17 = field<f32>(factor, 0x0);
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 6;
        if (v10 != 0) v10 = 1;
        field<s32>(command, 0x0) = (s32)data_006E99F8;
        field<f32>(command, 0xC) = levelDistance2;
        field<f32>(command, 0x10) = x17;
        field<u8>(command, 0x14) = v10;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readSkyColorChange(DemoScript* script, sead::TokenIterator* token)
{
    s32 frameNum;
    sead::Heap* previousHeap;
    sead::FixedSafeString<32> modelName;
    token->getAndForward(&modelName);
    sead::FixedSafeString<16> text;
    frameNum = 1;
    token->getAndForward(&text);
    if (*text.mStringTop != 0) parseS32(&frameNum, text, -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x3C);
    if (command) {
        f32 frameNum2 = flt(frameNum);
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x30;
        field<s32>(command, 0x0) = (s32)data_006E9A04;
        new ((u8*)command + 0xC) sead::BufferedSafeString((char*)((u8*)command + 0x18), 32);
        s32 nameField = (s32)((u8*)command + 0xC);
        field<s32>(command, 0xC) = (s32)data_006F6BB8;
        copyText_00689894((sead::BufferedSafeString*)((u8*)command + 0xC), modelName, -1);
        field<s32>(nameField, 0x0) = (s32)data_006F5BF8;
        command = (void*)(nameField - 0xC);
        field<f32>(nameField, 0x2C) = frameNum2;
    }
    mCommands.insert(0, command);
    sead::Heap* heap3 = previousHeap;
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
}

void DemoMgr::readCreateFlatActor(DemoScript* script, sead::TokenIterator* token)
{
    s32 b144[68];
    s32 paintingIndex;
    DemoPainting* demoPainting;
    new ((void*)((s32)b144 + 0xE0)) sead::BufferedSafeString((char*)((s32)b144 + 0xEC), 16);
    field<u8>(field<s32>(b144, 0xE4), 0x0) = 0;
    field<s32>(b144, 0xE0) = (s32)data_006F5B94;
    token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0xE0));
    s32 actorIndex = script->findActor(*(sead::SafeString*)((s32)b144 + 0xE0));
    field<s32>(b144, 0xA4) = actorIndex;
    if (actorIndex >= 0) {
        field<s32>(b144, 0xC0) = (s32)"Link";
        bool isLinkActor = isEqual(*(sead::SafeString*)((s32)b144 + 0xE0), "Link");
        if (isLinkActor) {
            bool isLinkTaken = isEqual(script->mPaintingNames.mNames[3], "Link");
            if (isLinkTaken) return;
            copyText_00689894(&script->mPaintingNames.mNames[3], *(sead::SafeString*)((s32)b144 + 0xE0), -1);
        } else {
            s32 i = 0;
            if (script->mPaintingNames.mNum > 0) {
                for (;;) {
                    sead::FixedSafeString<16>* fixedSafeString = &script->mPaintingNames.mNames[i];
                    do {
                        bool isSame = isEqual(*(sead::SafeString*)((s32)b144 + 0xE0), *fixedSafeString);
                        if (isSame) return;
                        i++;
                        if (script->mPaintingNames.mNum <= i) goto L44;
                        fixedSafeString = &script->mPaintingNames.mNames[0];
                    } while ((u32)i >= 4);
                }
            }
        L44:;
            s32 num = script->mPaintingNames.mNum;
            copyText_00689894(&script->mPaintingNames.mNames[safeIndex(num, 4)], *(sead::SafeString*)((s32)b144 + 0xE0), -1);
            script->mPaintingNames.mNum++;
        }
        new (b144) sead::BufferedSafeString((char*)((s32)b144 + 0xC), 64);
        field<u8>(field<s32>(b144, 0x4), 0x0) = 0;
        field<s32>(b144, 0x0) = (s32)data_006F5C98;
        token->getAndForward((sead::BufferedSafeString*)b144);
        new ((void*)((s32)b144 + 0x4C)) sead::BufferedSafeString((char*)((s32)b144 + 0x58), 0x18);
        field<u8>(field<s32>(b144, 0x50), 0x0) = 0;
        field<s32>(b144, 0x4C) = (s32)data_006F5BBC;
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x4C));
        s32 isLink = isEqual(*(sead::SafeString*)((s32)b144 + 0xE0), "Link");
        if (isLink == 0) {
            s32 foundIndex = script->mPaintingNames.find(*(sead::SafeString*)((s32)b144 + 0xE0));
            paintingIndex = foundIndex;
            if ((u32)foundIndex >= 3) return;
            demoPainting = &mPaintingBuffer[paintingIndex];
        } else {
            paintingIndex = 3;
            demoPainting = &mLinkPainting;
            u8 v21 = field<u8>(field<s32>(b144, 0x50), 0x0);
            if (field<u8>(field<s32>(b144, 0x4), 0x0) == 0) {
                if (v21 != 0) return;
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if (sPlayerMgr2) {
                    s32 itemLevel = sPlayerMgr2->getItemLevel(0x1F);
                    if (itemLevel == 3) {
                        copyText_00689894((sead::BufferedSafeString*)b144, "Actor/FlatLinkLv2.bch", -1);
                    } else if (itemLevel == 4) {
                        copyText_00689894((sead::BufferedSafeString*)b144, "Actor/FlatLinkLv3.bch", -1);
                    } else {
                        copyText_00689894((sead::BufferedSafeString*)b144, "Actor/FlatLinkLv1.bch", -1);
                    }
                    field<s32>(b144, 0xC0) = (s32)"FlatLinkSide";
                    copyText_00689894((sead::BufferedSafeString*)((s32)b144 + 0x4C), "FlatLinkSide", -1);
                }
            } else if (v21 == 0) {
                return;
            }
        }
        field<f32>(b144, 0xFC) = 0.0f;
        field<f32>(b144, 0x100) = 0.0f;
        field<f32>(b144, 0x104) = 0.0f;
        new ((void*)((s32)b144 + 0x70)) sead::BufferedSafeString((char*)((s32)b144 + 0x7C), 16);
        field<u8>(field<s32>(b144, 0x74), 0x0) = 0;
        field<s32>(b144, 0x70) = (s32)data_006F5B94;
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x70));
        parseF32((f32*)((s32)b144 + 0xFC), *(sead::SafeString*)((s32)b144 + 0x70));
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x70));
        parseF32((f32*)((s32)b144 + 0x100), *(sead::SafeString*)((s32)b144 + 0x70));
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x70));
        parseF32((f32*)((s32)b144 + 0x104), *(sead::SafeString*)((s32)b144 + 0x70));
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x70));
        parseF32((f32*)((s32)b144 + 0x94), *(sead::SafeString*)((s32)b144 + 0x70));
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x70));
        parseF32((f32*)((s32)b144 + 0x98), *(sead::SafeString*)((s32)b144 + 0x70));
        token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0x70));
        parseF32((f32*)((s32)b144 + 0xA0), *(sead::SafeString*)((s32)b144 + 0x70));
        bool isCreated = demoPainting->create(*(sead::SafeString*)b144, *(sead::SafeString*)((s32)b144 + 0x4C), field<s32>(b144, 0xA4), field<f32>(b144, 0x94), field<f32>(b144, 0x98), field<f32>(b144, 0xA0), (sead::Vector3f*)((s32)b144 + 0xFC));
        if (isCreated) {
            DemoPainting** paintingSlot = &mPaintings[0];
            if (isLink != 0) {
                paintingSlot[3] = demoPainting;
            } else {
                s32 paintingNum = mPaintingNum;
                if ((u32)paintingNum < 4) paintingSlot = &paintingSlot[paintingNum];
                *paintingSlot = demoPainting;
                mPaintingNum++;
            }
            ModelResource* resource = demoPainting->mResource;
            new ((void*)((s32)b144 + 0xB4)) sead::BufferedSafeString((char*)((s32)b144 + 0xC0), 0x1E);
            field<u8>(field<s32>(b144, 0xB8), 0x0) = 0;
            field<s32>(b144, 0xB4) = (s32)data_006F5BE4;
            token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0xB4));
            DemoAnimList* demoAnimList = &script->mPaintingAnims[safeIndex(paintingIndex, 4)];
            demoAnimList->mResource = resource;
            demoAnimList->add(*(sead::SafeString*)((s32)b144 + 0xB4), NULL);
            token->getAndForward((sead::BufferedSafeString*)((s32)b144 + 0xB4));
            const char* animNameChars = ((sead::SafeString*)((s32)b144 + 0xB4))->cstr();
            s32 j = 0;
            while (animNameChars[j] != 0) {
                j++;
                if (j <= 0x40000) continue;
            L14A:;
                DemoAnimList* demoAnimList2 = &script->mPaintingMaterialAnims[safeIndex(paintingIndex, 4)];
                demoAnimList2->mResource = resource;
                demoAnimList2->add(*(sead::SafeString*)((s32)b144 + 0xB4), NULL);
                return;
            }
            if (j > 0x40000 || j == 0) goto L14A;
            s32 last = j - 1;
            if (last <= -1) goto L14A;
            for (;;) {
                s32 animNameChar = (s8)animNameChars[last];
                if (animNameChar > 32 && animNameChar != 0x7F) goto L14A;
                ((char*)animNameChars)[last] = 0;
                last--;
                if (last <= -1) goto L14A;
            }
        }
    }
}
