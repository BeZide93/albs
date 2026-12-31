#include "Library/EffectShaderProgram.hpp"

#include "Library/EffectShaderProgramCommands.hpp"
#include "Types.hpp"

void nw::eft::ShaderProgram::init(u32* commands, nw::eft::ResShaderProgram* resource)
{
    if (!commands || resource->mCommandNum == 0) return;
    setCommands(commands, resource);
}

nw::eft::ShaderProgram::ShaderProgram()
{
    unk0 = 0;
    mCommands = NULL;
    mCommandNum = 0;
    mIsCommandsExternal = false;
}
