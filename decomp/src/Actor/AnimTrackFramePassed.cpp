#include "Actor/Object/MapSagesPlace.hpp"
#include "Types.hpp"

bool AnimTrack::isFramePassed(f32 frame, f32 current, f32 previous, f32 end)
{
    if (!(previous <= current)) {
        if (!(end <= previous)) {
            if ((!(frame > previous) || !(frame <= end)) && (!(frame >= 0.0f) || !(frame <= current))) return false;
        } else if (!(frame >= 0.0f) || !(frame <= current)) {
            return false;
        }
    } else if (!(previous < frame) || !(current >= frame)) {
        return false;
    }
    return true;
}
