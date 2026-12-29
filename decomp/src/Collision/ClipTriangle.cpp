#include "Collision/ClipTriangle.hpp"

#include "Collision/ClipCrossing.hpp"
#include "Collision/ClipCrossingList.hpp"
#include "Collision/ClipPlane.hpp"
#include "Collision/ClipPolygon2.hpp"
#include "Collision/ClipPolygonPoints.hpp"
#include "Collision/DynamicMeshTexCoords.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sClipPolygonPointsGuard;
extern s32 sClipPolygonsGuard;
extern s32 sClipCrossingsGuard;
extern s32 sClipCrossingsWithPointsGuard;
extern ClipPolygon sClipPolygons[2];
extern ClipPolygonPoints sClipPolygonPoints[2];
extern ClipCrossingList sClipCrossings;
extern ClipCrossingList sClipCrossingsWithPoints;

// Cuts the triangle by every plane in turn and adds what is left to the mesh as a fan of triangles; new corners that lie too close together are merged.
namespace {
struct ClipEnd {
    const sead::Vector3f* mCorner;
    const sead::Vector2f* mPoint;
    f32 mDistance;    // from the plane; below 0 is cut off
};
} // namespace

static sead::Vector3f* addCorner(ClipPolygon* polygon)
{
    if (polygon->mNum >= polygon->mNumMax) return NULL;
    return &polygon->mCorners[polygon->mNum++];
}

static sead::Vector2f* addPoint(ClipPolygonPoints* points)
{
    if (points->mNum >= points->mNumMax) return NULL;
    return &points->mPoints[points->mNum++];
}

static void addCrossing(ClipCrossingList* crossings, s32 corner, sead::Vector3f* position)
{
    if (crossings->mNum >= crossings->mNumMax) return;
    ClipCrossing* crossing = &crossings->mCrossings[crossings->mNum++];
    crossing->mCorner = corner;
    crossing->mPosition = position;
}

static ClipCrossingList* clearCrossings(ClipCrossingList* crossings, s32* guard)
{
    if ((*guard & 1) == 0 && __cxa_guard_acquire(guard) != 0) {
        crossings->mCrossings = crossings->mBuffer;
        crossings->mNumMax = 9;
    }
    crossings->mNum = 0;
    return crossings;
}

static void initPolygons()
{
    if ((sClipPolygonsGuard & 1) == 0 && __cxa_guard_acquire(&sClipPolygonsGuard) != 0) {
        for (s32 i = 0; i < 2; i++) new (&sClipPolygons[i]) ClipPolygon();
    }
    if ((sClipPolygonPointsGuard & 1) == 0 && __cxa_guard_acquire(&sClipPolygonPointsGuard) != 0) {
        for (s32 i = 0; i < 2; i++) new (&sClipPolygonPoints[i]) ClipPolygonPoints();
    }
}

static f32 distanceFrom(const ClipPlane* plane, const sead::Vector3f& position)
{
    sead::Vector3f offset;
    offset.setSub(position, plane->mPosition);
    return offset.x * plane->mNormal.x + offset.y * plane->mNormal.y + offset.z * plane->mNormal.z;
}

// Adds the first end if it stays, and the place where the plane cuts the edge.
static void clipEdge(ClipPolygon* out, ClipPolygonPoints* outPoints, ClipCrossingList* crossings, const ClipEnd& from, const ClipEnd& to)
{
    bool isInside = from.mDistance >= 0.0f;
    if (isInside) {
        sead::Vector3f* corner = addCorner(out);
        if (corner) *corner = *from.mCorner;
        if (outPoints) {
            sead::Vector2f* point = addPoint(outPoints);
            if (point) *point = *from.mPoint;
        }
    }
    bool isCut = isInside ? to.mDistance < 0.0f : to.mDistance >= 0.0f;
    if (!isCut) return;

    sead::Vector3f* corner = addCorner(out);
    sead::Vector2f* point = outPoints ? addPoint(outPoints) : NULL;
    f32 rate = from.mDistance / (from.mDistance - to.mDistance);
    sead::Vector3f edge;
    edge.setSub(*to.mCorner, *from.mCorner);
    corner->setMulAdd(rate, edge, *from.mCorner);
    if (outPoints) {
        point->x = from.mPoint->x + rate * (to.mPoint->x - from.mPoint->x);
        point->y = from.mPoint->y + rate * (to.mPoint->y - from.mPoint->y);
    }
    addCrossing(crossings, out->mNum - 1, &out->mCorners[out->mNum - 1]);
}

static void removeCorner(ClipPolygon* polygon, ClipPolygonPoints* points, s32 corner)
{
    s32 num = polygon->mNum - 1;
    for (s32 i = corner; i < num; i++) {
        polygon->mCorners[i] = polygon->mCorners[i + 1];
        if (points) points->mPoints[i] = points->mPoints[i + 1];
    }
    if ((u32)num <= (u32)polygon->mNumMax) polygon->mNum = num;
    if (points && (u32)num <= (u32)points->mNumMax) points->mNum = num;
}

