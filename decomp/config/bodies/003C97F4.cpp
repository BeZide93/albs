s32 nn::fs::cmdGetFormatInfo(s32* session, s32* outTotalSize, s32* outDirectoryNumMax, s32* outFileNumMax, bool* outIsDuplicateAll, s32 archiveId, s32 pathType, void* path, s32 pathSize)
{
    s32* commandBuffer = (s32*)(tls() + 0x80);
    commandBuffer[0] = 0x84500C2;
    commandBuffer[1] = archiveId;
    commandBuffer[2] = pathType;
    commandBuffer[3] = pathSize;
    commandBuffer[4] = pathSize << 14 | 2;
    commandBuffer[5] = (s32)path;
    s32 unused;
    s32 result = ::svc<0x32, 1>(unused, *session);
    if (result < 0) return result;
    *outTotalSize = commandBuffer[2];
    *outDirectoryNumMax = commandBuffer[3];
    *outFileNumMax = commandBuffer[4];
    *(u8*)outIsDuplicateAll = commandBuffer[5];
    return commandBuffer[1];
}
