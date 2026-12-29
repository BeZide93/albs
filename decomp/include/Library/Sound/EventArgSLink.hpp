#pragma once


namespace nw { namespace snd { class SoundHandle; } }
namespace xlink { class EventArgSLink; }
namespace xlink { class EventSLink; }
namespace xlink { class LocatorSLink; }
namespace xlink { class UserInstanceSLink; }

// 0x10 bytes, as far as is known
class xlink::EventArgSLink
{
public:
    xlink::LocatorSLink* mLocator; // 0
    xlink::UserInstanceSLink* mUser; // 4
    nw::snd::SoundHandle* mSoundHandle; // 8
    xlink::EventSLink* mEvent; // C
};
