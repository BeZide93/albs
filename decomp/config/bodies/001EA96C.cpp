extern f32 normalizeVector(sead::Vector3f* out, const sead::Vector3f& vector);

namespace {
const f32 cMax = 3.40282347e38f;
const f32 cEpsilon = 1.1920929e-7f;
const f32 cMinMove = 0.001f;
const f32 cBottomMargin = 0.065f;    // how far the picture may hang over the edge of a wall

enum Edge { cEdge_A = 1, cEdge_B = 2, cEdge_C = 4 };

enum { cAttributeMask_Kind = 0x1F, cAttributeMask_Wall = 0x7E0, cWallAttribute_NoExit = 0x1E0 };

// Takes the flag back however the function ends.
struct ScopedFlag {
    bool* mFlag;

    ScopedFlag(bool* flag, bool isOn) : mFlag(flag)
    {
        if (isOn) *mFlag = true;
    }
    ~ScopedFlag() { *mFlag = false; }
};
} // namespace

static f32 absolute(f32 value)
{
    return value > 0.0f ? value : -value;
}

static bool isNearZero(f32 value, f32 tolerance)
{
    return -tolerance <= value && value <= tolerance;
}

static f32 dot(const sead::Vector3f& a, const sead::Vector3f& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static sead::Vector3f cross(const sead::Vector3f& a, const sead::Vector3f& b)
{
    sead::Vector3f out = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    return out;
}

static f32 calcSqDistance(const sead::Vector3f& a, const sead::Vector3f& b)
{
    const sead::Vector3f offset = {a.x - b.x, a.y - b.y, a.z - b.z};
    return dot(offset, offset);
}

static void negate(sead::Vector3f* vector)
{
    vector->x = -vector->x;
    vector->y = -vector->y;
    vector->z = -vector->z;
}

static sead::Vector3f& row(sead::Matrix33f& axes, s32 index)
{
    return *(sead::Vector3f*)axes.m[index];
}

static void resetBox(sead::BoundBox3f* box)
{
    box->mMin.x = box->mMin.y = box->mMin.z = cMax;
    box->mMax.x = box->mMax.y = box->mMax.z = -cMax;
}

// The free polygons are linked through their first word.
static void freePolygon(WallPolygon** freePolygons, WallPolygon* polygon)
{
    *(WallPolygon**)polygon = *freePolygons;
    *freePolygons = polygon;
}

static void clearPolygons(sead::PtrArray<WallPolygon>* polygons, WallPolygon** freePolygons)
{
    for (s32 i = 0; i < polygons->mPtrNum; i++) freePolygon(freePolygons, polygons->unsafeAt(i));
    polygons->mPtrNum = 0;
}

static void removePolygon(sead::PtrArray<WallPolygon>* polygons, WallPolygon** freePolygons, s32 index)
{
    if (index + 1 <= polygons->mPtrNum) freePolygon(freePolygons, polygons->unsafeAt(index));
    polygons->erase(index, 1);
}

static WallPolygon* addPolygon(WallTracerWork* work)
{
    if (work->mPolygons.mPtrNum >= work->mPolygons.mPtrNumMax) return NULL;
    WallPolygon* polygon = work->mFreePolygons;
    if (polygon) {
        work->mFreePolygons = *(WallPolygon**)polygon;
        __aeabi_memclr(polygon, sizeof(WallPolygon));
        polygon->mTriangle.mKclTriangle.mThickness = 1.0f;
        polygon->mTriangle.mAttribute = 0x1F;
    }
    work->mPolygons.pushBack(polygon);
    return polygon;
}

static void setPolygon(WallPolygon* polygon, const AreaWall& wall)
{
    CollisionTriangle& triangle = polygon->mTriangle;
    triangle.mKclTriangle = wall.mTriangle.mKclTriangle;
    triangle.mPosition = wall.mTriangle.mPosition;
    triangle.mNormal = wall.mTriangle.mNormal;
    triangle.mEdgeNormalA = wall.mTriangle.mEdgeNormalA;
    triangle.mEdgeNormalB = wall.mTriangle.mEdgeNormalB;
    triangle.mEdgeNormalC = wall.mTriangle.mEdgeNormalC;
    triangle.mThickness = wall.mTriangle.mThickness;
    triangle.mThicknessSq = wall.mTriangle.mThicknessSq;
    triangle.mHeight = wall.mTriangle.mHeight;
    triangle.mAttribute = wall.mTriangle.mAttribute;
    polygon->mOwnerId = wall.mOwnerId;
    polygon->mLayer = wall.mLayer;
}

static void pushFront(sead::OffsetListHead* list, WallPolygon* polygon)
{
    list->mStartEnd.insertFront((sead::ListNode*)((u8*)polygon + list->mOffset));
    list->mCount++;
}

static void resetUpPolygons(WallTracer* tracer)
{
    tracer->mUpPolygons.clear();
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) pushFront(&tracer->mUpPolygons, tracer->mWork->mPolygons.at(i));
}

static void startStepRight(WallTracer* tracer, WallStepResult* result, WallStep* step)
{
    tracer->mSidePolygons.clear();
    tracer->mUpPolygons.clear();
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) {
        pushFront(&tracer->mSidePolygons, tracer->mWork->mPolygons.at(i));
        pushFront(&tracer->mUpPolygons, tracer->mWork->mPolygons.at(i));
    }
    tracer->stepRight(result, step);
}

