#include "Sound/AudioResourceLoaderPath.hpp"

#include "Sound/AudioArchiveKind.hpp"
#include "Sound/AudioResourceLoader.hpp"
#include "System/SafeString.hpp"

void sead::AudioResourceLoader::setPath(const sead::SafeString& path)
{
    mPath.mStringTop = path.mStringTop;
    mArchiveKind = cAudioArchiveKind_Rom;
}
