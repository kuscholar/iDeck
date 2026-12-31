// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
//
// iDeck's floating menu. Preference keys and input contexts interoperate with
// DroidDeck-iOS v0.3.22 app/Controls.m. Thanks to its authors. See PROVENANCE.md.
#if IDECK_NATIVE_STEAM
import UIKit

@MainActor
@_cdecl("IDeckAttachOverlay")
public func IDeckAttachOverlay(_ pointer: UnsafeMutableRawPointer) {
    let window = Unmanaged<UIWindow>.fromOpaque(pointer).takeUnretainedValue()
    if FloatingMenu.current?.superview !== window {
        FloatingMenu.current?.removeFromSuperview()
        let menu = FloatingMenu(frame: window.bounds)
        window.addSubview(menu)
        FloatingMenu.current = menu
        // The controller surface may finish its first layout after attachment.
        DispatchQueue.main.async { [weak menu] in menu?.setNeedsLayout() }
    }
    IDeckOverlayChanged()
}

@MainActor
@_cdecl("IDeckOverlayChanged")
public func IDeckOverlayChanged() {
    FloatingMenu.current?.refresh()
}

// Remember the side and the vertical fraction of the usable travel, so a
// rotation, a different cutout or resized touch controls cannot strand the HUD.
private struct OverlayDock {
    static let diameter: CGFloat = 46
    let area: CGRect
    let left: Bool
    let fraction: CGFloat

    init(area: CGRect, left: Bool, fraction: CGFloat) {
        self.area = area
        self.left = left
        self.fraction = fraction.isFinite ? min(1, max(0, fraction)) : 0
    }

    private var travel: CGRect {
        area.insetBy(dx: min(area.width / 2, Self.diameter / 2), dy: min(area.height / 2, Self.diameter / 2))
    }

    func clamp(_ point: CGPoint) -> CGPoint {
        CGPoint(x: min(travel.maxX, max(travel.minX, point.x)), y: min(travel.maxY, max(travel.minY, point.y)))
    }

    func dropping(at point: CGPoint) -> OverlayDock {
        OverlayDock(area: area, left: point.x < area.midX, fraction: (point.y - travel.minY) / max(1, travel.height))
    }

    func parked(occupied: (CGPoint) -> Bool) -> CGPoint {
        let edge = CGPoint(x: left ? travel.minX : travel.maxX, y: travel.minY + travel.height * fraction)
        var candidate = edge
        // Ask the actual control view about hits. Avoid carrying a second copy
        // of the stick, shoulder and button layout in the menu.
        while abs(candidate.x - edge.x) <= travel.width * 0.38 {
            if !occupied(candidate) { return candidate }
            candidate.x += left ? 12 : -12
        }
        return edge
    }

    func panelFrame(at point: CGPoint, height: CGFloat) -> CGRect {
        let width = min(340, area.width)
        let h = min(height, area.height)
        let offset = Self.diameter / 2 + 10
        let x = left ? point.x + offset : point.x - offset - width
        return CGRect(x: min(area.maxX - width, max(area.minX, x)),
                      y: min(area.maxY - h, max(area.minY, point.y - h / 2)), width: width, height: h)
    }
}

@MainActor
private final class FloatingMenu: UIView {
    static weak var current: FloatingMenu?
    private let defaults = UserDefaults.standard
    private let handle = UIButton(type: .custom)
    private var panel: ControlPanel?
    private var dragOrigin: CGPoint?
    private var fade: DispatchWorkItem?
    private var context: Int32 = 0
    private var game: Bool { context == 1 }
    private var showingPad: Bool {
        context != 2 && defaults.bool(forKey: game ? "controlsInGames" : "controlsInSteam")
    }
    private var dock: OverlayDock {
        let safe = bounds.inset(by: safeAreaInsets)
        return OverlayDock(area: safe.insetBy(dx: 8, dy: 8),
                           left: defaults.bool(forKey: "ideck.overlay.left"),
                           fraction: CGFloat(defaults.double(forKey: "ideck.overlay.y")))
    }

