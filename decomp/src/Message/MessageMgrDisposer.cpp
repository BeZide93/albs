#include "Message/MessageMgrDisposer.hpp"

#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

MessageMgrDisposer::~MessageMgrDisposer()
{
    if (this == sMessageMgrDisposer) {
        sMessageMgrDisposer = NULL;
        sMessageMgr = NULL;
    }
}
