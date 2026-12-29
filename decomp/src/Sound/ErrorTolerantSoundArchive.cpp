#include "Sound/ErrorTolerantSoundArchive.hpp"

#include "Sound/FileSoundArchive.hpp"

nw::snd::ErrorTolerantSoundArchive::ErrorTolerantSoundArchive()
    : nw::snd::FileSoundArchive(true)
{

}

nw::snd::ErrorTolerantSoundArchive::~ErrorTolerantSoundArchive()
{

}
