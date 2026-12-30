#pragma once
#include <QObject>
#ifdef Q_OS_WIN
#include "verseoverlay.h"
#include <QTimer>
#include <qt_windows.h>

class Reader;
class Window;

class OverlayHost : public QObject {
public:
  OverlayHost(Window *owner, Bible &bible, Reader *reader);
  ~OverlayHost() override;
  bool enable(bool on);
  bool native(void *message, qintptr *result);

private:
  bool registerNavigation();
  void releaseNavigation();
  void toggle();
  void refresh(Qt::Key key = Qt::Key_unknown);
  void dismiss();

  Window *owner;
  Reader *reader;
  VerseOverlay card;
  QTimer timer;
  HWND receiver = nullptr;  // Selah owns the shortcuts, even when minimized
  HWND target = nullptr;    // fixed for one showing
  QRect area;
};
#endif
