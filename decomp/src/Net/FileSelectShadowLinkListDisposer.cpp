#include "Net/FileSelectShadowLinkListDisposer.hpp"

#include "Net/FileSelectShadowLinkListCreate.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Types.hpp"

FileSelectShadowLinkListDisposer::~FileSelectShadowLinkListDisposer()
{
    if (this == sFileSelectShadowLinksDisposer) {
        sFileSelectShadowLinksDisposer = NULL;
        sFileSelectShadowLinks = NULL;
    }
}