static void getCorners(sead::Vector3f* corners, const CollisionTriangle& triangle)
{
    corners[0] = triangle.mPosition;
    const sead::Vector3f edges[2] = {cross(triangle.mEdgeNormalA, triangle.mNormal), cross(triangle.mNormal, triangle.mEdgeNormalB)};
    for (s32 i = 0; i < 2; i++) {
        const f32 slope = dot(edges[i], triangle.mEdgeNormalC);
        sead::Vector3f* corner = &corners[i + 1];
        *corner = triangle.mPosition;
        if (slope > 0.0f) {
            const f32 length = triangle.mHeight / slope;
            corner->x += edges[i].x * length;
            corner->y += edges[i].y * length;
            corner->z += edges[i].z * length;
        }
    }
}

static bool isInRange(const sead::BoundBox3f& range, const CollisionTriangle& triangle)
{
    sead::Vector3f corners[3];
    getCorners(corners, triangle);
    sead::BoundBox3f box;
    resetBox(&box);
    for (s32 i = 0; i < 3; i++) box.merge(&corners[i]);
    return range.mMin.x <= box.mMax.x && box.mMin.x <= range.mMax.x && range.mMin.y <= box.mMax.y && box.mMin.y <= range.mMax.y
        && range.mMin.z <= box.mMax.z && box.mMin.z <= range.mMax.z;
}

// Whether a point is no further than that from a triangle.
static bool isNear(const CollisionTriangle& triangle, const sead::Vector3f& point, f32 margin)
{
    sead::Vector3f offset;
    offset.setSub(point, triangle.mPosition);
    if (dot(offset, triangle.mEdgeNormalA) > margin || dot(offset, triangle.mEdgeNormalB) > margin
        || dot(offset, triangle.mEdgeNormalC) > triangle.mHeight + margin) return false;
    const f32 depth = -dot(offset, triangle.mNormal);
    return !(depth < -margin) && !(depth > margin) && depth != -cMax;
}

// Whether a sphere touches a triangle, and how deep it is in it. With a move, the way there counts, too.
static bool checkSphere(f32* outDepth, const CollisionTriangle& triangle, const CollisionShapeSphere& sphere, const sead::Vector3f* move, f32 moveLength, bool isFrontOnly)
{
    const f32 radius = sphere.mRadius;
    f32 thickness = triangle.mThickness;
    sead::Vector3f offset;
    offset.setSub(sphere.mPosition, triangle.mPosition);
    sead::Vector3f start = {0.0f, 0.0f, 0.0f};
    if (move) {
        start.setSub(sphere.mPosition, *move);
        start.setSub(start, triangle.mPosition);
        if (dot(start, triangle.mNormal) < 0.0f) return false;
        const f32 reach = moveLength + radius * 2.0f;
        if (!(thickness > reach)) thickness = reach;
    }
    const f32 distance = dot(offset, triangle.mNormal);
    f32 depth = radius - distance;
    if (depth <= 0.0f || depth >= thickness) return false;

    s32 outside = 0;
    f32 distanceB, distanceC;
    f32 distanceA = dot(offset, triangle.mEdgeNormalA);
    if (radius < distanceA) {
        outside = cEdge_A;
    } else {
        distanceB = dot(offset, triangle.mEdgeNormalB);
        if (distanceB > radius) {
            outside = cEdge_B;
        } else {
            distanceC = dot(offset, triangle.mEdgeNormalC) - triangle.mHeight;
            if (distanceC > radius) outside = cEdge_C;
        }
    }
    if (outside) {
        if (!move) return false;
        // Beside it now: where the way went through its plane counts instead.
        sead::Vector3f startOffset, endOffset;
        startOffset.setSub(start, triangle.mPosition);
        endOffset.setSub(sphere.mPosition, triangle.mPosition);
        const f32 startDistance = absolute(dot(startOffset, triangle.mNormal));
        const f32 endDistance = absolute(dot(endOffset, triangle.mNormal));
        const f32 way = startDistance + endDistance;
        if (way > 0.0f) {
            sead::Vector3f point = *move;
            point.setMul(point, -(endDistance / way));
            point.setAdd(point, sphere.mPosition);
            offset.setSub(point, triangle.mPosition);
            if (outside & cEdge_A) {
                distanceA = dot(offset, triangle.mEdgeNormalA);
                if (distanceA > radius) return false;
            }
            if (outside & (cEdge_A | cEdge_B)) {
                distanceB = dot(offset, triangle.mEdgeNormalB);
                if (distanceB > radius) return false;
            }
            distanceC = dot(offset, triangle.mEdgeNormalC) - triangle.mHeight;
            if (distanceC > radius) return false;
        }
    }

    // The two edges that it is the furthest beyond.
    f32 edgeDistance, otherDistance;
    const sead::Vector3f* edge;
    const sead::Vector3f* other;
    if (distanceA > distanceB) {
        if (distanceA > distanceC) {
            edgeDistance = distanceA;
            edge = &triangle.mEdgeNormalA;
            otherDistance = distanceB > distanceC ? distanceB : distanceC;
            other = distanceB > distanceC ? &triangle.mEdgeNormalB : &triangle.mEdgeNormalC;
        } else {
            edgeDistance = distanceC;
            edge = &triangle.mEdgeNormalC;
            otherDistance = distanceA;
            other = &triangle.mEdgeNormalA;
        }
    } else if (distanceA > distanceC) {
        edgeDistance = distanceB;
        edge = &triangle.mEdgeNormalB;
        otherDistance = distanceA;
        other = &triangle.mEdgeNormalA;
    } else if (distanceB > distanceC) {
        edgeDistance = distanceB;
        edge = &triangle.mEdgeNormalB;
        otherDistance = distanceC;
        other = &triangle.mEdgeNormalC;
    } else {
        edgeDistance = distanceC;
        edge = &triangle.mEdgeNormalC;
        otherDistance = distanceB;
        other = &triangle.mEdgeNormalB;
    }
    if (edgeDistance <= 0.0f) {
        *outDepth = depth;
        return true;
    }

    f32 depthSq;
    const f32 cosine = dot(*edge, *other);
    if (cosine * edgeDistance > otherDistance) {
        if (isFrontOnly && edgeDistance > distance) return false;
        depthSq = radius * radius - edgeDistance * edgeDistance;
    } else {
        const f32 divisor = cosine * cosine - 1.0f;
        if (divisor >= -cEpsilon) return false;
        const f32 rate = (cosine * otherDistance - edgeDistance) / divisor;
        sead::Vector3f alongEdge, alongOther, corner;
        alongEdge.setMul(*edge, rate);
        alongOther.setMul(*other, otherDistance - rate * cosine);
        corner.setAdd(alongEdge, alongOther);
        const f32 cornerDistanceSq = dot(corner, corner);
        depthSq = radius * radius - cornerDistanceSq;
        if (depthSq <= 0.0f) return false;
        if (isFrontOnly && cornerDistanceSq > distance * distance * 2.0f) return false;
    }
    if (distance * distance > depthSq) return false;
    depth = __builtin_sqrtf(depthSq) - distance;
    if (depth <= 0.0f) return false;
    *outDepth = depth;
    return true;
}

