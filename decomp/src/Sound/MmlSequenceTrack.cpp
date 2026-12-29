#include "Sound/MmlParser.hpp"
#include "Sound/MmlSequenceTrack.hpp"
#include "Types.hpp"

nw::snd::internal::driver::MmlSequenceTrack::~MmlSequenceTrack()
{

}

nw::snd::internal::driver::MmlSequenceTrack::MmlSequenceTrack()
{

}

s32 nw::snd::internal::driver::MmlSequenceTrack::parse(bool doesNoteOn)
{
    return mParser->parse(this, doesNoteOn);
}
