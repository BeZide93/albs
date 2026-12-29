#pragma once

#include "Sound/FileSoundArchive.hpp"

namespace nw { namespace snd { class RomSoundArchive; } }

// A sound archive in the game's own files, where an error while reading stops the game.
// 0x194 bytes, as far as is known
class nw::snd::RomSoundArchive : public nw::snd::FileSoundArchive
{
public:
    RomSoundArchive(); // 004091D8
    ~RomSoundArchive(); // 004091F4

};
