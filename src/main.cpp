#include "phantomstyle.h"
#include "theme.h"
#include "welcome.h"
#include "window.h"
#include <QApplication>
#include <QDir>
#include <QLockFile>
#include <QMessageBox>
#include <QStandardPaths>
#ifdef Q_OS_WIN
#include <QImage>
#include <QPixmap>
#include <windows.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <propsys.h>
#include <initguid.h>
#include <propkey.h>
#include <string>
#include "../windows/resource.h"

namespace {
constexpr wchar_t appId[] = L"ReadGospel.Selah.Desktop";

// Explorer builds the taskbar's relaunch item separately from Qt's window icon.
void configureTaskbar(HWND hwnd, bool enable) {
  IPropertyStore *store = nullptr;
  if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) return;
  const auto set = [store](const PROPERTYKEY &key, std::wstring text = {}) {
    PROPVARIANT value{};
    if (!text.empty()) {
      value.vt = VT_LPWSTR;
      value.pwszVal = text.data(); // SetValue copies the string during this call.
    }
    return SUCCEEDED(store->SetValue(key, value));
  };
  if (enable) {
    const auto exe = QDir::toNativeSeparators(QCoreApplication::applicationFilePath()).toStdWString();
    // Set the identity last so Explorer sees the complete relaunch information.
    if (set(PKEY_AppUserModel_RelaunchCommand, L"\"" + exe + L"\"") &&
        set(PKEY_AppUserModel_RelaunchDisplayNameResource, L"@" + exe + L",-" + std::to_wstring(IDS_SELAH_NAME)) &&
        set(PKEY_AppUserModel_RelaunchIconResource, exe + L",-" + std::to_wstring(IDI_SELAH)))
      set(PKEY_AppUserModel_ID, appId);
  } else {
    // Remove window properties with VT_EMPTY before Qt destroys the HWND.
    set(PKEY_AppUserModel_ID);
    set(PKEY_AppUserModel_RelaunchCommand);
    set(PKEY_AppUserModel_RelaunchDisplayNameResource);
    set(PKEY_AppUserModel_RelaunchIconResource);
  }
  store->Release();
}
}
#endif

int main(int argc, char **argv) {
#ifdef Q_OS_WIN
  SetCurrentProcessExplicitAppUserModelID(appId);
#endif
  QApplication::setApplicationName("Selah Desktop");
  QApplication::setApplicationDisplayName({});
  QApplication::setApplicationVersion(SELAH_VERSION);
  QApplication::setStyle(new PhantomStyle);
  QApplication app(argc, argv);
#ifdef Q_OS_WIN
  // One window at a time. Opening Selah again brings the first one forward.
  CreateMutexW(nullptr, TRUE, L"Local\\SelahDesktop");
  if (GetLastError() == ERROR_ALREADY_EXISTS) {
    EnumWindows([](HWND h, LPARAM) -> BOOL {
      wchar_t name[256];
      if (!GetWindowTextW(h, name, 256) || !QString::fromWCharArray(name).endsWith(QStringLiteral(" · Selah"))) return TRUE;
      if (IsIconic(h)) ShowWindow(h, SW_RESTORE);
      SetForegroundWindow(h);
      return FALSE;
    }, 0);
    return 0;
  }
#endif
  QIcon icon;
#ifdef Q_OS_WIN
  // Reuse the Explorer icon from selah.rc without shipping a Qt ICO plugin.
  for (int s : {16, 20, 24, 32, 40, 48, 64, 96, 128, 256}) {
    auto handle = static_cast<HICON>(LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDI_SELAH),
                                                IMAGE_ICON, s, s, LR_DEFAULTCOLOR));
    if (!handle) continue;
    icon.addPixmap(QPixmap::fromImage(QImage::fromHICON(handle)));
    DestroyIcon(handle);
  }
#endif
  if (icon.isNull())
    for (int s : {16, 20, 24, 32, 48, 64, 256}) icon.addPixmap(Theme::mark(s, 1));
  app.setWindowIcon(icon);

  const QString folder = qEnvironmentVariable("SELAH_DATA", QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));
  QString file = QCoreApplication::applicationDirPath() + "/selah.db", error;
  if (!QFile::exists(file)) file = qEnvironmentVariable("SELAH_DB", file);
  Bible bible;
  if (!QFile::exists(file)) {
    QMessageBox::critical(nullptr, "Selah", "Selah can’t find its Bible file, selah.db. Keep it in the same folder as Selah.");
    return 1;
  }
  if (!bible.open(file, &error)) {
    QMessageBox::critical(nullptr, "Selah", "Selah can’t read its Bible file.\n\n" + error);
    return 1;
  }
  // A retry or backup import rewrites the complete in-memory profile. Prevent
  // a second process from replacing newer edits with its older copy.
  QLockFile lock(folder + "/study.db.lock");
  lock.setStaleLockTime(0);
  if (folder.isEmpty() || !QDir().mkpath(folder) || !lock.tryLock()) {
    QMessageBox::critical(nullptr, "Selah", lock.error() == QLockFile::LockFailedError
      ? "This study is already open. Close the other copy of Selah and try again."
      : "Selah can’t write to your study folder. Check that you can save files there.");
    return 1;
  }
  Study study(bible);
  if (!study.open(folder + "/study.db", &error)) {
    QMessageBox::critical(nullptr, "Selah", "Selah can’t open your saved notes.\n\n" + error);
    return 1;
  }
  Window w(bible, study);
#ifdef Q_OS_WIN
  const HWND hwnd = reinterpret_cast<HWND>(w.winId());
  configureTaskbar(hwnd, true);
  QObject::connect(&app, &QCoreApplication::aboutToQuit, &w, [hwnd] { configureTaskbar(hwnd, false); });
#endif
  w.show();
  if (!study.notice.isEmpty()) QMessageBox::warning(&w, "Selah", study.notice);
  if (Welcome::wanted(study)) QMetaObject::invokeMethod(&w, &Window::welcome, Qt::QueuedConnection);
  return app.exec();
}
