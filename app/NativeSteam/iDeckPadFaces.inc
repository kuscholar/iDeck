// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
// UIKit rendition of iDeck's TouchControlButton and TouchPadSurface, for the
// native ControlsWindow. Runtime integration and HID transport credits are in
// PROVENANCE.md. The transparent controller surface owns touches, not the glass.
#include "iDeckPadLayout.h"

@interface IDPadButton : NSObject
@property(nonatomic) IDPadKey key;
@property(nonatomic) UIView *face, *knob;
@property(nonatomic) UITouch *finger;
@property(nonatomic) CGPoint origin, value;
@property(nonatomic) uint32_t directions;
@property(nonatomic) NSTimeInterval began, ended;
@property(nonatomic) BOOL lit, linger, click;
@end
@implementation IDPadButton
@end

@interface ControlsView : UIView
@property(nonatomic) NSMutableArray<IDPadButton *> *buttons;
@property(nonatomic) UIVisualEffectView *surface;
@property(nonatomic) UIEdgeInsets lastInsets;
@property(nonatomic) CGSize lastSize;
@property(nonatomic) CGPoint cross;
@property(nonatomic) CGFloat arm;
- (void)rebuild;
@end
static UIWindow *window;
static ControlsView *view;
static bool keyboard;
#include "NativePad.inc"

// iDeck's four tints (ControlAction.padTint). Leave all other keys neutral.
static UIColor *idFaceTint(uint32_t button) {
    switch (button) {
        case PAD_A: return [UIColor colorWithRed:.36 green:.76 blue:.30 alpha:.55];
        case PAD_B: return [UIColor colorWithRed:.88 green:.28 blue:.24 alpha:.55];
        case PAD_X: return [UIColor colorWithRed:.24 green:.53 blue:.92 alpha:.55];
        case PAD_Y: return [UIColor colorWithRed:.96 green:.76 blue:.16 alpha:.55];
        default: return nil;
    }
}

static IDPadButton *idMakeFace(IDPadKey key, UIView *parent) {
    IDPadButton *button = [IDPadButton new];
    button.key = key;
    CGFloat d = key.size.height, radius = idPadCorner(key);
    UIColor *tint = idFaceTint(key.low);
    UIVisualEffectView *face;
    if (@available(iOS 26.0, *)) {
        UIGlassEffect *glass = [UIGlassEffect effectWithStyle:UIGlassEffectStyleRegular];
        glass.tintColor = tint;
        face = [[UIVisualEffectView alloc] initWithEffect:glass];
        face.cornerConfiguration = [UICornerConfiguration configurationWithRadius:[UICornerRadius fixedRadius:radius]];
    } else {
        face = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark]];
        face.contentView.backgroundColor = tint;
        face.layer.cornerRadius = radius;
        face.clipsToBounds = YES;
    }
    face.bounds = (CGRect){CGPointZero, key.size};
    face.center = key.center;
    face.userInteractionEnabled = NO;
    button.face = face;
    [parent addSubview:face];

    BOOL stick = key.face == IDStick;
    if (stick) {
        UIView *knob = [[UIView alloc] initWithFrame:CGRectMake(.29*d, .29*d, .42*d, .42*d)];
        knob.layer.cornerRadius = .21*d;
        knob.backgroundColor = UIColor.whiteColor;
        knob.alpha = .25;
        [face.contentView addSubview:knob];
        button.knob = knob;
    } else {
        face.layer.borderWidth = 1;
        face.layer.borderColor = [UIColor colorWithWhite:1 alpha:.28].CGColor;
    }
    NSString *name = [NSString stringWithUTF8String:key.label];
    if (key.face == IDArrow) {
        UIImageSymbolConfiguration *style = [UIImageSymbolConfiguration configurationWithPointSize:d*.40 weight:UIImageSymbolWeightSemibold];
        UIImageView *arrow = [[UIImageView alloc] initWithImage:[UIImage systemImageNamed:name withConfiguration:style]];
        arrow.frame = face.bounds;
        arrow.contentMode = UIViewContentModeCenter;
        arrow.tintColor = UIColor.whiteColor;
        [face.contentView addSubview:arrow];
    } else {
        UILabel *text = [[UILabel alloc] initWithFrame:face.bounds];
        text.text = name;
        text.textColor = UIColor.whiteColor;
        text.textAlignment = NSTextAlignmentCenter;
        text.adjustsFontSizeToFitWidth = YES;
        text.minimumScaleFactor = .65;
        CGFloat ratio = stick || key.face == IDTrackpad ? .14 : key.face == IDClick ? .36 :
                        key.face == IDShoulder ? .42 : .40;
        text.font = [UIFont systemFontOfSize:d*ratio weight:stick ? UIFontWeightRegular : UIFontWeightSemibold];
        [face.contentView addSubview:text];
    }
    return button;
}

