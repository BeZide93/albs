#include "Collision/ClipPolygon.hpp"

#include "Collision/ClipPolygon2.hpp"
#include "Collision/ClipPolygonPoints.hpp"
#include "Collision/CollisionCell.hpp"
#include "Collision/StereoMatrices.hpp"
#include "Types.hpp"

CollisionCell::CollisionCell()
{
}

StereoMatrices::StereoMatrices()
{

}

ClipPolygonPoints::ClipPolygonPoints()
{
    mNum = 0;
    mNumMax = 9;
    mPoints = NULL;
    if (mBuffer) mPoints = &mBuffer[0];
}

ClipPolygon::ClipPolygon()
{
    mNum = 0;
    mNumMax = 9;
    mCorners = NULL;
    if (mBuffer) mCorners = &mBuffer[0];
}