// The polygon without what lies behind the plane. Of new corners that are too close together only one stays.
static void clipByPlane(ClipPolygon* out, ClipPolygonPoints* outPoints, const ClipPolygon* polygon, const ClipPolygonPoints* points, const ClipPlane* plane, f32 minEdgeLengthSq)
{
    out->mNum = 0;
    if (outPoints) outPoints->mNum = 0;
    if (polygon->mNum < 3) return;

    ClipCrossingList* crossings = points ? clearCrossings(&sClipCrossingsWithPoints, &sClipCrossingsWithPointsGuard) : clearCrossings(&sClipCrossings, &sClipCrossingsGuard);
    ClipEnd first = {&polygon->mCorners[0], points ? &points->mPoints[0] : NULL, distanceFrom(plane, polygon->mCorners[0])};
    ClipEnd from = first;
    for (s32 i = 1; i < polygon->mNum; i++) {
        ClipEnd to = {&polygon->mCorners[i], points ? &points->mPoints[i] : NULL, distanceFrom(plane, polygon->mCorners[i])};
        clipEdge(out, outPoints, crossings, from, to);
        from = to;
    }
    clipEdge(out, outPoints, crossings, from, first);

    if (out->mNum < 4) return;
    for (s32 i = 0; i < crossings->mNum; i++) {
        for (s32 j = i + 1; j < crossings->mNum; j++) {
            const sead::Vector3f* a = crossings->mCrossings[i].mPosition;
            const sead::Vector3f* b = crossings->mCrossings[j].mPosition;
            f32 x = a->x - b->x;
            f32 y = a->y - b->y;
            f32 z = a->z - b->z;
            if (x * x + y * y + z * z < minEdgeLengthSq) removeCorner(out, outPoints, crossings->mCrossings[j].mCorner);
        }
    }
}

s32 ClipTriangle::clip(DynamicMesh* outMesh, ClipPlane* planes, s32 planeNum, f32 minEdgeLengthSq, bool hasTexCoords)
{
    initPolygons();
    sClipPolygons[0].mNum = 0;
    sClipPolygons[1].mNum = 0;
    memcpy(sClipPolygons[0].mCorners, mCorners, sizeof(mCorners));
    if ((u32)sClipPolygons[0].mNumMax >= 3) sClipPolygons[0].mNum = 3;
    if (hasTexCoords) {
        sClipPolygonPoints[0].mNum = 0;
        sClipPolygonPoints[1].mNum = 0;
        memcpy(sClipPolygonPoints[0].mPoints, mCornerPoints, sizeof(mCornerPoints));
        if ((u32)sClipPolygonPoints[0].mNumMax >= 3) sClipPolygonPoints[0].mNum = 3;
    }

    s32 side = 0;
    for (s32 i = 0; i < planeNum; i++) {
        s32 other = 1 - side;
        if (hasTexCoords) {
            clipByPlane(&sClipPolygons[other], &sClipPolygonPoints[other], &sClipPolygons[side], &sClipPolygonPoints[side], &planes[i], minEdgeLengthSq);
        } else {
            clipByPlane(&sClipPolygons[other], NULL, &sClipPolygons[side], NULL, &planes[i], minEdgeLengthSq);
        }
        side = other;
        if (sClipPolygons[side].mNum < 3) return sClipPolygons[side].mNum;
    }

    const ClipPolygon* polygon = &sClipPolygons[side];
    const sead::Vector2f* points = sClipPolygonPoints[side].mPoints;
    s32 corner = 1;
    for (; corner < polygon->mNum - 1; corner++) {
        if (hasTexCoords) {
            DynamicMeshTexCoords* texCoords = outMesh->mTexCoordNum < outMesh->mTexCoordNumMax ? &outMesh->mTexCoords[outMesh->mTexCoordNum++] : NULL;
            texCoords->mPoints[0] = points[0];
            texCoords->mPoints[1] = points[corner + 1];
            texCoords->mPoints[2] = points[corner];
        }
        DynamicMeshTriangle* normals = outMesh->mNormalNum < outMesh->mNormalNumMax ? &outMesh->mNormals[outMesh->mNormalNum++] : NULL;
        normals->mPoints[0] = normals->mPoints[1] = normals->mPoints[2] = mTriangle.mNormal;
        DynamicMeshTriangle* triangle = outMesh->mTriangleNum < outMesh->mTriangleNumMax ? &outMesh->mTriangles[outMesh->mTriangleNum++] : NULL;
        triangle->mPoints[0] = polygon->mCorners[0];
        triangle->mPoints[1] = polygon->mCorners[corner + 1];
        triangle->mPoints[2] = polygon->mCorners[corner];
    }
    return corner;
}
