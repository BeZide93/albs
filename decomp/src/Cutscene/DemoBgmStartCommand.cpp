#include "Cutscene/DemoBgmStartCommand.hpp"

#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Also gets the next piece of the archive ready if it is of the cutscene that follows.
void SoundMgr::playDemoBgm(const sead::SafeString& name, s32 fadeFrames)
{
    s32 tail[2];
    s32 demoName[7];
    s32 m;
    s32 isEqual;
    if (DemoMgr::isDemoStage()) {
        if (fadeFrames > 0) mBgmMgr->stopAll(fadeFrames);
        mBgmMgr->playNow(name);
        const char* nameText = name.cstr();
        s32 nextId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(nameText) + 1;
        sead::FixedSafeString<64> nextName;
        field<s32>(demoName, 0x4) = (s32)demoName + 0xC;
        field<s32>(demoName, 0x8) = 16;
        s32 demoNameLength = 0;
        field<u8>(demoName, 0x1B) = demoNameLength;
        field<u8>(demoName, 0xC) = demoNameLength;
        field<s32>(demoName, 0x0) = (s32)data_006F5B94;
        nextName.format(sSoundMgr->mPlayer->mDataMgr->getArchive()->getItemLabel(nextId));
        ((sead::BufferedSafeString*)demoName)->format("Demo%d", sStageMgr->mLocation.mStage + 1);
        const char* nextText = nextName.cstr();
        s32 i = 0;
        while (nextText[i] != 0) {
            i++;
            if (i <= 0x40000) continue;
        L4A:;
            i = demoNameLength;
        L4B:;
            const char* demoText = ((sead::SafeString*)demoName)->cstr();
            for (s32 j = 0; j <= 0x40000; j++) {
                if (demoText[j] == 0) {
                    if (j > 0x40000) break;
                    demoNameLength = j;
                    break;
                }
            }
            s32 lastStart = i - demoNameLength;
            s32 k = 0;
            if (i - demoNameLength < 0) return;
            for (;;) {
                new (((sead::SafeString*)tail)) sead::SafeString(&nextName.mStringTop[k]);
                s32 length = demoNameLength;
                ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)tail));
                const char* tailText = ((sead::SafeString*)tail)->cstr();
                const char* demoText2 = ((sead::SafeString*)demoName)->cstr();
                if (tailText != demoText2) {
                    if (length > 0x40000) {
                        length = 0x40000;
                        m = 0;
                    } else {
                        m = 0;
                        if (length <= 0) goto L89;
                    }
                    const char* stringTop = ((sead::SafeString*)tail)->mStringTop;
                    for (;;) {
                        s32 tailChar = (s8)stringTop[m];
                        if (tailChar == 0 && demoText2[m] == 0) goto L89;
                        if (tailChar == 0) break;
                        s32 demoChar = (s8)demoText2[m];
                        if (demoChar == 0 || tailChar != demoChar) break;
                        m++;
                        if (m >= length) goto L89;
                    }
                    isEqual = 0;
                    goto L8C;
                }
            L89:;
                isEqual = 1;
            L8C:;
                if (isEqual != 0) break;
                k++;
                if (lastStart < k) return;
            }
            if (k == -1) return;
            mBgmMgr->prepare(nextName);
            return;
        }
        if (i <= 0x40000) goto L4B;
        goto L4A;
    }
}

void DemoBgmStartCommand::execute(DemoMgr* demoMgr)
{
    sSoundMgr->playDemoBgm(mName, mFadeOutFrames);
}
