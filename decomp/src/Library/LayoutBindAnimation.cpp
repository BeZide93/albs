#include "Library/LayoutBindAnimation.hpp"

#include "Layout/AnimLayoutAddTrack.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"

void nw::lyt::bindAnimation(nw::lyt::Group* group, nw::lyt::AnimTransformBasic* transform, bool isEnabled)
{
    transform->bindGroup(group);
    transform->setEnabled(isEnabled);
}
