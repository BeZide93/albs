extern TimeoutConstants sDemoMgrTimeouts;
extern sead::SafeString sArrowPaneNames50[4];
extern DemoLightParam sDemo0LightParams[3];
extern DemoLightParam sDemo1LightParams[9];
extern DemoLightParam sDemo2LightParams[6];
extern DemoLightParam sDemo3LightParams[12];
extern DemoLightParam sDemo4LightParams[7];
extern DemoLightParam sDemo5LightParams[4];
extern DemoLightParam sDemo6LightParams[11];
extern DemoLightParam sDemo7LightParams[22];
extern DemoLightParam sDemo8LightParams[8];
extern sead::Color4f sDemo0ActorLights[3];
extern sead::Color4f sDemo1ActorLights[2];
extern sead::Color4f sDemo2ActorLights[3];
extern sead::Color4f sDemo3ActorLights[5];
extern sead::Color4f sDemo4ActorLights[3];
extern sead::Color4f sDemo5ActorLights[1];
extern sead::Color4f sDemo6ActorLights[1];
extern sead::Color4f sDemo7ActorLights[1];
extern sead::Color4f sDemo8ActorLights[4];

// The colors from the highest byte: red, green, blue, alpha.
static void set(DemoLightParam* param, u32 diffuse, u32 ambient, u32 specular0, u32 specular1, f32 near, f32 far)
{
    (u32&)param->mDiffuse = diffuse;
    (u32&)param->mAmbient = ambient;
    (u32&)param->mSpecular0 = specular0;
    (u32&)param->mSpecular1 = specular1;
    param->mNear = near;
    param->mFar = far;
}

