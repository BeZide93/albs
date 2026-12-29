f32 H3dCurve::evaluate(f32 frame)
{
    typedef f32 (*Evaluator)(H3dCurve*, f32);
    Evaluator evaluator = (Evaluator)sH3dCurveEvaluators[mInterpolation * 8 + mFormat];
    return evaluator(this, wrapFrame(frame) - mStartFrame);
}
