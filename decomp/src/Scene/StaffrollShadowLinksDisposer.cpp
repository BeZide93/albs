#include "Scene/StaffrollShadowLinksDisposer.hpp"

#include "Scene/TaskStaffrollParts.hpp"
#include "Types.hpp"

StaffrollShadowLinksDisposer::~StaffrollShadowLinksDisposer()
{
    if (this == sStaffrollShadowLinksDisposer) {
        sStaffrollShadowLinksDisposer = NULL;
        sStaffrollShadowLinks = NULL;
    }
}
