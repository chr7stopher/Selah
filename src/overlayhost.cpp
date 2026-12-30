#include "overlayhost.h"
#ifdef Q_OS_WIN
#include "reader.h"
#include "window.h"
#include <QGuiApplication>
#include <QScreen>
#include <QStatusBar>

namespace {
constexpr UINT modifiers = MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT;

QRect clientArea(HWND window) {
  RECT client;
  if (!window || window != GetForegroundWindow() || IsIconic(window) ||
      !IsWindowVisible(window) || !GetClientRect(window, &client)) return {};
  POINT a{client.left, client.top}, b{client.right, client.bottom};
  if (!ClientToScreen(window, &a) || !ClientToScreen(window, &b)) return {};

  // Use the largest visible portion on one monitor. Windows keeps screen
  // origins in physical pixels even where Qt scales sizes and local offsets.
  const QRect pixels(qMin(a.x, b.x), qMin(a.y, b.y), qAbs(b.x - a.x), qAbs(b.y - a.y));
  QRect best;
  int largest = 0;
  for (QScreen *screen : QGuiApplication::screens()) {
    const QPoint origin = screen->geometry().topLeft();
    const qreal scale = screen->devicePixelRatio();
    const QRect visible = pixels.intersected(QRect(origin, screen->size() * scale));
    const int size = visible.width() * visible.height();
    if (size <= largest) continue;
    largest = size;
    best = QRect(origin + (visible.topLeft() - origin) / scale, visible.size() / scale);
  }
  return best.width() >= 320 && best.height() >= 240 ? best : QRect();
}
}

OverlayHost::OverlayHost(Window *w, Bible &bible, Reader *r)
    : QObject(w), owner(w), reader(r), card(bible) {
  connect(&timer, &QTimer::timeout, this, [this] { refresh(); });
}

OverlayHost::~OverlayHost() { enable(false); }

bool OverlayHost::enable(bool on) {
  if (!on) {
    dismiss();
    if (receiver) UnregisterHotKey(receiver, VK_F8);
    receiver = nullptr;
  } else if (!receiver) {
    HWND handle = reinterpret_cast<HWND>(owner->winId());
    if (!handle || !RegisterHotKey(handle, VK_F8, modifiers, VK_F8)) {
      owner->statusBar()->showMessage("Ctrl+Shift+F8 is unavailable. The overlay is off.", 8000);
      return false;
    }
    receiver = handle;
    // Report an existing conflict while Selah's status bar is still visible.
    if (!registerNavigation()) {
      enable(false);
      return false;
    }
    releaseNavigation();
  }
  return true;
}

bool OverlayHost::native(void *message, qintptr *result) {
  const auto *m = static_cast<MSG *>(message);
  if (!receiver || m->message != WM_HOTKEY || m->hwnd != receiver) return false;
  if (m->wParam == VK_F8) toggle();
  else if (target && (m->wParam == VK_F7 || m->wParam == VK_F9))
    refresh(m->wParam == VK_F7 ? -1 : 1);
  else return false;
  *result = 0;
  return true;
}

bool OverlayHost::registerNavigation() {
  const bool previous = RegisterHotKey(receiver, VK_F7, modifiers, VK_F7);
  if (!previous || !RegisterHotKey(receiver, VK_F9, modifiers, VK_F9)) {
    if (previous) UnregisterHotKey(receiver, VK_F7);
    owner->statusBar()->showMessage(previous ? "Ctrl+Shift+F9 is unavailable. Overlay closed."
                                              : "Ctrl+Shift+F7 is unavailable. Overlay closed.", 8000);
    return false;
  }
  return true;
}

void OverlayHost::releaseNavigation() {
  UnregisterHotKey(receiver, VK_F7);
  UnregisterHotKey(receiver, VK_F9);
}

void OverlayHost::toggle() {
  if (target) return dismiss();
  HWND window = GetForegroundWindow();
  if (!window || window == GetDesktopWindow() || window == GetShellWindow() ||
      QWidget::find(reinterpret_cast<WId>(window))) {
    owner->statusBar()->showMessage("Switch to another app, then press Ctrl+Shift+F8.", 6000);
    return;
  }
  area = clientArea(window);
  if (area.isEmpty() || !registerNavigation()) return;
  target = window;
  card.start(reader->where(), reader->edition(), reader->points());
  card.place(area);
  if (target != GetForegroundWindow()) return dismiss();
  card.show();
  timer.start(120);
}

void OverlayHost::refresh(int direction) {
  const QRect next = clientArea(target);
  if (next.isEmpty()) return dismiss();
  if (!direction && next == area) return;
  if (direction) card.step(direction);
  area = next;
  card.place(area);
}

void OverlayHost::dismiss() {
  if (!target) return;
  target = nullptr;
  timer.stop();
  releaseNavigation();
  card.hide();
}
#endif
