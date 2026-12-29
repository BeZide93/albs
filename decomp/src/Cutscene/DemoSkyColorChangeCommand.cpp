#include "Cutscene/DemoSkyColorChangeCommand.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern u8 data_006F64DC[];
extern sead::SafeString* data_00726718;
extern s32 data_0072671C;

void MapLoruleCastle::startChangeSky(s32 frameNum)
{
    mFrameNum = frameNum;
    mStateMachine.change(cState_ChangeSky);
}

void DemoSkyColorChangeCommand::execute(DemoMgr* demoMgr)
{
    ActorMgr* castle;
    s32 frameNum = mFrameNum;
    ActorMgr** p = &sActorMgr;
    ActorMgr* actorMgr = *p;
    if (actorMgr) {
        p = (ActorMgr**)actorMgr->findNextActor(cActorId_MapLoruleCastle, actorMgr->mTable.mActors);
        ActorMgr** iterator = p;
        ActorBase** end = actorMgr->mTable.mEnd;
        if ((s32)p != (s32)end) {
            for (;;) {
                castle = *iterator;
                p = (ActorMgr**)data_00726718;
                if (((s32)p & 1) == 0) {
                    p = (ActorMgr**)__cxa_guard_acquire((s32*)&data_00726718);
                    if (p) {
                        data_0072671C = (s32)data_006F64DC;
                        p = (ActorMgr**)&data_00726718;
                    }
                }
                if (castle) {
                    p = (ActorMgr**)vcall<s32>(castle, 0x0, (s32)&data_0072671C);
                    if (p) goto L2C;
                }
                castle = NULL;
            L2C:;
                if (castle) {
                    if (*mModelName.mStringTop == 0) break;
                    p = (ActorMgr**)field<s32>(*iterator, 0x2C0);
                    if (p) {
                        p = (ActorMgr**)isEqual(*(sead::SafeString*)p, mModelName);
                        if (p) break;
                    }
                }
                iterator = &iterator[1];
                if ((s32)iterator == (s32)end) return;
            }
            ((MapLoruleCastle*)castle)->startChangeSky(frameNum);
        }
    }
}
