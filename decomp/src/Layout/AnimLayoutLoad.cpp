#include "Layout/AnimLayoutLoad.hpp"

#include "Actor/Actor.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/AutoScaleTextBoxFit.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/PaneTraverse.hpp"
#include "Library/CompareText.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void func_00168204();
extern s32 data_0070B8B0;
extern u8 data_0070B8B4[];

void AnimLayout::load(const sead::SafeString& name, LayoutTextSearcher* textSearcher)
{
    s32 be0[6];
    MessageInfo messageInfo;
    s32 bb8[35];
    s32 v13;
    bool message;
    mName.copy(name);
    void* p2 = operator new(0x34);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x8) = 0;
        field<s32>(p2, 0xC) = 0;
        field<s32>(p2, 0x10) = 0;
        field<s32>(p2, 0x14) = 0;
        field<s32>(p2, 0x18) = 0;
        field<s32>(p2, 0x1C) = 0;
        field<s32>(p2, 0x20) = 0;
        field<s32>(p2, 0x24) = 0;
        field<s32>(p2, 0x28) = 0;
        field<s32>(p2, 0x2C) = 0;
        field<s32>(p2, 0x30) = 0;
        new (p2) GameLayout();
    }
    mLayout = (GameLayout*)p2;
    LayoutArchiveMgr* sLayoutArchiveMgr2 = sLayoutArchiveMgr;
    new (bb8) sead::FormatFixedSafeString<128>("%s.bflyt", (s32)name.cstr());
    void* p4 = sLayoutArchiveMgr2->mLoadedAccessor.getResource(0x626C7974, ((sead::SafeString*)bb8)->cstr(), NULL);
    LayoutTextSearcher defaultTextSearcher;
    if (!textSearcher) textSearcher = &defaultTextSearcher;
    mLayout->build(p4, &sLayoutArchiveMgr2->mLoadedAccessor, NULL, textSearcher);
    nw::lyt::Pane* rootPane = mLayout->mRootPane;
    if (rootPane) {
        do {
            if (rootPane) {
                s32 runtimeTypeInfo = rootPane->getRuntimeTypeInfo();
                for (;;) {
                    s32 v6 = runtimeTypeInfo;
                    if ((u32)v6 == (u32)(s32)&sGameTextBoxTypeInfo) break;
                    runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
                    if (runtimeTypeInfo == 0) goto L9B;
                }
                nw::lyt::Pane* pane = rootPane;
                if (pane) {
                    ((GameTextBox*)rootPane)->readUserData();
                    if (field<u8>(pane, 0x148) == 0 || field<s32>(pane, 0xA8) == 0 || ((s32)pane != -0x99 && pane->mUserData[0] == 64)) goto LA7;
                    messageInfo.mText = NULL;
                    messageInfo.mFile = NULL;
                    messageInfo.mIndex = -1;
                    messageInfo.mSize = 0;
                    s32 v12 = field<s32>(pane, 0xA8);
                    field<s32>(be0, 0x4) = v12;
                    if (field<u8>(field<s32>(be0, 0x4), 0x0) != 0) {
                        const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v12))->cstr();
                        s32 i = 0;
                        while (p5[i] != 0) {
                            i++;
                            if (i <= 0x40000) continue;
                        LB3:;
                            v13 = field<s32>(be0, 0x4);
                        LB6:;
                            if (field<u8>(v13, 0x0) == 64) goto LC2;
                            MessageMgr* sMessageMgr2 = sMessageMgr;
                            if (!sMessageMgr2) goto LC2;
                            message = sMessageMgr2->getMessage(&messageInfo, name, (const char*)v12);
                            goto LC3;
                        }
                        if (i > 0x40000 || i >= 0) goto LB3;
                        v13 = (s32)data_006C57E0;
                        goto LB6;
                    }
                LC2:;
                    message = false;
                LC3:;
                    if (!message) goto LA7;
                    ((GameTextBox*)pane)->fitText((TextSpan*)&messageInfo);
                    goto LA7;
                }
            }
        L9B:;
            if (rootPane) {
                s32 runtimeTypeInfo7 = rootPane->getRuntimeTypeInfo();
                for (;;) {
                    s32 v7 = runtimeTypeInfo7;
                    if ((u32)v7 == (u32)(s32)&sPictureTypeInfo) break;
                    runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
                    if (runtimeTypeInfo7 == 0) goto LA7;
                }
                nw::lyt::Pane* pane2 = rootPane;
                if (pane2) localizePicture(pane2);
            }
        LA7:;
            rootPane = getNextPane(rootPane);
        } while (rootPane);
    }
}

void AnimLayout::createTracks(s32 num)
{
    if (num > 0) {
        void* p = operator new[](num * 7 << 3, NULL, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_00168204, 0x38, num);
        if (p) {
            mTracks = (AnimLayoutTrack*)p;
            mTrackNum = num;
        }
    }
    s32 i = 0;
    if (num > 0) {
        do {
            s32 trackNum = mTrackNum;
            s32* p3 = &mTrackNum;
            s32 v3 = trackNum;
            s32 v4 = i;
            if ((u32)v3 > (u32)v4) {
                trackNum = p3[1];
                p3 = (s32*)(i * 7);
            }
            i++;
            field<s32>((u32)v3 > (u32)v4 ? trackNum + ((s32)p3 << 3) : p3[1], 0x10) = 0;
        } while (i < num);
    }
}