    override init(frame: CGRect) {
        super.init(frame: frame)
        autoresizingMask = [.flexibleWidth, .flexibleHeight]
        backgroundColor = .clear
        isOpaque = false
        overrideUserInterfaceStyle = .dark
        layer.zPosition = 1
        handle.bounds.size = CGSize(width: OverlayDock.diameter, height: OverlayDock.diameter)
        handle.backgroundColor = UIColor(red: 0.035, green: 0.08, blue: 0.13, alpha: 0.93)
        handle.layer.cornerRadius = OverlayDock.diameter / 2
        handle.layer.borderWidth = 1
        handle.layer.shadowColor = UIColor.black.cgColor
        handle.layer.shadowOpacity = 0.35
        handle.layer.shadowOffset = CGSize(width: 0, height: 2)
        handle.layer.shadowRadius = 5
        handle.setImage(UIImage(systemName: "gamecontroller.fill",
                               withConfiguration: UIImage.SymbolConfiguration(pointSize: 21, weight: .medium)), for: .normal)
        handle.accessibilityLabel = "iDeck controls"
        handle.accessibilityHint = "Tap to open or close. Drag to either edge to move."
        handle.addTarget(self, action: #selector(wake), for: .touchDown)
        handle.addTarget(self, action: #selector(toggle), for: .touchUpInside)
        handle.addTarget(self, action: #selector(rest), for: [.touchUpOutside, .touchCancel])
        let pan = UIPanGestureRecognizer(target: self, action: #selector(dragHandle(_:)))
        pan.maximumNumberOfTouches = 1
        handle.addGestureRecognizer(pan)
        addSubview(handle)
        NotificationCenter.default.addObserver(self, selector: #selector(refresh),
                                               name: UIApplication.didBecomeActiveNotification, object: nil)
        NotificationCenter.default.addObserver(self, selector: #selector(close),
                                               name: UIApplication.willResignActiveNotification, object: nil)
        rest()
    }

    required init?(coder: NSCoder) { nil }

    // The controls window also hosts the virtual pad and is above the game.
    // Never intercept a touch in the transparent region, even with a menu open.
    override func hitTest(_ point: CGPoint, with event: UIEvent?) -> UIView? {
        let hit = super.hitTest(point, with: event)
        return hit === self ? nil : hit
    }

    private func occupied(_ center: CGPoint) -> Bool {
        guard let root = window?.rootViewController?.view else { return false }
        // Keep a finger-width target clear of the wide LT/RT shoulders and
        // small L4/R4 buttons, including when the handle rests at a corner.
        let padding = OverlayDock.diameter / 2 + 6
        for offset in [CGPoint.zero, CGPoint(x: padding, y: 0), CGPoint(x: -padding, y: 0),
                       CGPoint(x: 0, y: padding), CGPoint(x: 0, y: -padding),
                       CGPoint(x: 20, y: 20), CGPoint(x: 20, y: -20),
                       CGPoint(x: -20, y: 20), CGPoint(x: -20, y: -20)] {
            let point = CGPoint(x: center.x + offset.x, y: center.y + offset.y)
            if let hit = root.hitTest(convert(point, to: root), with: nil), hit !== root { return true }
        }
        return false
    }

    override func layoutSubviews() {
        super.layoutSubviews()
        guard dock.area.width > 0, dock.area.height > 0 else { return }
        handle.center = dragOrigin == nil ? dock.parked(occupied: occupied) : dock.clamp(handle.center)
        if let panel {
            panel.frame = dock.panelFrame(at: handle.center, height: panel.preferredHeight)
            handle.isHidden = panel.frame.intersects(handle.frame)
        } else {
            handle.isHidden = false
        }
    }

    override func safeAreaInsetsDidChange() {
        super.safeAreaInsetsDidChange()
        setNeedsLayout()
    }

    @objc func refresh() {
        if let window, window.subviews.last !== self { window.bringSubviewToFront(self) }
        let next = IDeckControlContext()
        if next != context { close() }
        context = next
        handle.tintColor = showingPad ? .systemCyan : .white
        handle.layer.borderColor = handle.tintColor.withAlphaComponent(0.52).cgColor
        panel?.sync()
        setNeedsLayout()
    }

    @objc private func wake() {
        fade?.cancel()
        handle.layer.removeAllAnimations()
        handle.alpha = 1
    }

    @objc private func rest() {
        fade?.cancel()
        guard panel == nil, dragOrigin == nil else { return }
        let work = DispatchWorkItem { [weak self] in
            guard let self, self.panel == nil, !UIAccessibility.isVoiceOverRunning else { return }
            UIView.animate(withDuration: 0.35, delay: 0, options: [.allowUserInteraction, .beginFromCurrentState]) {
                self.handle.alpha = 0.5
            }
        }
        fade = work
        DispatchQueue.main.asyncAfter(deadline: .now() + 2.5, execute: work)
    }

    @objc private func dragHandle(_ gesture: UIPanGestureRecognizer) {
        switch gesture.state {
        case .began:
            dragOrigin = handle.center
            close()
            wake()
        case .changed:
            guard let origin = dragOrigin else { return }
            let delta = gesture.translation(in: self)
            handle.center = dock.clamp(CGPoint(x: origin.x + delta.x, y: origin.y + delta.y))
        case .ended, .cancelled, .failed:
            if gesture.state == .ended {
                let target = dock.dropping(at: handle.center)
                defaults.set(target.left, forKey: "ideck.overlay.left")
                defaults.set(Double(target.fraction), forKey: "ideck.overlay.y")
            }
            dragOrigin = nil
            setNeedsLayout()
            UIView.animate(withDuration: UIAccessibility.isReduceMotionEnabled ? 0 : 0.2,
                           delay: 0, options: [.allowUserInteraction, .beginFromCurrentState]) { self.layoutIfNeeded() }
            rest()
        default: break
        }
    }

    @objc private func toggle() {
        if panel != nil { close(); return }
        wake()
        context = IDeckControlContext()
        let card = ControlPanel(context: context)
        card.close = { [weak self] in self?.close() }
        card.resize = { [weak self] in self?.setNeedsLayout() }
        panel = card
        addSubview(card)
        setNeedsLayout()
        UIAccessibility.post(notification: .layoutChanged, argument: card)
    }

    @objc private func close() {
        panel?.removeFromSuperview()
        panel = nil
        setNeedsLayout()
        rest()
    }

    override func accessibilityPerformEscape() -> Bool {
        guard panel != nil else { return false }
        close()
        return true
    }
}

@MainActor
private final class ControlPanel: UIView {
    var close: (() -> Void)?
    var resize: (() -> Void)?
    private let defaults = UserDefaults.standard
    private let context: Int32
    private let header = UIStackView()
    private let title = UILabel()
    private let options = UIButton(type: .system)
    private let scroll = UIScrollView()
    private let main = UIStackView()
    private let advanced = UIStackView()
    private var updates: [() -> Void] = []
    private let accent = UIColor(red: 0.26, green: 0.84, blue: 1, alpha: 1)

    private var content: UIStackView { advanced.isHidden ? main : advanced }
    private var contentHeight: CGFloat { content.systemLayoutSizeFitting(UIView.layoutFittingCompressedSize).height }
    var preferredHeight: CGFloat { 60 + contentHeight }

    init(context: Int32) {
        self.context = context
        super.init(frame: .zero)
        backgroundColor = UIColor(red: 0.045, green: 0.085, blue: 0.135, alpha: 0.97)
        layer.cornerRadius = 22
        layer.cornerCurve = .continuous
        layer.borderWidth = 1
        layer.borderColor = UIColor.white.withAlphaComponent(0.18).cgColor
        clipsToBounds = true

        header.alignment = .center
        title.font = .systemFont(ofSize: 20, weight: .bold)
        title.textColor = .white
        title.text = "iDeck"
        let badge = label(context == 1 ? "In game" : context == 2 ? "Keyboard" : "Steam", size: 13)
        badge.textColor = accent
        header.addArrangedSubview(title)
        header.addArrangedSubview(badge)
        header.setCustomSpacing(9, after: title)
        header.addArrangedSubview(UIView())
        options.tintColor = accent
        options.setImage(UIImage(systemName: "slider.horizontal.3"), for: .normal)
        options.accessibilityLabel = "More settings"
        options.addTarget(self, action: #selector(more), for: .touchUpInside)
        let done = UIButton(type: .system)
        done.tintColor = .white
        done.setImage(UIImage(systemName: "xmark.circle.fill"), for: .normal)
        done.accessibilityLabel = "Close controls"
        done.addTarget(self, action: #selector(dismissPanel), for: .touchUpInside)
        for button in [options, done] {
            header.addArrangedSubview(button)
            button.widthAnchor.constraint(equalToConstant: 44).isActive = true
            button.heightAnchor.constraint(equalToConstant: 44).isActive = true
        }
        addSubview(header)
        addSubview(scroll)
        scroll.contentInsetAdjustmentBehavior = .never
        scroll.delaysContentTouches = false
        for stack in [main, advanced] {
            stack.axis = .vertical
            scroll.addSubview(stack)
        }
        advanced.isHidden = true
        let actions = UIStackView()
        actions.spacing = 6
        actions.distribution = .fillEqually
        let shortcuts: [(String, String)] = [("Steam", "line.3.horizontal"), ("Keyboard", "keyboard"),
                                              ("Quick menu", "ellipsis"), ("Resume", "play.fill")]
        for (index, item) in shortcuts.enumerated() where context != 2 {
            if index == 3 && context != 3 { continue }
            var config = UIButton.Configuration.tinted()
            config.baseForegroundColor = accent
            config.title = context == 3 && index == 2 ? "Quick" : item.0
            config.image = UIImage(systemName: item.1, withConfiguration: UIImage.SymbolConfiguration(pointSize: 16))
            config.imagePlacement = .top
            config.imagePadding = 4
            config.contentInsets = .init(top: 3, leading: 0, bottom: 3, trailing: 0)
            config.titleTextAttributesTransformer = .init { incoming in
                var result = incoming
                result.font = .systemFont(ofSize: 12, weight: .semibold)
                return result
            }
            let button = UIButton(configuration: config)
            button.accessibilityLabel = item.0
            button.tag = index + 1
            button.addTarget(self, action: #selector(shortcut(_:)), for: .touchUpInside)
            actions.addArrangedSubview(button)
        }
        if context == 2 {
            addRow(label("Close the keyboard to use touch controls.", size: 14), to: main)
        } else {
            addRow(actions, to: main, height: 54)
            addSwitch("Touch controls", key: context == 1 ? "controlsInGames" : "controlsInSteam", to: main)
            addSlider("Size", key: "controlsSize", range: 85...115)
            addSlider("Opacity", key: "controlsAlpha", range: 35...90)
            addSwitch("Touch feedback", key: "controlsTap", to: main)
        }
        addSwitch("Right trackpad", key: "controlsTrackpad", to: advanced)
        addSwitch("Back buttons", key: "controlsBack", to: advanced)
        addSwitch("Device rumble", key: "controlsRumble", to: advanced)
        addSwitch("Start Steam automatically", key: nil, to: advanced)
        sync()
    }

    required init?(coder: NSCoder) { nil }

    override func layoutSubviews() {
        super.layoutSubviews()
        header.frame = CGRect(x: 16, y: 0, width: bounds.width - 20, height: 50)
        scroll.frame = CGRect(x: 16, y: 50, width: bounds.width - 32, height: max(0, bounds.height - 60))
        content.frame = CGRect(origin: .zero, size: CGSize(width: scroll.bounds.width, height: contentHeight))
        scroll.contentSize = content.bounds.size
    }

    private func label(_ text: String, size: CGFloat = 15) -> UILabel {
        let label = UILabel()
        label.font = .systemFont(ofSize: size, weight: .medium)
        label.text = text
        label.textColor = .white
        label.adjustsFontSizeToFitWidth = true
        label.minimumScaleFactor = 0.8
        return label
    }

    private func addRow(_ row: UIView, to stack: UIStackView, height: CGFloat = 44) {
        stack.addArrangedSubview(row)
        row.heightAnchor.constraint(equalToConstant: height).isActive = true
    }

    private func addSwitch(_ name: String, key: String?, to stack: UIStackView) {
        let toggle = UISwitch()
        toggle.onTintColor = .systemTeal
        toggle.accessibilityLabel = name
        let row = UIStackView(arrangedSubviews: [label(name), toggle])
        row.spacing = 8
        row.isLayoutMarginsRelativeArrangement = true
        row.directionalLayoutMargins = .init(top: 0, leading: 0, bottom: 0, trailing: 4)
        row.alignment = .center
        addRow(row, to: stack)
        updates.append { [weak self, weak toggle] in
            guard let self, let toggle, !toggle.isTracking else { return }
            toggle.isOn = key.map { self.defaults.bool(forKey: $0) } ?? IDNativeRuntime.shared.autoStart
        }
        toggle.addAction(UIAction { [weak self, weak toggle] _ in
            guard let self, let toggle else { return }
            if let key {
                self.defaults.set(toggle.isOn, forKey: key)
                IDeckRebuildControls()
            } else {
                IDNativeRuntime.shared.autoStart = toggle.isOn
            }
        }, for: .valueChanged)
    }

    private func addSlider(_ name: String, key: String, range: ClosedRange<Float>) {
        let slider = UISlider()
        slider.minimumValue = range.lowerBound
        slider.maximumValue = range.upperBound
        slider.minimumTrackTintColor = accent
        slider.accessibilityLabel = name
        let caption = label(name)
        let amount = label("", size: 14)
        amount.font = .monospacedDigitSystemFont(ofSize: 14, weight: .medium)
        amount.textAlignment = .right
        caption.widthAnchor.constraint(equalToConstant: 62).isActive = true
        amount.widthAnchor.constraint(equalToConstant: 48).isActive = true
        let row = UIStackView(arrangedSubviews: [caption, slider, amount])
        row.alignment = .center
        row.spacing = 8
        addRow(row, to: main)
        updates.append { [weak self, weak slider, weak amount] in
            guard let self, let slider, !slider.isTracking else { return }
            slider.value = self.defaults.float(forKey: key) * 100
            amount?.text = "\(Int(slider.value.rounded()))%"
            slider.accessibilityValue = amount?.text
        }
        slider.addAction(UIAction { [weak self, weak slider, weak amount] _ in
            guard let self, let slider else { return }
            let percent = (slider.value / 5).rounded() * 5
            amount?.text = "\(Int(percent))%"
            slider.accessibilityValue = amount?.text
            guard abs(self.defaults.float(forKey: key) - percent / 100) > 0.001 else { return }
            self.defaults.set(percent / 100, forKey: key)
            IDeckRebuildControls()
        }, for: .valueChanged)
    }

    func sync() { updates.forEach { $0() } }

    @objc private func more() {
        main.isHidden.toggle()
        advanced.isHidden.toggle()
        title.text = main.isHidden ? "Settings" : "iDeck"
        options.setImage(UIImage(systemName: main.isHidden ? "chevron.backward" : "slider.horizontal.3"), for: .normal)
        options.accessibilityLabel = main.isHidden ? "Back to controls" : "More settings"
        scroll.contentOffset = .zero
        setNeedsLayout()
        resize?()
    }

    @objc private func dismissPanel() { close?() }

    @objc private func shortcut(_ button: UIButton) {
        let action = Int32(button.tag)
        if action == 4 && IDeckControlContext() != 3 { return }
        close?()
        IDeckOverlayAction(action)
    }
}
#endif
