#include "Actor/TagRupeeAppear.hpp"

#include "Actor/Object/RupeeBaseStates.hpp"
#include "Types.hpp"

void TagRupeeAppear::calc()
{
    if (mFlagNums[0] != 0 && isFlagOn(0) && !mHasAppeared) {
        u16 doneFlag = mFlagNums[1];
        mHasAppeared = true;
        if (doneFlag != 0 && !isFlagOn(1)) {
            setFlag(1, true);
            spawnRupee(&mRupeePosition, 4, 7, &mStartPosition, -1);
            return;
        }
        spawnRupee(&mRupeePosition, 2, 7, &mStartPosition, -1);
    }
}

TagRupeeAppear::~TagRupeeAppear()
{

}