@implementation ControlsView
- (instancetype)initWithFrame:(CGRect)frame {
    if ((self = [super initWithFrame:frame])) {
        self.multipleTouchEnabled = YES;
        self.buttons = [NSMutableArray new];
    }
    return self;
}

- (void)rebuild {
    self.lastInsets = self.safeAreaInsets;
    self.lastSize = self.bounds.size;
    [self.surface removeFromSuperview];
    self.surface = nil;
    [self.buttons removeAllObjects];
    on_screen = (Pad){0};
    publish();
    NSString *mode = game_shown && show_game ? @"controlsInGames" : @"controlsInSteam";
    if (!keyboard && [SAVED boolForKey:mode]) {
        UIEdgeInsets edge = self.lastInsets;
        IDPadLayout pad = idPadLayout(self.lastSize, edge.left, edge.right, edge.top, edge.bottom,
                                      [SAVED floatForKey:@"controlsSize"], [SAVED boolForKey:@"controlsTrackpad"],
                                      [SAVED boolForKey:@"controlsBack"]);
        self.cross = pad.cross;
        self.arm = pad.arm;
        UIVisualEffect *effect = nil;
        if (@available(iOS 26.0, *)) {
            UIGlassContainerEffect *group = [UIGlassContainerEffect new];
            group.spacing = 12;
            effect = group;
        }
        self.surface = [[UIVisualEffectView alloc] initWithEffect:effect];
        self.surface.frame = self.bounds;
        self.surface.userInteractionEnabled = NO;
        self.surface.alpha = [SAVED floatForKey:@"controlsAlpha"];
        [self addSubview:self.surface];
        for (unsigned i = 0; i < pad.count; ++i) {
            [self.buttons addObject:idMakeFace(pad.keys[i], self.surface.contentView)];
        }
    }
    IDeckOverlayChanged();
}

- (void)layoutSubviews {
    [super layoutSubviews];
    // Adding a glass container schedules a layout. Never reset a live finger
    // because of that pass; only real geometry changes invalidate contacts.
    if (!CGSizeEqualToSize(self.lastSize, self.bounds.size) || !UIEdgeInsetsEqualToEdgeInsets(self.lastInsets, self.safeAreaInsets))
        [self rebuild];
}

- (IDPadButton *)keyAt:(CGPoint)point {
    for (IDPadButton *item in self.buttons) if (idPadHit(item.key, point)) return item;
    return nil;
}

- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
    return [self keyAt:point] ? self : nil;
}

