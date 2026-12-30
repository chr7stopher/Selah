#include "overlayhost.h"
#ifdef Q_OS_WIN
#include "reader.h"
#include "window.h"
#include <QGuiApplication>
#include <QScreen>
#include <QStatusBar>

namespace {
struct Arrow { int vk; Qt::Key key; const char *name; };
constexpr Arrow arrows[] = {
  {VK_UP, Qt::Key_Up, "Up"}, {VK_DOWN, Qt::Key_Down, "Down"},
  {VK_LEFT, Qt::Key_Left, "Left"}, {VK_RIGHT, Qt::Key_Right, "Right"}
};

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
    if (receiver) UnregisterHotKey(receiver, VK_INSERT);
    receiver = nullptr;
  } else if (!receiver) {
    HWND handle = reinterpret_cast<HWND>(owner->winId());
    if (!handle || !RegisterHotKey(handle, VK_INSERT, MOD_NOREPEAT, VK_INSERT)) {
      owner->statusBar()->showMessage("Insert is unavailable. The overlay is off.", 8000);
      return false;
    }
    receiver = handle;
  }
  return true;
}

bool OverlayHost::native(void *message, qintptr *result) {
  const auto *m = static_cast<MSG *>(message);
  if (!receiver || m->message != WM_HOTKEY || m->hwnd != receiver) return false;
  if (m->wParam == VK_INSERT) {
    toggle();
    *result = 0;
    return true;
  }
  if (!target) return false;
  for (const auto &arrow : arrows) {
    if (m->wParam != WPARAM(arrow.vk)) continue;
    refresh(arrow.key);
    *result = 0;
    return true;
  }
  return false;
}

bool OverlayHost::registerNavigation() {
  // Plain arrows belong to the foreground app until the user opens the card.
  int acquired = 0;
  for (const auto &arrow : arrows) {
    if (RegisterHotKey(receiver, arrow.vk, MOD_NOREPEAT, arrow.vk)) {
      ++acquired;
      continue;
    }
    while (acquired) UnregisterHotKey(receiver, arrows[--acquired].vk);
    owner->statusBar()->showMessage(QString("%1 arrow is unavailable. Overlay closed.").arg(arrow.name), 8000);
    return false;
  }
  return true;
}

void OverlayHost::releaseNavigation() {
  for (const auto &arrow : arrows) UnregisterHotKey(receiver, arrow.vk);
}

void OverlayHost::toggle() {
  if (target) return dismiss();
  HWND window = GetForegroundWindow();
  if (!window || window == GetDesktopWindow() || window == GetShellWindow() ||
      (window != receiver && QWidget::find(reinterpret_cast<WId>(window)))) {
    owner->statusBar()->showMessage("Focus the main reader or your game, then press Insert.", 6000);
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

void OverlayHost::refresh(Qt::Key key) {
  const QRect next = clientArea(target);
  if (next.isEmpty()) return dismiss();
  if (key == Qt::Key_unknown && next == area) return;
  if (key != Qt::Key_unknown) card.navigate(key);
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
