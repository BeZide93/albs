#include "Library/ParticleGravity.hpp"

#include "Library/ParticleUpdates.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void nw::eft::updateGravity(nw::eft::Particle* particle)
{
    nw::eft::addGravity(particle);
}

void nw::eft::addGravity(nw::eft::Particle* particle)
{
    nw::eft::EmitterData* data = particle->mData;
    f32 x = particle->mVelocity.x;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 x2 = data->mGravity.x;
    if (!data->mIsGravityInWorld) {
        f32 x3 = y + data->mGravity.y;
        f32 x4 = z + data->mGravity.z;
        particle->mVelocity.x = x + x2;
        particle->mVelocity.y = x3;
        particle->mVelocity.z = x4;
        return;
    }
    sead::Matrix34f* matrixRT = particle->mMatrixRT;
    f32 y2 = data->mGravity.y;
    f32 z2 = data->mGravity.z;
    f32 x5 = y2 * matrixRT->m[1][2] + z2 * matrixRT->m[2][2] + (z + x2 * matrixRT->m[0][2]);
    f32 x6 = y2 * matrixRT->m[1][1] + z2 * matrixRT->m[2][1] + (y + x2 * matrixRT->m[0][1]);
    particle->mVelocity.x = y2 * matrixRT->m[1][0] + z2 * matrixRT->m[2][0] + (x + x2 * matrixRT->m[0][0]);
    particle->mVelocity.y = x6;
    particle->mVelocity.z = x5;
}
