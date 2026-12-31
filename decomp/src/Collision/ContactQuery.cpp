#include "Actor/ContactQuery.hpp"
#include "Types.hpp"

ContactQuery::ContactQuery()
{
    mCorrection = NULL;
    mContactDelegate = NULL;
    mFilterDelegate = NULL;
    mOwnerId = 0;
    mRoom = -1;
    mHitAttr = NULL;
    mCodeMask = 0xFF;
}
