#include "Event/EventPlayerPlay.hpp"

#include "Actor/EventPlayer.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void func_0010DBB0()
{

}

// Plays the events of an animation's name: called when an animation starts and while it runs.
void EventPlayer::play(const sead::SafeString& name, f32 frame)
{
    playEvents(name, 0, frame);
}
