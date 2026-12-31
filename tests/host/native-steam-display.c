// SPDX-License-Identifier: GPL-3.0-or-later
#include <assert.h>
#include <stdio.h>
#include "Display.h"

static void check(double w, double h) {
    IDeckSize browser = IDeckSteamSize(w,h), game = IDeckGameSize(w,h);
    assert(browser.width >= 1280 && browser.width <= 1920);
    assert(browser.height >= 480 && browser.height <= 1280);
    assert((browser.width|browser.height|game.width|game.height) % 2 == 0);
    IDeckScale scale = IDeckSteamScale(w,h,browser);
    // When the window is stationary, horizontal and vertical pixel density
    // should differ only by the rounding of the backing dimensions.
    assert(fabs(scale.sx / scale.sy - 1) <= .0021);
    assert(game.width * game.height <= 1280 * 720);
    assert(game.width * game.height >= 1280 * 720 * .78);
    assert(fabs((double)game.width / game.height * h / w - 1) < .0021);
    for (int i = 0; i <= 4; ++i) for (int j = 0; j <= 4; ++j) {
        double x = browser.width * i / 4., y = browser.height * j / 4.;
        assert(fabs(x * scale.sx - w * i / 4.) < 1e-8);
        assert(fabs(y * scale.sy - h * j / 4.) < 1e-8);
        assert(fabs(w * i / 4. / scale.sx - x) < 1e-8);
        assert(fabs(h * j / 4. / scale.sy - y) < 1e-8);
    }
}
int main(void) {
    assert(!IDeckLandscape(0,0) && !IDeckLandscape(669,871) && !IDeckLandscape(INFINITY,300));
    assert(IDeckSteamSize(0,0).height == 800 && IDeckGameSize(0,0).height == 720);
    for (int n=1000; n<=4000; ++n) check(n, 1000.);
    double screens[][2]={{871,669},{669,669},{932,430},{956,440},{1024,768},{1280,720},{834,660},{781.5,634.5}};
    for (size_t i = 0; i < sizeof screens / sizeof screens[0]; i++) {
        double w=screens[i][0], h=screens[i][1];
        check(w,h);
        IDeckSize page=IDeckSteamSize(w,h), game=IDeckGameSize(w,h);
        printf("%.1f x %.1f: Steam %d x %d / game %d x %d / fit gap %.3f pt\n",w,h,page.width,page.height,game.width,game.height,
            fmax(w-h*game.width/game.height,h-w*game.height/game.width));
        IDeckScale next=IDeckSteamScale(956,440,page);
        assert(fabs(page.width*next.sx-956)<1e-8 && fabs(page.height*next.sy-440)<1e-8);
    }
    puts("PASS window coverage, point mapping and default game budget");
}
