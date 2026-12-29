#include "Raw.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::invalidateData(void* start, void* end)
{
    if (!mIsActive) return;
    s32 i = 0;
    for (;;) {
        nw::snd::internal::driver::SequenceTrack* tracks = mTracks[i];
        if (tracks) {
            u8* baseAddress = tracks->mBaseAddress;
            if ((u32)start <= (u32)baseAddress && (u32)baseAddress <= (u32)end) {
                finalize();
                break;
            }
        }
        do {
            i++;
            if (i >= 16) goto L1C;
        } while (i > 0xF);
    }
L1C:;
    for (s32 j = 0; (u32)j < 4; j++) {
        s32 v3 = (s32)((u8*)this + j * 12);
        nw::snd::internal::BankFileReader* bankFileReader = (nw::snd::internal::BankFileReader*)field<s32>(v3, 0x134);
        if ((u32)start <= (u32)bankFileReader && (u32)bankFileReader <= (u32)end) {
            bankFileReader = (nw::snd::internal::BankFileReader*)(v3 + 0x134);
            bankFileReader->finalize();
        }
    }
}
