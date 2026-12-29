#include "Collision/Material.hpp"
#include "Collision/MaterialTable.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SoundMgr::addShadowLinkMaterialToName(const sead::SafeString& name)
{
    s32 shadowLink = (s32)mShadowLink;
    if (shadowLink != 0) {
        const char* materialName_ = getMaterialName((Material)field<u8>(shadowLink, 0x392));
        if (materialName_) {
            sead::FixedSafeString<64> fullName;
            fullName.format("%s_%s", name.cstr(), materialName_);
            const char* fullText = fullName.cstr();
            if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(fullText) != -1) {
                ((sead::BufferedSafeString*)&name)->append("_", -1);
                ((sead::BufferedSafeString*)&name)->append(materialName_, -1);
                shadowLink = 1;
                return shadowLink;
            }
        }
        return false;
    }
    return shadowLink;
}
