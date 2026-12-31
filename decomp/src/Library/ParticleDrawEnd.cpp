#include "Library/ParticleDrawEnd.hpp"

#include "Library/EmitterComplexCalc.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/ParticleUpdates.hpp"

void nw::eft::drawParticleWithRotation(nw::eft::Particle* particle)
{
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mRotationW = 0.0f;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::addParticleToBatch();
}

void nw::eft::drawPrimitive(nw::eft::Particle* particle)
{
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::writePrimitive(particle);
}