- (void)update {
    Pad state = {0};
    for (IDPadButton *item in self.buttons) {
        if (!item.finger && !item.linger) continue;
        IDPadKey key = item.key;
        if (key.face == IDArrow) {
            state.low |= item.directions;
        } else if (key.face == IDStick) {
            if (key.low == PAD_L3) { state.lx = axis(item.value.x); state.ly = axis(item.value.y); }
            else { state.rx = axis(item.value.x); state.ry = axis(item.value.y); }
            if (item.click) state.low |= key.low;
        } else if (key.face == IDTrackpad) {
            state.low |= PAD_RIGHT_TOUCH | (item.click ? PAD_RIGHT_CLICK : 0);
            state.right_x = axis(item.value.x);
            state.right_y = axis(item.value.y);
        } else {
            state.low |= key.low;
            state.high |= key.high;
            if (key.low == PAD_L2) state.lt = 32767;
            if (key.low == PAD_R2) state.rt = 32767;
        }
    }
    // Keep input independent from the visual pressed state. As in Alpha 8,
    // presses change immediately, with no spring or asynchronous animation.
    on_screen = state;
    publish();
    for (IDPadButton *item in self.buttons) {
        IDPadKey key = item.key;
        BOOL down = key.face == IDArrow ? (state.low & key.low) != 0 : item.finger || item.linger;
        if (item.knob) {
            CGFloat d = key.size.width;
            item.knob.center = CGPointMake((.5 + .29 * item.value.x)*d, (.5 - .29 * item.value.y)*d);
        }
        if (item.lit == down) continue;
        item.lit = down;
        if (item.knob) item.knob.alpha = down ? .55 : .25;
        else item.face.transform = down ? CGAffineTransformMakeScale(.92, .92) : CGAffineTransformIdentity;
    }
}

- (void)sample:(IDPadButton *)item at:(CGPoint)point {
    IDPadKey key = item.key;
    if (key.face == IDArrow) item.directions = idPadDirection(self.cross, self.arm, point);
    if (key.face == IDStick || key.face == IDTrackpad) item.value = idPadAxis(key, item.origin, point);
}

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    for (UITouch *touch in touches) {
        CGPoint point = [touch locationInView:self];
        IDPadButton *item = [self keyAt:point];
        if (!item || item.finger) continue;
        item.finger = touch;
        item.origin = point;
        item.began = CACurrentMediaTime();
        item.click = item.ended > 0 && touch.timestamp - item.ended < .3;
        item.linger = NO;
        // An initial landing anywhere inside one arrow is a cardinal press.
        if (item.key.face == IDArrow) item.directions = item.key.low;
        else [self sample:item at:point];
        if ([SAVED boolForKey:@"controlsTap"]) [tap impactOccurredWithIntensity:.5];
    }
    [self update];
}

- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    for (UITouch *touch in touches) {
        CGPoint point = [touch locationInView:self];
        for (IDPadButton *item in self.buttons) {
            if (item.finger != touch) continue;
            if (item.key.face == IDLetter) {
                IDPadButton *other = [self keyAt:point];
                if (other && other.key.face == IDLetter && !other.finger) {
                    other.finger = touch;
                    other.linger = NO;
                    other.began = CACurrentMediaTime();
                    item.finger = nil;
                }
            } else {
                [self sample:item at:point];
            }
            break;
        }
    }
    [self update];
}

- (void)finish:(NSSet<UITouch *> *)touches cancelled:(BOOL)cancelled {
    for (IDPadButton *item in self.buttons) {
        if (!item.finger || ![touches containsObject:item.finger]) continue;
        item.ended = cancelled ? 0 : item.finger.timestamp;
        item.finger = nil;
        item.value = CGPointZero;
        // Preserve the native runtime's minimum tap duration for games polling
        // once per frame. A cancelled touch or a detached layout releases now.
        double began = item.began, delay = .1 - (CACurrentMediaTime() - began);
        if (cancelled || delay <= 0 || item.key.face == IDStick || item.key.face == IDTrackpad) continue;
        item.linger = YES;
        __weak IDPadButton *pending = item;
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, delay * NSEC_PER_SEC), dispatch_get_main_queue(), ^{
            IDPadButton *button = pending;
            if (button.linger && button.began == began) {
                button.linger = NO;
                [self update];
            }
        });
    }
    [self update];
}
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self finish:touches cancelled:NO]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self finish:touches cancelled:YES]; }
@end
