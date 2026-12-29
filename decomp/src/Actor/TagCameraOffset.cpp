#include "Actor/TagCameraOffset.hpp"

#include "Types.hpp"

bool TagCameraOffset::isInRange()
{
    return true;
}

void TagCameraOffset::calc()
{
    if (!mIsActive) {
        mOffset.x = (f32)mArgs[0] * 0.01f;
        mOffset.y = 0.0f;
        mOffset.z = (f32)mArgs[1] * 0.01f;
        mIsActive = true;
    }
}

TagCameraOffset::~TagCameraOffset()
{

}
