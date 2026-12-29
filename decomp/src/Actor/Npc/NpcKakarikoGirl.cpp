#include "Actor/Npc/NpcKakarikoGirl.hpp"

#include "Actor/Npc/NpcStateBaseTypes.hpp"
#include "Types.hpp"

bool NpcKakarikoGirl::updateTalkAction(s32 action)
{
    if (action == 0) mNpcFlags |= 16;
    return true;
}

NpcKakarikoGirl::~NpcKakarikoGirl()
{

}

void NpcKakarikoGirl::onTalkEnd()
{
    mNpcFlags &= ~16;
    NpcStateBase::onTalkEnd();
}