// Loads the picture of the chosen language if the pane's user data says "Localize".
void AnimLayout::localizePicture(nw::lyt::Pane* picture)
{
    s32 folder[19];
    s32 ba0[22];
    nw::lyt::TextureInfo texture;
    GameResource* memory;
    if ((data_0070B8B0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070B8B0) != 0) new ((void*)data_0070B8B4) sead::SafeString("Localize");
    if (((sead::SafeString*)data_0070B8B4)->isEqual(&picture->mUserData[0])) {
        memory = (GameResource*)1;
    } else {
        memory = NULL;
    }
    if (memory) {
        const char* pictureName = (const char*)data_006C57E0;
        new ((void*)((s32)ba0 + 0x14)) sead::SafeString(pictureName);
        field<s32>(ba0, 0x1C) = 0;
        field<s32>(ba0, 0x24) = 32;
        field<s32>(ba0, 0x20) = 0;
        field<s32>(ba0, 0x30) = 0;
        field<s32>(ba0, 0x34) = 0;
        field<s32>(ba0, 0x44) = (s32)"World";
        field<u8>(ba0, 0x48) = 7;
        field<u8>(ba0, 0x49) = 4;
        field<u8>(ba0, 0x4B) = 1;
        field<u8>(ba0, 0x4A) = 0xC;
        field<s32>(ba0, 0x2C) = 0;
        field<s32>(ba0, 0x38) = 0;
        field<s32>(ba0, 0x3C) = 0;
        field<s32>(ba0, 0x40) = (s32)data_006F5988;
        field<u8>(ba0, 0x4C) = 1;
        field<s32>(ba0, 0x28) = 128;
        const char* p2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&picture->mName[0]))->cstr();
        for (s32 i = 0; i <= 0x40000; i++) {
            if (p2[i] == 0) {
                if (i > 0x40000 || 2 > i) break;
                pictureName = &p2[2];
                break;
            }
        }
        field<s32>(ba0, 0x8) = (s32)data_006F6C44;
        sead::FixedSafeString<64> fileName(pictureName);
        s32 v2 = 2;
        field<s32>(ba0, 0xC) = (s32)data_006F5C98;
        const char* p3 = fileName.cstr();
        s32 j = 0;
        while (p3[j] != 0) {
            j++;
            if (j <= 0x40000) continue;
        LA8:;
            j = 0;
        LAC:;
            v2 = j;
        LAD:;
            ((char*)p3)[j + v2 * -1] = 0;
            const char* stringTop = fileName.mStringTop;
            s32 v3 = fileName.calcLength();
            s32 v4 = v3;
            if (v4 < 0) v4 = 0;
            s32 v5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("00.bflim"))->calcLength();
            s32 v6 = fileName.mBufferSize - v4;
            if (v6 <= v5) v5 = v6 - 1;
            if (v5 > 0) {
                field<s32>(ba0, 0x50) = (s32)&stringTop[v4];
                const char* p4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("00.bflim"))->cstr();
                memcpy((void*)field<s32>(ba0, 0x50), (void*)p4, v5);
                s32 v9 = v4 + v5;
                if (v9 > v3) ((char*)stringTop)[v9] = 0;
            }
            field<s32>(ba0, 0x18) = (s32)fileName.mStringTop;
            const char* stringTop2 = sSceneMgr->mSettings.mLanguageFolder.mStringTop;
            field<s32>(folder, 0x4) = (s32)folder + 0xC;
            field<s32>(folder, 0x8) = 64;
            field<u8>(folder, 0x4B) = 0;
            field<s32>(folder, 0x0) = field<s32>(ba0, 0x8);
            ((sead::BufferedSafeString*)folder)->copy(stringTop2);
            field<s32>(folder, 0x0) = field<s32>(ba0, 0xC);
            ((sead::BufferedSafeString*)folder)->append("/Layout");
            field<s32>(ba0, 0x44) = field<s32>(folder, 0x4);
            memory = sGameResourceMgr->load((GameLoadArg*)((s32)ba0 + 0x14));
            if (!memory) return;
            texture.mTexture = 0;
            texture.mWidth = 0;
            texture.mHeight = 0;
            texture.mBufferWidth = 0;
            texture.mBufferHeight = 0;
            texture.mAddress = 0;
            texture.load(memory->mRawData, memory->mRawSize);
            nw::lyt::Material* material = picture->getMaterial(0);
            memory = (GameResource*)material->mMemory;
            ((nw::lyt::TexMap*)memory)->set(&texture);
            material->mFlags &= 0xFB;
            return;
        }
        if (j > 0x40000) goto LA8;
        if (j >= v2) goto LAD;
        goto LAC;
    }
}

void AnimLayout::setPaneVisible(nw::lyt::Pane* pane, s32 isVisible)
{
    if (pane) {
        u8 flags = pane->mFlags;
        s32 v = flags & 1;
        if (v != 0) v = 1;
        if (v != isVisible) {
            pane->mFlags = flags & 0xFE | isVisible;
            if (isVisible != 0) mFlags |= 2;
        }
    }
}
