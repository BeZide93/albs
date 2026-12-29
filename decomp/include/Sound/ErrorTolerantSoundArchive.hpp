#pragma once

#include "Sound/FileSoundArchive.hpp"

namespace nw { namespace snd { class ErrorTolerantSoundArchive; } }

// As RomSoundArchive, but an error while reading doesn't stop the game.
// 0x194 bytes, as far as is known
class nw::snd::ErrorTolerantSoundArchive : public nw::snd::FileSoundArchive
{
public:
    ErrorTolerantSoundArchive(); // 00408EA8
    ~ErrorTolerantSoundArchive(); // 00410F1C

};
