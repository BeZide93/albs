#include "Sound/SoundArchiveBankInfo.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Raw.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

nw::lyt::AnimTransformBasic* nw::lyt::AnimPaneTree::bind(GameLayout* layout, nw::lyt::Pane* pane, nw::lyt::ResourceAccessor* accessor)
{
    nw::lyt::AnimTransformBasic* anim = layout->createAnimTransform();
    anim->setResource(mResource.mInfo, accessor, mLinkNum);
    void* paneContent = mPaneContent;
    if (paneContent) {
        u16 linkNum = anim->mLinkNum;
        if (anim->mLinkNumMax > linkNum) {
            void* links = anim->mLinks;
            anim->mLinkNum = linkNum + 1;
            s32 link = (s32)((u8*)links + linkNum * 8);
            field<s32>(link, 0x4) = (s32)paneContent;
            field<s32>(link, 0x0) = (s32)pane;
        }
    }
    s32 materialNum = pane->getMaterialNum();
    u8 animMaterialNum = mMaterialNum;
    s32 i = 0;
    if (animMaterialNum <= materialNum) materialNum = animMaterialNum;
    s32 boundNum = (u8)materialNum;
    if (boundNum != 0) {
        do {
            s32 contentSlot = (s32)((u8*)this + i * 4);
            if (field<s32>(contentSlot, 0x14) != 0) {
                nw::lyt::Material* material = pane->getMaterial(i);
                anim->bindMaterial(material, (nw::lyt::ResAnimationContent*)field<s32>(contentSlot, 0x14));
            }
            i++;
        } while ((u32)i < (u32)boundNum);
    }
    return anim;
}

bool nw::snd::SoundArchive::isAvailable()
{
    s32 fileReader = (s32)mFileReader;
    if (fileReader != 0) fileReader = 1;
    return fileReader;
}

bool nw::snd::SoundArchive::readBankInfo(u32 bankId, void* info)
{
    s32 result;
    s32 isRead = mFileReader->readBankInfo(bankId, (u32*)info);
    if (isRead != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readBankInfo(bankId, info);
            result = 1;
            return result;
        }
    }
    result = isRead;
    return result;
}
