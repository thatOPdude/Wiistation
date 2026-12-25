/* GX Blue, unofficial r1283 modification. Render after the base texture.
 * This pass shares Menu_DrawImg's standard 2D projection and blend mode.
 * No texture uploads, heap traffic or per-pixel CPU work. */
#pragma once
#include "GUI/gui.h"
#include "settings/CSettings.h"
#include "video.h"
#include <math.h>
#include <ogc/lwp_watchdog.h>

namespace GXBlue {
inline void vertex(float x, float y, u8 a, bool core=false)
{
    GX_Position3f32(x,y,0);
    GX_Color4u8(core ? 191 : 15, 249,255,a);
}

inline void blueSky(float t, int opacity, float opening=0.f)
{
    GX_LoadProjectionMtx(FSProjection2D,GX_ORTHOGRAPHIC);
    GX_LoadPosMtxImm(FSModelView2D,GX_PNMTX0);
    GX_SetTevOp(GX_TEVSTAGE0,GX_PASSCLR);
    GX_SetVtxDesc(GX_VA_TEX0,GX_NONE);
    const float light = opacity/255.f*(.88f+.12f*sinf(3*t));
    for(int k=0;k<5;++k)
    {
        float y[81];
        for(int i=0;i<=80;++i)
        {
            const float u=i/80.f;
            y[i]=339-opening*100+(45-23*opening)*sinf(4.65f*u-.32f+.16f*k+.21f*sinf(t*2+k))
                +12*sinf(u*6+t*3+k*.65f)+6*cosf(u*9-t*2+k)+4*(k-2);
            float wave=262.f-35.f*cosf(3.9f*u-.4f+t*.78f+k*.13f)+
                       9.f*sinf(7.f*u+t*2+k*.7f)+4.f*(k-2);
            y[i]+=(wave-y[i])*opening;
        }
        for(int band=0;band<3;++band)
        {
            const float w=band==0 ? 28 : band==1 ? 7 : 1.35f;
            const u8 a=light*(band==0 ? 33 : band==1 ? 57 : 96);
            for(int side=-1;side<=1;side+=2)
            {
                GX_Begin(GX_TRIANGLESTRIP,GX_VTXFMT0,162);
                for(int i=0;i<=80;++i)
                {
                    vertex(i*8,y[i]+(side<0?-w:0),side<0?0:a,band==2);
                    vertex(i*8,y[i]+(side>0?w:0),side>0?0:a,band==2);
                }
                GX_End();
            }
        }
    }
    GX_Begin(GX_QUADS,GX_VTXFMT0,4*144);
    for(int i=0;i<144;++i)
    {
        float p=i*2.39996f, x=(i*137%653)+10*sinf(t+p);
        float y=343-opening*100+56*sinf(x*.0073f)-((i*73)%119)+28*cosf(p+2*t);
        float r=i%11 ? .56f : 1.04f;
        u8 a=light*(1-opening)*(128+100*sinf(4*t+p));
        vertex(x-r,y-r,a,true); vertex(x+r,y-r,a,true);
        vertex(x+r,y+r,a,true); vertex(x-r,y+r,a,true);
    }
    GX_End();
    GX_SetVtxDesc(GX_VA_TEX0,GX_DIRECT);
    GX_SetTevOp(GX_TEVSTAGE0,GX_MODULATE);
    // Restore the base image's centered transform for subsequent GUI draws.
    Mtx m;
    guMtxTrans(m,320.5f,240.5f,0);
    guMtxConcat(FSModelView2D,m,m);
    GX_LoadPosMtxImm(m,GX_PNMTX0);
}
}

class BlueBackground : public GuiImage {
    const bool animate;
public:
    explicit BlueBackground(GuiImageData *data, bool motion=true):GuiImage(data),animate(motion) {}
    void Draw() override
    {
        GuiImage::Draw();
        if(Settings.theme[0] || !IsVisible() || !GetAlpha()) return;
        const float t=animate && Settings.BlueMotion ?
            (ticks_to_millisecs(gettime())%48000)*(.000130899694f) : 0;
        GXBlue::blueSky(t,GetAlpha());
    }
};
