// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
// Included by check-native-steam-pad.py after the pinned runtime's Pads.h.
#include "iDeckPadLayout.h"

static IDPadKey keyNamed(IDPadLayout layout, const char *label) {
    for (unsigned i = 0; i < layout.count; ++i)
        if (!strcmp(layout.keys[i].label, label)) return layout.keys[i];
    assert(!"Missing pad key");
    return (IDPadKey){0};
}

static void checkGeometry(CGSize size, CGFloat side, CGFloat bottom, double zoom, bool rear, bool touch) {
    IDPadLayout pad = idPadLayout(size, side, side, 0, bottom, zoom, touch, rear);
    assert(pad.count == (rear ? 22 : 18));
    assert(keyNamed(pad, "LT").low == PAD_L2 && keyNamed(pad, "LB").low == PAD_L1);
    assert(keyNamed(pad, "RT").low == PAD_R2 && keyNamed(pad, "RB").low == PAD_R1);
    assert(keyNamed(pad, "L3").low == PAD_L3 && keyNamed(pad, "R3").low == PAD_R3);
    assert(keyNamed(pad, "START").low == PAD_MENU && keyNamed(pad, "SELECT").low == PAD_VIEW);
    assert(keyNamed(pad, "LS").face == IDStick);
    if (touch) assert(keyNamed(pad, "PAD").low == PAD_RIGHT_CLICK);
    else assert(keyNamed(pad, "RS").face == IDStick);
    if (rear) {
        assert(keyNamed(pad, "L4").high == PAD_HIGH_L4 && keyNamed(pad, "R4").high == PAD_HIGH_R4);
        assert(keyNamed(pad, "L5").low == PAD_L5 && keyNamed(pad, "R5").low == PAD_R5);
    }
    for (unsigned i = 0; i < pad.count; ++i) {
        IDPadKey key = pad.keys[i];
        CGPoint p = key.center;
        assert(idPadHit(key,p));
        assert(p.x - key.size.width/2 >= side && p.x + key.size.width/2 <= size.width-side);
        assert(p.y - key.size.height/2 >= 0 && p.y + key.size.height/2 <= size.height-bottom);
        assert(!idPadHit(key, CGPointMake(size.width/2, size.height/2)));
        for (unsigned j = i+1; j < pad.count; ++j) {
            IDPadKey other = pad.keys[j];
            assert(!idPadHit(other, p));
            assert(fabs(other.center.x - p.x) >= (key.size.width + other.size.width)/2 ||
                   fabs(other.center.y - p.y) >= (key.size.height + other.size.height)/2 ||
                   (key.face == IDLetter && other.face == IDLetter &&
                    hypot(other.center.x - p.x, other.center.y - p.y) > key.size.width));
        }
    }
}

static void checkPadLayout(void) {
    CGFloat screens[][4] = {
        {874,402,59,21}, {932,430,59,21}, {956,440,62,21}, {871,669,0,21},
        {669,669,0,21}, {781.5,634.5,38,24}, {1280,720,0,0}, {1024,768,0,20},
        {568,320,0,0}, {667,375,0,0}, {440,956,0,34}, {844,390,47,21}
    };
    for (unsigned i=0; i < sizeof(screens)/sizeof(screens[0]); ++i)
        for (int zoom=85; zoom<=115; zoom+=5)
            for (int mode=0; mode<4; ++mode)
                checkGeometry(CGSizeMake(screens[i][0],screens[i][1]), screens[i][2], screens[i][3],
                              zoom/100., (mode & 1)!=0, (mode & 2)!=0);

    // Alpha 8's referencePhone at 100%. Check names, centres and the real
    // visual sizes independent of the control's editor diameter.
    IDPadLayout pad = idPadLayout(CGSizeMake(874,402),59,59,0,21,1,false,false);
    const CGFloat k=402./400.;
    IDPadKey stick=keyNamed(pad,"LS"), shoulder=keyNamed(pad,"LT");
    assert(fabs(stick.center.x - (59+76*k)) < 1e-7);
    assert(fabs(stick.center.y - (381-58.4*k)) < 1e-7);
    assert(fabs(shoulder.size.width - 64*.88*1.6*k) < 1e-7);
    assert(fabs(keyNamed(pad,"SELECT").size.height - 24*k) < 1e-7);
    assert(fabs(keyNamed(pad,"L3").size.width - 64*.62*.8*k) < 1e-7);
    assert(keyNamed(pad,"A").center.y > keyNamed(pad,"B").center.y);
    assert(keyNamed(pad,"Y").center.y < keyNamed(pad,"X").center.y);
    assert(keyNamed(pad,"arrowtriangle.up.fill").low == PAD_UP);
    CGPoint start=CGPointMake(65,87);
    assert(CGPointEqualToPoint(idPadAxis(stick,start,start),CGPointZero));
    CGPoint diag=idPadAxis(stick,start,CGPointMake(265,-113));
    assert(fabs(diag.x-diag.y)<1e-7 && fabs(hypot(diag.x,diag.y)-1)<1e-7);
    assert(idPadDirection(pad.cross,pad.arm,pad.cross)==0);
    assert(idPadDirection(pad.cross,pad.arm,CGPointMake(pad.cross.x+25,pad.cross.y-25))==(PAD_RIGHT|PAD_UP));
    assert(idPadHit(shoulder,CGPointMake(shoulder.center.x+shoulder.size.width*.48,shoulder.center.y)));
    puts("PASS Alpha 8 reference, controller mapping, 336 layouts, safe bounds, non-overlap and touch vectors");
}
