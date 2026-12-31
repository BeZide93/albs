#include "Actor/Object/TagEventTalk.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

void TagEventTalk::executeEvent()
{
    Event* current = sEventMgr->mCurrent;
    if (!current || current != &mAutoTalkEvent) {
        setFlag(1, true);
        mIsDead = true;
    }
}