// Where the edges of a triangle are level with a point: at no more than two places.
static s32 findLevelPoints(sead::Vector3f* points, const sead::Vector3f* corners, const sead::Vector3f& center)
{
    s32 num = 0;
    sead::Vector3f offset;
    offset.setSub(corners[0], center);
    const f32 firstHeight = dot(sead::Vector3f::ey, offset);
    f32 height = firstHeight;
    for (s32 i = 0; i < 3 && num < 2; i++) {
        const sead::Vector3f& from = corners[i];
        const sead::Vector3f* to = &corners[0];
        f32 nextHeight = firstHeight;
        if (i != 2) {
            to = &corners[i + 1];
            offset.setSub(*to, center);
            nextHeight = dot(sead::Vector3f::ey, offset);
        }
        if (nextHeight == 0.0f) {
            points[num++] = *to;
        } else if (height > 0.0f) {
            if (nextHeight < 0.0f) {
                sead::Vector3f edge;
                edge.setSub(*to, from);
                points[num++].setMulAdd(height / (height - nextHeight), edge, from);
            }
        } else if (height < 0.0f && nextHeight > 0.0f) {
            sead::Vector3f edge;
            edge.setSub(*to, from);
            points[num++].setMulAdd(-height / (nextHeight - height), edge, from);
        }
        height = nextHeight;
    }
    return num;
}

// The place of a line that is the nearest to a point. Returns the distance to an end, but 0 if it lies between them.
static f32 findNearestPoint(sead::Vector3f* outNearest, const sead::Vector3f& start, const sead::Vector3f& end, sead::Vector3f* point)
{
    sead::Vector3f line, direction;
    line.setSub(end, start);
    const f32 length = normalizeVector(&direction, line);
    f32 distance;
    calcSqDistanceToLine(point, const_cast<sead::Vector3f*>(&start), &direction, &distance);
    if (distance < 0.0f) {
        *outNearest = start;
        return calcSqDistance(*point, start);
    }
    if (distance > length) {
        *outNearest = end;
        return calcSqDistance(*point, end);
    }
    sead::Vector3f offset;
    offset.setMul(direction, distance);
    outNearest->setAdd(start, offset);
    return 0.0f;
}

static WallPolygon* findNearestPolygon(WallTracer* tracer, sead::Vector3f* outPosition, sead::Vector3f* outNormal, CollisionShapeSphere* sphere, const sead::Vector3f* approach)
{
    WallPolygon* nearest = NULL;
    f32 nearestSqDistance = cMax;
    f32 nearestReach = cMax;
    f32 nearestFacing = 0.0f;
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) {
        const CollisionTriangle& triangle = tracer->mWork->mPolygons.at(i)->mTriangle;
        sead::Vector3f lift;
        lift.setMul(triangle.mNormal, 0.01f);
        sphere->mPosition.setAdd(tracer->mTracePosition, lift);
        f32 depth;
        if (!checkSphere(&depth, triangle, *sphere, approach, 0.0f, false)) continue;
        const f32 reach = absolute(sphere->mRadius - depth);
        if (reach - 0.1f > nearestReach) continue;

        sead::Vector3f corners[3];
        getCorners(corners, triangle);
        sead::Vector3f points[3];
        const s32 pointNum = findLevelPoints(points, corners, sphere->mPosition);
        sead::Vector3f position;
        f32 sqDistance;
        if (pointNum == 1) {
            position = points[0];
            sqDistance = calcSqDistance(tracer->mTracePosition, position);
        } else if (pointNum == 2) {
            sqDistance = findNearestPoint(&position, points[0], points[1], &tracer->mTracePosition);
        } else {
            continue;
        }
        if (nearestSqDistance < sqDistance) continue;
        const f32 facing = dot(row(tracer->mTraceAxes, 2), triangle.mNormal);
        if (isNearZero(nearestSqDistance - sqDistance, cEpsilon) && facing > nearestFacing) continue;
        nearestFacing = facing;
        nearestSqDistance = sqDistance;
        nearestReach = reach;
        nearest = tracer->mWork->mPolygons.at(i);
        *outPosition = position;
        *outNormal = triangle.mNormal;
        tracer->mTraceActorId = nearest->mOwnerId;
    }
    return nearest;
}

