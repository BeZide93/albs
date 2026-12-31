#include "Event/LMS_Color.hpp"
#include "Message/MessageSetLoad.hpp"
#include "Types.hpp"

s32 MessageSet::getTextSize(s32 index)
{
    if (mTextNum <= (u32)index) return 0;
    return LMS_GetTextSize(mMessage, index);
}
