void nn::snd::sendParameterToDsp()
{
    if (sIsSndSleeping || sIsSndWaitingForFinalize) return;
    if (sIsSndParameterSent) nn::snd::waitForDspSync();
    bool isHeadphoneConnected = *(const bool*)0x1FF810C0; // where the system writes it for every program
    sIsSndHeadphoneConnected = isHeadphoneConnected;
    sMasterSettings.setHeadphoneConnected(isHeadphoneConnected);
    sDspInterface.sendParameter();
    sIsSndParameterSent = true;
}