// Whether the wall that it was on is still there.
static bool findPolygonAgain(WallTracer* tracer, sead::Vector3f* outPosition, sead::Vector3f* outNormal, CollisionShapeSphere* sphere)
{
    const f32 cMargin = 0.01f;
    const CollisionTriangle& triangle = tracer->mPolygon->mTriangle;
    sead::Vector3f lift;
    lift.setMul(triangle.mNormal, cMargin);
    sphere->mPosition.setAdd(tracer->mTracePosition, lift);
    f32 depth;
    if (!checkSphere(&depth, triangle, *sphere, NULL, 0.0f, false)) return false;
    const f32 distance = sphere->mRadius - depth - cMargin;
    if (!(absolute(triangle.mNormal.y) > 0.001f)) {
        sead::Vector3f offset;
        offset.setSub(sphere->mPosition, triangle.mPosition);
        offset.setMul(triangle.mNormal, dot(triangle.mNormal, offset));
        sead::Vector3f foot;
        foot.setSub(sphere->mPosition, offset);
        if (!isNear(triangle, foot, cMargin)) return false;
    }
    if (cMax < absolute(distance)) return false;
    if (isNearZero(cMax - absolute(distance), cEpsilon) && 0.0f > dot(row(tracer->mTraceAxes, 2), triangle.mNormal)) return false;

    *outNormal = triangle.mNormal;
    sead::Vector3f offset;
    offset.setMul(triangle.mNormal, distance);
    outPosition->setSub(tracer->mTracePosition, offset);
    tracer->mTraceActorId = tracer->mPolygon->mOwnerId;
    return true;
}

static void turnAxesTo(WallTracer* tracer, const sead::Vector3f& normal)
{
    row(tracer->mTraceAxes, 2) = normal;
    row(tracer->mTraceAxes, 1) = sead::Vector3f::ey;
    orthonormalizeFromZ(&row(tracer->mTraceAxes, 0));
}

static void turnAround(WallTracer* tracer)
{
    negate(&row(tracer->mTraceAxes, 0));
    negate(&row(tracer->mTraceAxes, 2));
}

static bool enterStepResult(WallTracer* tracer, const WallStepResult& result)
{
    if (!result.mPolygon) return false;
    tracer->mTraceActorId = result.mPolygon->mOwnerId;
    tracer->mTracePosition = result.mPosition;
    if (tracer->mPolygon != result.mPolygon) {
        tracer->mPolygon = result.mPolygon;
        turnAxesTo(tracer, result.mPolygon->mTriangle.mNormal);
    }
    return true;
}

static void moveUp(WallTracer* tracer, f32 move)
{
    resetUpPolygons(tracer);
    WallStepResult result;
    WallStep step;
    step.mPolygon = tracer->mPolygon;
    step.mPosition = tracer->mTracePosition;
    step.mDirection.setMul(row(tracer->mTraceAxes, 1), move >= 0.0f ? 1.0f : -1.0f);
    step.mNormal = tracer->mPolygon->mTriangle.mNormal;
    step.mUp = &row(tracer->mTraceAxes, 0);
    step.mLength = absolute(move);
    step.mPolygons = &tracer->mUpPolygons;
    step.mSegment = -1;
    tracer->stepUp(&result, &step);
    enterStepResult(tracer, result);
}

// Goes up from the position by the height of the picture.
static bool findTop(WallTracer* tracer)
{
    WallStepResult result;
    result.mTopPosition = &tracer->mTopPosition;
    resetUpPolygons(tracer);
    WallStep step;
    step.mPolygon = tracer->mPolygon;
    step.mPosition = tracer->mTracePosition;
    step.mDirection = row(tracer->mTraceAxes, 1);
    step.mNormal = tracer->mPolygon->mTriangle.mNormal;
    step.mUp = &row(tracer->mTraceAxes, 0);
    step.mLength = tracer->mHeight;
    step.mPolygons = &tracer->mUpPolygons;
    step.mSegment = result.mSegments ? result.mSegments->mNum - 1 : -1;
    const WallStepState state = tracer->stepUp(&result, &step);
    if (state != cWallStepState_Done && state != cWallStepState_Stopped) return false;
    if (result.mTopPosition) {
        *result.mTopPosition = result.mPosition;
        tracer->mTopPolygon = result.mPolygon;
    }
    return true;
}

static void moveSideways(WallTracer* tracer, f32 move)
{
    WallStepResult result;
    sead::Vector3f topPosition;
    result.mTopPosition = &topPosition;
    result.mSegments = NULL;
    result.mStepNum = 0;
    WallStep step;
    step.mPolygon = tracer->mPolygon;
    step.mPosition = tracer->mTracePosition;
    step.mDirection = row(tracer->mTraceAxes, 0);
    step.mNormal = tracer->mPolygon->mTriangle.mNormal;
    step.mUp = &sead::Vector3f::ey;
    step.mPolygons = &tracer->mSidePolygons;
    if (move > 0.0f) {
        tracer->mRestTolerance = move * 0.11f;
        step.mLength = move;
        startStepRight(tracer, &result, &step);
        tracer->mMovedLength += move - result.mRest;
    } else {
        tracer->mRestTolerance = -move * 0.11f;
        negate(&step.mDirection);
        step.mLength = -move;
        tracer->startStepLeft(&result, &step);
        tracer->mMovedLength -= -move - result.mRest;
    }
    if (enterStepResult(tracer, result)) tracer->mTopPosition = topPosition;
}

static void addPush(sead::BoundBox3f* push, const WallPolygon* polygon, const CollisionShapeSphere& sphere, const sead::Vector3f& move, const sead::Vector3f& normal)
{
    if (dot(polygon->mTriangle.mNormal, normal) >= 0.0f) return;
    f32 depth;
    if (!checkSphere(&depth, polygon->mTriangle, sphere, &move, 0.05f, true)) return;
    sead::Vector3f correction;
    correction.setMul(polygon->mTriangle.mNormal, depth);
    push->merge(&correction);
}

