void MapMgr::updateModelAlpha(s32 room, ActorModel* model)
{
    f32 alpha = model->mAlpha;
    s32 priorityOffset = 0;
    if (mRooms != NULL && room < mRooms->mRoomNum) {
        const MapRoom& mapRoom = mRooms->mRooms[room];
        alpha = mapRoom.mFade * alpha;
        priorityOffset = mapRoom.mFadePriority;
    }
    model->setDrawAlpha(alpha < 1.0f ? priorityOffset : 0, alpha);
}
