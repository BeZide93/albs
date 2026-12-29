#include "Actor/AreaChangeGroundBody.hpp"

#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Raw.hpp"
#include "Types.hpp"

AreaChangeGroundBody::~AreaChangeGroundBody()
{

}

bool AreaChangeGroundBody::checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query, CollisionShapeSphere* sphere)
{
    CollisionShape* shape = mShape;
    if (shape && !(shape->mPosition.y + field<f32>(shape, 0x58) * 0.5f > sphere->mPosition.y)) return CollisionBody::checkSphere(correction, query, sphere);
    return false;
}