// Whether there is room in front of the wall to come out of it.
static bool isExitFree(WallTracer* tracer, f32 radius)
{
    const sead::Vector3f& normal = row(tracer->mTraceAxes, 2);
    sead::Vector3f move;
    move.setMul(normal, 0.05f);
    CollisionShapeSphere sphere;
    sead::Vector3f offset;
    offset.setMul(normal, 0.05f);
    sphere.mPosition.setSub(tracer->mTracePosition, offset);
    sphere.mRadius = radius;

    sead::BoundBox3f push;
    push.mMin.x = push.mMin.y = push.mMin.z = 0.0f;
    push.mMax.x = push.mMax.y = push.mMax.z = 0.0f;
    sead::Vector3f sum;
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) {
        const WallPolygon* polygon = tracer->mWork->mPolygons.at(i);
        if (tracer->mPolygon != polygon) addPush(&push, polygon, sphere, move, normal);
    }
    sum.setAdd(push.mMin, push.mMax);
    if (dot(sum, normal) < -0.01f) return false;
    for (s32 i = 0; i < tracer->mOtherPolygons->mPtrNum; i++) addPush(&push, tracer->mOtherPolygons->at(i), sphere, move, normal);
    sum.setAdd(push.mMin, push.mMax);
    return dot(sum, normal) >= -0.01f;
}

static void setModelMatrix(ActorModel* model, const WallTracer* tracer)
{
    model->mFlags |= 0x40000000;
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 3; j++) model->mMatrix.m[i][j] = tracer->mTraceAxes.m[j][i];
    }
    model->mMatrix.m[0][3] = tracer->mTracePosition.x;
    model->mMatrix.m[1][3] = tracer->mTracePosition.y;
    model->mMatrix.m[2][3] = tracer->mTracePosition.z;
}

static DynamicMesh* startMesh(DynamicMeshModel* model)
{
    model->mCurrentBuffer = 1 - model->mCurrentBuffer;
    model->mBuffers[safeIndex(model->mCurrentBuffer, 2)].getMesh(model->mMesh, 0);
    DynamicMesh* mesh = model->mMesh;
    mesh->mTriangleNum = 0;
    mesh->mNormalNum = 0;
    mesh->mTexCoordNum = 0;
    return mesh;
}

static void collectClipTriangles(const sead::PtrArray<WallPolygon>& polygons)
{
    sWallTracerWork->mClipTriangleNum = 0;
    for (s32 i = 0; i < polygons.mPtrNum; i++) {
        WallTracerWork* work = sWallTracerWork;
        ClipTriangle* clipTriangle = work->mClipTriangleNum >= work->mClipTriangleMax ? NULL : &work->mClipTriangles[work->mClipTriangleNum++];
        const CollisionTriangle& triangle = polygons.at(i)->mTriangle;
        clipTriangle->mTriangle.mKclTriangle.mData = triangle.mKclTriangle.mData;
        clipTriangle->mTriangle.mKclTriangle.mPrism = triangle.mKclTriangle.mPrism;
        memcpy(&clipTriangle->mTriangle.mPosition, &triangle.mPosition, 0x48);
        getCorners(clipTriangle->mCorners, clipTriangle->mTriangle);
        if ((sNoCornerPointsGuard & 1) == 0 && __cxa_guard_acquire(&sNoCornerPointsGuard) != 0) {
            for (s32 j = 0; j < 3; j++) sNoCornerPoints[j] = sVector2Zero;
        }
        memcpy(clipTriangle->mCornerPoints, sNoCornerPoints, sizeof(clipTriangle->mCornerPoints));
        clipTriangle->unkA4 = 0;
    }
}

static FrescoSegment* segmentAt(const WallTracer* tracer, s32 index)
{
    return (u32)tracer->mSegmentNum > (u32)index ? &tracer->mSegments[index] : tracer->mSegments;
}

static DynamicMeshTriangle* triangleAt(const DynamicMesh* mesh, s32 index)
{
    return (u32)mesh->mTriangleNum > (u32)index ? &mesh->mTriangles[index] : mesh->mTriangles;
}

static s32 triangleStartAt(s32 index)
{
    return (u32)sTriangleStarts.mNum > (u32)index ? sTriangleStarts.mValues[index] : sTriangleStarts.mValues[0];
}

static f32 calcDistanceInSegment(const FrescoSegment* segment, const sead::Vector3f& point)
{
    sead::Vector3f offset;
    offset.setSub(point, segment->mIsStartAdjusted ? segment->mTopStart : segment->mStartCorner);
    return dot(segment->mDirection, offset);
}

static void setPlane(ClipPlane* plane, const sead::Vector3f& position, const sead::Vector3f& normal)
{
    plane->mPosition = position;
    plane->mNormal = normal;
}

// The planes around the part of the picture that is on one segment.
static void setSegmentPlanes(ClipPlane* planes, FrescoSegment* segment)
{
    sead::Vector3f edge, normal;
    if (!segment->mIsEndAdjusted) {
        normal = segment->mDirection;
        negate(&normal);
    } else {
        edge.setSub(segment->mTopEnd, segment->mEndCorner);
        if (segment->mIsBottom) {
            crossProduct(&normal, &segment->mNormal, &edge);
        } else {
            crossProduct(&normal, &edge, &segment->mNormal);
        }
        normal.normalize();
    }
    setPlane(&planes[0], segment->mEndCorner, normal);

    if (!segment->mIsStartAdjusted) {
        normal = segment->mDirection;
    } else {
        edge.setSub(segment->mTopStart, segment->mStartCorner);
        if (segment->mIsBottom) {
            crossProduct(&normal, &edge, &segment->mNormal);
        } else {
            crossProduct(&normal, &segment->mNormal, &edge);
        }
        normal.normalize();
    }
    setPlane(&planes[1], segment->mStartCorner, normal);

    const f32 cThickness = 0.005f;
    sead::Vector3f offset, position;
    offset.setMul(segment->mNormal, cThickness);
    position.setAdd(segment->mEndCorner, offset);
    normal = segment->mNormal;
    negate(&normal);
    setPlane(&planes[4], position, normal);
    offset.setMul(segment->mNormal, cThickness);
    position.setSub(segment->mStartCorner, offset);
    setPlane(&planes[5], position, segment->mNormal);
}

