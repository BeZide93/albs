#include "Cutscene/DemoMgrRead4.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapDungeon.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CompareText.hpp"
#include "Library/StringParse.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern u8 data_006E5F60[];
extern u8 data_006E5F6C[];

// Looks for the map's part by the name of its model.
void DemoMgr::setMapVisible(DemoMgr* mgr, const sead::SafeString& modelName, bool isVisible)
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        if (actors != end) {
            for (;;) {
                ActorBase* actors2 = *actors;
                if (actors2) {
                    sead::SafeString* modelName2 = actors2->mModelName;
                    if (modelName2 && isEqual(*modelName2, modelName)) {
                        s32 actorId = ((Actor*)*actors)->getActorId();
                        if (actorId == cActorId_MapField) break;
                        s32 actorId2 = ((Actor*)*actors)->getActorId();
                        if (actorId2 == cActorId_MapLoruleCastle) break;
                        s32 actorId3 = ((Actor*)*actors)->getActorId();
                        if (actorId3 == cActorId_MapDungeon) {
                            MapDungeon* mapDungeon = sead::DynamicCast<MapDungeon>(*actors);
                            MapDungeon* mapDungeon2 = mapDungeon ? mapDungeon : mapDungeon;
                            if (!mapDungeon2) return;
                            mapDungeon2->setVisible(isVisible);
                            return;
                        }
                        s32 actorId4 = ((Actor*)*actors)->getActorId();
                        if (actorId4 != cActorId_MapFixed) {
                            s32 actorId5 = ((Actor*)*actors)->getActorId();
                            if (actorId5 != cActorId_MapPartsFixed) goto L92;
                        }
                        ActorBase* actors3 = *actors;
                        MapFixed* mapFixed = sead::DynamicCast<MapFixed>(actors3);
                        if (!mapFixed) return;
                        mapFixed->setVisible(isVisible);
                        return;
                    }
                }
            L92:;
                actors = &actors[1];
                if (actors == end) return;
            }
            MapField* mapField = sead::DynamicCast<MapField>(*actors);
            MapField* mapField2 = mapField ? mapField : mapField;
            if (mapField2) mapField2->setVisible(isVisible);
        }
    }
}

void DemoMgr::readBgmFinish(DemoScript* script, sead::TokenIterator* token)
{
    s32 text[3];
    s32 b24[3];
    u32 fadeOutFrames;
    s32 previousHeap;
    new (((sead::SafeString*)text)) sead::BufferedSafeString((char*)b24, 0xA);
    *((char*)((sead::SafeString*)text)->mStringTop) = 0;
    field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F5B58;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseU32(&fadeOutFrames, (*(sead::SafeString*)text), -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(16);
    if (command) {
        s32 fadeOutFrames2 = fadeOutFrames;
        field<s32>(command, 0x4) = script->mFrame;
        field<s32>(command, 0x8) = 0x29;
        field<s32>(command, 0x0) = (s32)data_006E5F60;
        field<s32>(command, 0xC) = fadeOutFrames2;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void DemoMgr::readStartFade(DemoScript* script, sead::TokenIterator* token)
{
    s32 text[3];
    s32 b54[3];
    s32 fadeInFrames;
    s32 holdFrames;
    s32 fadeOutFrames[2];
    s32 isBlack;
    s32 previousHeap;
    new (((sead::SafeString*)text)) sead::BufferedSafeString((char*)b54, 0xA);
    *((char*)((sead::SafeString*)text)->mStringTop) = 0;
    field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F5B58;
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    if (!isEqual((*(sead::SafeString*)text), "black") && !isEqual((*(sead::SafeString*)text), "BLACK") && !isEqual((*(sead::SafeString*)text), "Black")) {
        isBlack = 0;
    } else {
        isBlack = 1;
    }
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseS32(&fadeInFrames, (*(sead::SafeString*)text), -1);
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseS32(&holdFrames, (*(sead::SafeString*)text), -1);
    token->getAndForward((sead::BufferedSafeString*)((sead::SafeString*)text));
    parseS32((s32*)fadeOutFrames, (*(sead::SafeString*)text), -1);
    sead::Heap* heap = mHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* command = operator new(0x1C);
    if (command) {
        f32 fadeInFrames2 = flt(fadeInFrames);
        f32 holdFrames2 = flt(holdFrames);
        f32 x29 = field<f32>(fadeOutFrames, 0x0);
        field<f32>(command, 0x4) = flt(script->mFrame);
        field<s32>(command, 0x8) = 0x2C;
        field<s32>(command, 0x0) = (s32)data_006E5F6C;
        field<f32>(command, 0xC) = fadeInFrames2;
        field<f32>(command, 0x10) = holdFrames2;
        field<f32>(command, 0x14) = x29;
        field<u8>(command, 0x18) = isBlack;
    }
    mCommands.insert(0, command);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

// The word is known, but nothing is read: waiting is done by other words.
void DemoMgr::readWaitFrame()
{

}
