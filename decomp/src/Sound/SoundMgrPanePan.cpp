#include "Library/LayoutPane.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

f32 SoundMgr::getPanePan(nw::lyt::Pane* pane)
{
    nw::lyt::Pane* parent = pane->mParent;
    f32 positionX = pane->mTranslate.x;
    if (parent) positionX = parent->mTranslate.x + positionX;
    f32 pan = positionX * 0.0025f;
    if (pan < -0.6f) {
        pan = -0.6f;
    } else if (pan > 0.6f) {
        pan = 0.6f;
    }
    return pan;
}