static f32 interpolate(f32 x, f32 startX, f32 endX, f32 start, f32 end)
{
    const f32 length = endX - startX;
    return length == 0.0f ? start : (end - start) * (x - startX) / length + start;
}

// Cuts the picture out of the walls, one segment after the other, and lays the texture along them.
static void makeMesh(WallTracer* tracer, WallTraceArg* arg, DynamicMesh* mesh)
{
    if (tracer->mSegmentNum == 0) return;
    const f32 height = tracer->mHeight * arg->mSteepness;

    // The ends of the segment, the top, the bottom, in front of the wall and behind it.
    ClipPlane planes[6];
    sead::Vector3f offset, position, down;
    offset.setMul(sead::Vector3f::ey, cBottomMargin);
    position.setSub(tracer->mTracePosition, offset);
    setPlane(&planes[3], position, sead::Vector3f::ey);
    offset.setMul(sead::Vector3f::ey, height);
    position.setAdd(tracer->mTracePosition, offset);
    down = sead::Vector3f::ey;
    negate(&down);
    setPlane(&planes[2], position, down);
    const f32 bottomY = planes[3].mPosition.y;
    const f32 topY = planes[2].mPosition.y - 0.0001f;

    if ((sTriangleStartsGuard & 1) == 0 && __cxa_guard_acquire(&sTriangleStartsGuard) != 0) {
        sTriangleStarts.mMax = 32;
        sTriangleStarts.mValues = sTriangleStartBuffer;
    }
    sTriangleStarts.mNum = 0;

    f32 topLength = 0.0f;
    f32 bottomLength = 0.0f;
    for (s32 i = 0; i < tracer->mSegmentNum; i++) {
        FrescoSegment* segment = segmentAt(tracer, i);
        setSegmentPlanes(planes, segment);
        const s32 firstTriangle = mesh->mTriangleNum;
        if (sTriangleStarts.mNum < sTriangleStarts.mMax) sTriangleStarts.mValues[sTriangleStarts.mNum++] = firstTriangle;
        for (s32 j = 0; j < sWallTracerWork->mClipTriangleNum; j++) sWallTracerWork->mClipTriangles[j].clip(mesh, planes, 6, 0.0001f, false);
        mesh->keepFacing(&segment->mNormal, firstTriangle, 0.1f);

        const f32 length = segment->mEndU - segment->mStartU;
        segment->mTopStartDistance = segment->mTopEndDistance = length;
        segment->mStartDistance = segment->mEndDistance = length;
        segment->mTopStartU = topLength;
        segment->mStartU = bottomLength;

        bool reachesTop = false;
        f32 minY = cMax;
        f32 start = cMax;
        f32 end = -cMax;
        for (s32 j = firstTriangle; j < mesh->mTriangleNum; j++) {
            const DynamicMeshTriangle* triangle = triangleAt(mesh, j);
            for (s32 k = 0; k < 3; k++) {
                const sead::Vector3f& point = triangle->mPoints[k];
                if (point.y >= topY) {
                    reachesTop = true;
                    const f32 distance = calcDistanceInSegment(segment, point);
                    if (end < distance) segment->mTopEndDistance = end = distance;
                    if (start > distance) segment->mTopStartDistance = start = distance;
                }
                if (point.y < minY) minY = point.y;
            }
        }
        if (isNearZero(end - start, 0.0001f)) reachesTop = false;
        if (reachesTop) {
            topLength += end - start;
            segment->mTopEndU = topLength;
        } else {
            segment->mTopStartDistance = 0.0f;
            segment->mTopEndDistance = 0.0f;
            segment->mTopEndU = segment->mTopStartU;
        }
        segment->mReachesTop = reachesTop;

        bool reachesBottom = false;
        start = cMax;
        end = -cMax;
        if (!(absolute(bottomY - minY) >= cBottomMargin)) {
            for (s32 j = firstTriangle; j < mesh->mTriangleNum; j++) {
                const DynamicMeshTriangle* triangle = triangleAt(mesh, j);
                for (s32 k = 0; k < 3; k++) {
                    const sead::Vector3f& point = triangle->mPoints[k];
                    if (point.y <= minY + cBottomMargin) {
                        reachesBottom = true;
                        const f32 distance = calcDistanceInSegment(segment, point);
                        if (end < distance) segment->mEndDistance = end = distance;
                        if (start > distance) segment->mStartDistance = start = distance;
                    }
                }
            }
        }
        if (reachesBottom) {
            bottomLength += end - start;
            segment->mEndU = bottomLength;
        } else {
            segment->mStartDistance = 0.0f;
            segment->mEndDistance = segment->mIsTriangle ? 0.0f : calcDistanceInSegment(segment, segment->mEndCorner);
            segment->mEndU = bottomLength + segment->mEndDistance;
        }
    }

    if (bottomLength <= 0.0f) bottomLength = tracer->mWidth;
    if (topLength <= 0.0f) topLength = tracer->mWidth;
    const f32 topRate = 1.0f / topLength;
    const f32 bottomRate = 1.0f / bottomLength;
    const f32 rightU = 0.5f + arg->mRightTexture * 0.5f;
    const f32 leftU = 0.5f - arg->mLeftTexture * 0.5f;
    for (s32 i = 0; i < tracer->mSegmentNum; i++) {
        FrescoSegment* segment = segmentAt(tracer, i);
        const s32 endTriangle = i == tracer->mSegmentNum - 1 ? mesh->mTriangleNum : triangleStartAt(i + 1);
        segment->mStartU *= bottomRate;
        segment->mEndU *= bottomRate;
        segment->mTopStartU *= topRate;
        segment->mTopEndU *= topRate;

        f32 startY = bottomY;
        f32 endY = bottomY + height + cBottomMargin;
        if (segment->mReachesTop) {
            if (segment->mIsTriangle) startY = segment->mTopStart.y;
        } else {
            const f32 y = segment->mIsBottom ? segment->mTopStart.y : segment->mEndCorner.y;
            endY = segment->mIsBottom ? segment->mTopEnd.y : segment->mStartCorner.y;
            if (y < endY) endY = y;
        }
        for (s32 j = triangleStartAt(i); j < endTriangle; j++) {
            const DynamicMeshTriangle* triangle = triangleAt(mesh, j);
            DynamicMeshTexCoords* texCoords = mesh->mTexCoordNum >= mesh->mTexCoordNumMax ? NULL : &mesh->mTexCoords[mesh->mTexCoordNum++];
            for (s32 k = 0; k < 3; k++) {
                const sead::Vector3f& point = triangle->mPoints[k];
                const f32 distance = calcDistanceInSegment(segment, point);
                const f32 bottomU = interpolate(distance, segment->mStartDistance, segment->mEndDistance, segment->mStartU, segment->mEndU);
                const f32 topU = interpolate(distance, segment->mTopStartDistance, segment->mTopEndDistance, segment->mTopStartU, segment->mTopEndU);
                const f32 u = interpolate(point.y, startY, endY, bottomU, topU);
                texCoords->mPoints[k].x = leftU + (rightU - leftU) * u;
                texCoords->mPoints[k].y = (point.y - bottomY) * (1.0f / (height + cBottomMargin));
            }
        }
    }
}

