void ObjGoroIwa::executeLava()
{
    if (mPosition.y < mLavaY - 2.5f) {
        if (mPointIndex == 0) {
            restart();
        } else {
            mStateMachine.change(cState_Wait);
        }
    } else if (mPosition.y >= mPrevPosition.y && mPosition.y > mLavaY + 1.0f) {
        mStateMachine.change(cState_Free);
    }
}