void initDemoMgrStatics()
{
    sDemoMgrTimeouts.mInfiniteLow = -1;
    sDemoMgrTimeouts.mInfiniteHigh = -1;
    sDemoMgrTimeouts.mZeroLow = 0;
    sDemoMgrTimeouts.mZeroHigh = 0;

    new (&sArrowPaneNames50[0]) sead::SafeString("N_ArrowT_00");
    new (&sArrowPaneNames50[1]) sead::SafeString("N_ArrowB_00");
    new (&sArrowPaneNames50[2]) sead::SafeString("N_ArrowL_00");
    new (&sArrowPaneNames50[3]) sead::SafeString("N_ArrowR_00");

    set(&sDemo0LightParams[0], 0xC88E25FF, 0x200E2D00, 0xE76A6AFF, 0x783668FF, 27.0f, 6.0f);
    set(&sDemo0LightParams[1], 0xFF9A9AFF, 0x00000000, 0xFF0606FF, 0xF8392EFF, 70.0f, 40.0f);
    set(&sDemo0LightParams[2], 0xDC735AFF, 0x00000000, 0xFF0000FF, 0xDC9619FF, 27.0f, 6.0f);

    set(&sDemo1LightParams[0], 0x8C8056FF, 0x00000000, 0x926C4CFF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[1], 0x804000FF, 0x00000000, 0xD89E6AFF, 0x026C64FF, 30.0f, 10.0f);
    set(&sDemo1LightParams[2], 0x1F1A4FFF, 0x00000000, 0xEABCE5FF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[3], 0xAC7DA0FF, 0x00000000, 0x7E4378FF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[4], 0x716746FF, 0x00000000, 0x926C4CFF, 0xB2804CFF, 7.0f, 4.5f);
    set(&sDemo1LightParams[5], 0x716746FF, 0x00000000, 0x926C4CFF, 0xB2804CFF, 7.5f, 6.0f);
    set(&sDemo1LightParams[6], 0x804000FF, 0x00000000, 0xD89E6AFF, 0x026C64FF, 10.0f, 8.0f);
    set(&sDemo1LightParams[7], 0xAA9B68FF, 0x00000000, 0xB6855CFF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[8], 0x887639FF, 0x1F141400, 0xEFD2BAFF, 0xFED2A5FF, 40.0f, 10.0f);

    set(&sDemo2LightParams[0], 0x6E6952FF, 0x00000000, 0x887089FF, 0x708CAAFF, 27.0f, 6.0f);
    set(&sDemo2LightParams[1], 0x524A46FF, 0x00000000, 0x548476FF, 0x686A33FF, 7.5f, 6.0f);
    set(&sDemo2LightParams[2], 0xBF4CC2FF, 0x0C0B0D00, 0xDC47E4FF, 0x3A1984FF, 3.0f, 2.0f);
    set(&sDemo2LightParams[3], 0x5B5246FF, 0x09080800, 0xF350E4FF, 0x58336AFF, 4.0f, 2.8f);
    set(&sDemo2LightParams[4], 0x524A46FF, 0x00000000, 0x548476FF, 0x686A33FF, 4.0f, 3.3f);
    set(&sDemo2LightParams[5], 0x6E6952FF, 0x00000000, 0xEB31F3FF, 0xD418E0FF, 27.0f, 6.0f);

    set(&sDemo3LightParams[0], 0xC8BB25FF, 0x0E2D1500, 0x6A77E7FF, 0x643578FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[1], 0x338AA8FF, 0x28080800, 0x06FFF4FF, 0xF82D89FF, 70.0f, 40.0f);
    set(&sDemo3LightParams[2], 0x338AA8FF, 0x28080800, 0x06FFF4FF, 0xF82D89FF, 18.0f, 12.0f);
    set(&sDemo3LightParams[3], 0xA0C7FAFF, 0x3A17A200, 0x00CDFFFF, 0x19DC38FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[4], 0x6E7270FF, 0x00000000, 0x99948EFF, 0x999288FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[5], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[6], 0x201327FF, 0x00000000, 0x1A4D33FF, 0x1E4C32FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[7], 0x797F7CFF, 0x0C001600, 0x8380B0FF, 0x4C527BFF, 40.0f, 30.0f);
    set(&sDemo3LightParams[8], 0x8B9293FF, 0x180F1300, 0x99948EFF, 0x999288FF, 40.0f, 34.0f);
    set(&sDemo3LightParams[9], 0x5A4C33FF, 0x39001400, 0x808066FF, 0x664C33FF, 15.0f, 1.0f);
    set(&sDemo3LightParams[10], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 17.0f, 6.0f);
    set(&sDemo3LightParams[11], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 20.0f, 6.0f);

    set(&sDemo4LightParams[0], 0x906230FF, 0x00000000, 0x7C5852FF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo4LightParams[1], 0x5E2D1CFF, 0x00000000, 0x646A52FF, 0x666A4EFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[2], 0x2C2219FF, 0x00000000, 0x16251FFF, 0x20331FFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[3], 0xD37E33FF, 0x00000000, 0x7C581FFF, 0x66661FFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[4], 0xA48C69FF, 0x00000000, 0x495852FF, 0x536652FF, 0.0f, 0.0f);
    set(&sDemo4LightParams[5], 0x2A2F17FF, 0x00000000, 0x49251FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[6], 0x26141BFF, 0x1C0E1500, 0x7E6954FF, 0x663352CC, 0.0f, 0.0f);

    set(&sDemo5LightParams[0], 0x6E7270FF, 0x09040400, 0x99948EFF, 0x999288FF, 20.0f, 6.0f);
    set(&sDemo5LightParams[1], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 12.0f, 6.0f);
    set(&sDemo5LightParams[2], 0x6E7270FF, 0x08040400, 0x99948EFF, 0x999288FF, 29.0f, 17.0f);
    set(&sDemo5LightParams[3], 0x352A15FF, 0x00000000, 0x808066FF, 0x664C33FF, 47.0f, 10.0f);

    set(&sDemo6LightParams[0], 0x6E7270FF, 0x00000000, 0x99948EFF, 0x999288FF, 100.0f, 86.0f);
    set(&sDemo6LightParams[1], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 100.0f, 86.0f);
    set(&sDemo6LightParams[2], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 50.0f, 40.0f);
    set(&sDemo6LightParams[3], 0x241D10FF, 0x00000000, 0x808066FF, 0x664C33FF, 60.0f, 50.0f);
    set(&sDemo6LightParams[4], 0x818C87FF, 0x11060600, 0xF9CE9CFF, 0xECC68FFF, 100.0f, 86.0f);
    set(&sDemo6LightParams[5], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 90.0f, 80.0f);
    set(&sDemo6LightParams[6], 0x6E7270FF, 0x120A1000, 0x99948EFF, 0x999288FF, 70.0f, 54.0f);
    set(&sDemo6LightParams[7], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 70.0f, 60.0f);
    set(&sDemo6LightParams[8], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 50.0f, 40.0f);
    set(&sDemo6LightParams[9], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 100.0f, 65.0f);
    set(&sDemo6LightParams[10], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 80.0f, 10.0f);

    set(&sDemo7LightParams[0], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 22.0f, 6.0f);
    set(&sDemo7LightParams[1], 0x697270FF, 0x06000000, 0x99948EFF, 0x999288FF, 10.1f, 7.0f);
    set(&sDemo7LightParams[2], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 25.0f, 6.0f);
    set(&sDemo7LightParams[3], 0x6E7270FF, 0x18101300, 0x99948EFF, 0x999288FF, 27.0f, 4.0f);
    set(&sDemo7LightParams[4], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 27.0f, 6.0f);
    set(&sDemo7LightParams[5], 0x6E7270FF, 0x0A000000, 0x716C66FF, 0x999288FF, 27.0f, 6.0f);
    set(&sDemo7LightParams[6], 0x6E7270FF, 0x00000000, 0x99948EFF, 0x999288FF, 14.3f, 4.9f);
    set(&sDemo7LightParams[7], 0x6E7250FF, 0x150C1500, 0x99948EFF, 0x999288FF, 20.0f, 4.0f);
    set(&sDemo7LightParams[8], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 18.0f, 7.0f);
    set(&sDemo7LightParams[9], 0x6E725AFF, 0x170F1200, 0x99948EFF, 0x999288FF, 20.0f, 1.0f);
    set(&sDemo7LightParams[10], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 16.0f, 10.0f);
    set(&sDemo7LightParams[11], 0x81795EFF, 0x190C1700, 0x99948EFF, 0x999288FF, 20.0f, 5.5f);
    set(&sDemo7LightParams[12], 0x5A4C41FF, 0x00000000, 0x808066FF, 0x664C33FF, 15.0f, 10.0f);
    set(&sDemo7LightParams[13], 0x6E725AFF, 0x1A101000, 0x66594BFF, 0x999288FF, 3.0f, 1.0f);
    set(&sDemo7LightParams[14], 0x6A6E66FF, 0x08000600, 0x99948EFF, 0x999288FF, 8.0f, 7.0f);
    set(&sDemo7LightParams[15], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 17.0f, 6.5f);
    set(&sDemo7LightParams[16], 0x66685BFF, 0x0E0A0D00, 0x66615BFF, 0x999288FF, 30.0f, 9.0f);
    set(&sDemo7LightParams[17], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 14.5f, 11.0f);
    set(&sDemo7LightParams[18], 0x69725BFF, 0x0A090900, 0x665D52FF, 0x695E4FFF, 20.0f, 6.0f);
    set(&sDemo7LightParams[19], 0x697270FF, 0x140A1400, 0x99948EFF, 0x999288FF, 10.1f, 8.0f);
    set(&sDemo7LightParams[20], 0x8A7E6AFF, 0x12080800, 0x99948EFF, 0x999288FF, 20.0f, 0.0f);
    set(&sDemo7LightParams[21], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 22.0f, 3.0f);

    set(&sDemo8LightParams[0], 0x2A2F17FF, 0x00000000, 0x49251FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[1], 0x0F130AFF, 0x00000000, 0x33331FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[2], 0x796752FF, 0x00000000, 0x666652FF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo8LightParams[3], 0x754E3DFF, 0x00000000, 0x33331FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[4], 0xA0BEC8FF, 0x00000000, 0x999985FF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo8LightParams[5], 0x272119FF, 0x00000000, 0x33331FFF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo8LightParams[6], 0x2A1B0FFF, 0x00000000, 0x33331FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[7], 0x585443FF, 0x00000000, 0x646A52FF, 0x666A4EFF, 0.0f, 0.0f);

    new (&sDemo0ActorLights[0]) sead::Color4f(0.1176471f, 0.1019608f, 0.09019608f);
    new (&sDemo0ActorLights[1]) sead::Color4f(0.2f, 0.1333333f, 0.2352941f);
    new (&sDemo0ActorLights[2]) sead::Color4f(0.28f, 0.23f, 0.3f);
    new (&sDemo1ActorLights[0]) sead::Color4f(0.0824f, 0.1686f, 0.2078f);
    new (&sDemo1ActorLights[1]) sead::Color4f(0.1254902f, 0.1058824f, 0.03137255f);
    new (&sDemo2ActorLights[0]) sead::Color4f(0.25f, 0.248f, 0.109f);
    new (&sDemo2ActorLights[1]) sead::Color4f(0.2588235f, 0.2509804f, 0.1058824f);
    new (&sDemo2ActorLights[2]) sead::Color4f(0.372549f, 0.3647059f, 0.1568628f);
    new (&sDemo3ActorLights[0]) sead::Color4f(0.1176471f, 0.1019608f, 0.09019608f);
    new (&sDemo3ActorLights[1]) sead::Color4f(0.1019608f, 0.1764706f, 0.1882353f);
    new (&sDemo3ActorLights[2]) sead::Color4f(0.1607843f, 0.1882353f, 0.1019608f);
    new (&sDemo3ActorLights[3]) sead::Color4f(0.04705882f, 0.1529412f, 0.2509804f);
    new (&sDemo3ActorLights[4]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo4ActorLights[0]) sead::Color4f(0.368f, 0.3098f, 0.263f);
    new (&sDemo4ActorLights[1]) sead::Color4f(0.218f, 0.171f, 0.208f);
    new (&sDemo4ActorLights[2]) sead::Color4f(0.114f, 0.049f, 0.075f);
    new (&sDemo5ActorLights[0]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo6ActorLights[0]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo7ActorLights[0]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo8ActorLights[0]) sead::Color4f(0.329f, 0.334f, 0.334f);
    new (&sDemo8ActorLights[1]) sead::Color4f(0.171f, 0.11f, 0.143f);
    new (&sDemo8ActorLights[2]) sead::Color4f(0.114f, 0.049f, 0.075f);
    new (&sDemo8ActorLights[3]) sead::Color4f(0.223f, 0.171f, 0.18f);
}
