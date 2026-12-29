#include "Library/ParticleDrawEndMatrix.hpp"

#include "Library/EmitterComplexCalc.hpp"
#include "Library/ParticleUpdates.hpp"

void nw::eft::drawPrimitiveWithMatrix(nw::eft::Particle* particle)
{
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::writePrimitive(particle);
}