// The picture stays as it is; only the model moves.
static void moveModel(WallTracer* tracer, WallTraceArg* arg, DynamicMesh* mesh)
{
    tracer->mTraceAxes = arg->mAxes;
    const sead::Vector3f lastPosition = tracer->mTracePosition;
    sead::Vector3f position, move;
    position.setAdd(arg->mPosition, arg->mOffset);
    tracer->mTracePosition = position;
    move.setMul(row(tracer->mTraceAxes, 0), arg->mMove.x);
    tracer->mTracePosition.setAdd(tracer->mTracePosition, move);
    move.setMul(row(tracer->mTraceAxes, 1), arg->mMove.y);
    tracer->mTracePosition.setAdd(tracer->mTracePosition, move);
    tracer->mPosition = tracer->mTracePosition;
    tracer->mAxes = tracer->mTraceAxes;
    tracer->mSideNormals[1] = row(tracer->mTraceAxes, 2);
    tracer->mSideNormals[0] = tracer->mSideNormals[1];
    setModelMatrix(arg->mModel, tracer);
    move.setSub(tracer->mTracePosition, lastPosition);
    mesh->translate(&move);
}

void WallTracer::trace(WallTraceArg* arg)
{
    const u8 lastResult = mResult;
    if (arg->mKeepsMesh && lastResult) {
        DynamicMesh* mesh = ((DynamicMeshModel*)arg->mModel)->swapBuffers();
        if (mesh->mTriangleNum != 0) {
            moveModel(this, arg, mesh);
            return;
        }
    }

    ScopedFlag ignoresObstacles(&mIgnoresObstacles, arg->mIgnoresObstacles && lastResult);
    clearPolygons(&sWallTracerWork->mPolygons, &sWallTracerWork->mFreePolygons);
    clearPolygons(&sWallTracerWork->mBodyPolygons, &sWallTracerWork->mFreeBodyPolygons);
    sWallTracerWork->mClipTriangleNum = 0;

    const sead::Vector3f lastPosition = mPosition;
    const sead::Matrix33f lastAxes = mAxes;
    mTraceAxes = arg->mAxes;
    sead::Vector3f start;
    start.setAdd(arg->mPosition, arg->mOffset);
    mTracePosition = start;
    mWidth = arg->mRightWidth + arg->mLeftWidth;
    mHeight = arg->mHeight;
    mIgnoredActors = arg->mIgnoredActorNum == 0 ? NULL : (sead::PtrArrayImpl*)&arg->mIgnoredActorNum;
    mSidePolygons.clear();
    mUpPolygons.clear();
    mResult = 0;
    mActorId = arg->mActorId ? *arg->mActorId : 0;
    mPolygonIndex = arg->mPolygonIndex ? *arg->mPolygonIndex : -1;
    mHasHeightOffset = false;
    mIsWallUnknown = !arg->mActorId || !arg->mPolygonIndex;
    mMovedLength = 0.0f;
    mPolygon = NULL;

    const f32 reach = mWidth * arg->mRangeRate;
    resetBox(&mRange);
    sead::Vector3f corner;
    corner.x = reach;
    corner.y = arg->mMove.y > 0.0f ? arg->mHeight + arg->mMove.y * 1.1f : arg->mHeight;
    corner.z = reach;
    mRange.merge(&corner);
    corner.x = -reach;
    corner.y = arg->mMove.y < 0.0f ? arg->mMove.y * 1.1f : 0.0f;
    corner.z = -reach;
    mRange.merge(&corner);
    mRange.mMin.x += mTracePosition.x;
    mRange.mMin.y += mTracePosition.y;
    mRange.mMin.z += mTracePosition.z;
    mRange.mMax.x += mTracePosition.x;
    mRange.mMax.y += mTracePosition.y;
    mRange.mMax.z += mTracePosition.z;
    mWork = sWallTracerWork;
    mOtherPolygons = &sWallTracerWork->mBodyPolygons;
    mUnusedPolygons.mPtrNum = 0;

    sead::Vector3f center;
    center.x = (mRange.mMin.x + mRange.mMax.x) * 0.5f;
    center.y = (mRange.mMin.y + mRange.mMax.y) * 0.5f;
    center.z = (mRange.mMin.z + mRange.mMax.z) * 0.5f;
    const f32 sizeX = (mRange.mMax.x - mRange.mMin.x) * 0.5f;
    const f32 sizeY = (mRange.mMax.y - mRange.mMin.y) * 0.5f;
    const f32 sizeZ = (mRange.mMax.z - mRange.mMin.z) * 0.5f;
    f32 radius = sizeX > sizeY ? sizeX : sizeY;
    if (!(radius > sizeZ)) radius = sizeZ;
    mRangeCenter = center;
    mRangeRadius = radius;

    if (arg->mAreaWalls) {
        for (s32 i = 0; i < arg->mAreaWalls->mNum; i++) {
            const AreaWall& wall = arg->mAreaWalls->mWalls[i];
            if (!isNear(wall.mTriangle, mRangeCenter, mRangeRadius)) continue;
            WallPolygon* polygon = addPolygon(mWork);
            if (!mPolygon && wall.mOwnerId == mActorId && wall.mTriangle.mKclTriangle.mPrismIndex == mPolygonIndex) mPolygon = polygon;
            setPolygon(polygon, wall);
        }
    } else {
        WallTracerPolygonDelegate polygonDelegate;
        polygonDelegate.mOwner = this;
        (void (WallTracer::*&)(KclShape*, s32, s32))polygonDelegate.mFunction = &WallTracer::addKclPolygon;
        sCollisionMgr->visitPolygons(&center, (KclPolygonDelegate*)&polygonDelegate, 0x1F, radius, reach, 0xF, arg->mIsCacheUsed);
    }
    WallTracerShapeDelegate shapeDelegate;
    shapeDelegate.mOwner = this;
    (void (WallTracer::*&)(CollisionShape*, s32*))shapeDelegate.mFunction = &WallTracer::addShapePolygons;
    sCollisionMgr->visitShapes(&center, (CollisionShapeDelegate*)&shapeDelegate, 0x1F, radius, 0.0f, 0xF);
    if (mWork->mPolygons.mPtrNum == 0) return;

    CollisionShapeSphere sphere;
    sphere.mPosition = mTracePosition;
    sphere.mRadius = arg->mReach;
    sead::Vector3f position, normal;
    if (mPolygon) {
        if (!findPolygonAgain(this, &position, &normal, &sphere)) {
            mPolygon = NULL;
            turnAround(this);
        }
    } else if (arg->mActorId && *arg->mActorId != 0) {
        turnAround(this);
    }
    if (!mPolygon) {
        WallPolygon* nearest = findNearestPolygon(this, &position, &normal, &sphere, arg->mApproach);
        if (!nearest) return;
        mPolygon = nearest;
    }
    mTracePosition = position;
    turnAxesTo(this, normal);

    if (!isNearZero(arg->mMove.y, cMinMove)) moveUp(this, arg->mMove.y);
    if (!findTop(this)) return;
    mHasHeightOffset = !isNearZero(arg->mOffset.y, cMinMove);

    for (s32 i = 0; i < mWork->mPolygons.mPtrNum;) {
        const WallPolygon* polygon = mWork->mPolygons.at(i);
        if (isInRange(mRange, polygon->mTriangle)) {
            i++;
            continue;
        }
        if (mPolygon == polygon) return;
        removePolygon(&mWork->mPolygons, &mWork->mFreePolygons, i);
    }
    for (s32 i = 0; i < mOtherPolygons->mPtrNum;) {
        if (isInRange(mRange, mOtherPolygons->at(i)->mTriangle)) {
            i++;
        } else {
            removePolygon(mOtherPolygons, &mWork->mFreeBodyPolygons, i);
        }
    }

    if (!isNearZero(arg->mMove.x, cMinMove)) {
        moveSideways(this, arg->mMove.x);
        mIsMovingRight = arg->mMove.x > 0.0f;
    }
    mSegmentNum = 0;
    mTopSegmentNum = 0;
    const bool hasModel = arg->mModel != NULL;
    const f32 rest = mIsMovingRight ? traceRightFirst(false, hasModel, arg->mRightWidth, arg->mLeftWidth)
                                    : traceLeftFirst(false, hasModel, arg->mLeftWidth, arg->mRightWidth);
    if (rest > cMinMove) {
        mPosition = lastPosition;
        mAxes = lastAxes;
        mResult = lastResult ? 2 : 0;
        mActorId = arg->mActorId ? *arg->mActorId : 0;
        mPolygonIndex = arg->mPolygonIndex ? *arg->mPolygonIndex : -1;
        return;
    }

    mResult = 1;
    mActorId = mTraceActorId;
    mPolygonIndex = mPolygon->mTriangle.mKclTriangle.mPrismIndex;
    mPosition = mTracePosition;
    mAxes = mTraceAxes;
    u16 attribute = mPolygon->mTriangle.mAttribute;
    if ((attribute & cAttributeMask_Wall) != cWallAttribute_NoExit && !isExitFree(this, arg->mExitRadius)) {
        attribute = attribute & cAttributeMask_Kind | cWallAttribute_NoExit;
    }
    mAttribute = attribute;

    if (arg->mModel) {
        DynamicMesh* mesh = startMesh((DynamicMeshModel*)arg->mModel);
        collectClipTriangles(mWork->mPolygons);
        makeMesh(this, arg, mesh);
        setModelMatrix(arg->mModel, this);
        if (arg->mIsOnWall) mesh->smoothNormals(0.005f);
    }
}
