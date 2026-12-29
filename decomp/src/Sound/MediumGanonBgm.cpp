#include "Sound/MediumGanonBgm.hpp"

#include "Sound/SequenceSoundHandleDetach.hpp"

void setMediumGanonBgmInWall()
{
    nw::snd::SequenceSoundHandle::writeGlobalVariable(5, 2);
}
