#include "Gfx/DefaultShaderMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/CtpkFile.hpp"
#include "Types.hpp"

DefaultShaderMgrDisposer::~DefaultShaderMgrDisposer()
{
    if (this == sDefaultShaderMgrDisposer) {
        sDefaultShaderMgrDisposer = NULL;
        sDefaultShaderMgr = NULL;
    }
}
