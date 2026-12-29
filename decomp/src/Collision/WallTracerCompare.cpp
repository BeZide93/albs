#include "Collision/WallTracerCompare.hpp"

#include "Types.hpp"

s32 compareWallCandidates(WallCandidate* a, WallCandidate* b)
{
    s32 v;
    f32 distance = a->mDistance;
    f32 distance2 = b->mDistance;
    if (!(distance2 > distance)) {
        if (distance == distance2) {
            f32 x = a->mTurn;
            f32 x2 = b->mTurn;
            if (x < x2) goto LD;
            if (!(x > x2)) {
                v = 0;
                return v;
            }
        }
        return 1;
    }
LD:;
    v = -1;
    return v;
}

s32 compareFrescoSegments(FrescoSegment* a, FrescoSegment* b)
{
    f32 startU = a->mStartU;
    f32 startU2 = b->mStartU;
    return startU < startU2 ? -1 : (startU != startU2 ? 1 : 0);
}
