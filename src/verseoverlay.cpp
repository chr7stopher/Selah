#include "verseoverlay.h"
#include "theme.h"
#include <QPainter>
#include <QtMath>

namespace {
constexpr int inset = 12, pad = 18, top = 46, bottom = 43;
}

VerseOverlay::VerseOverlay(Bible &b)
    : QWidget(nullptr, Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint |
              Qt::WindowDoesNotAcceptFocus | Qt::WindowTransparentForInput), bible(b) {
  setAttribute(Qt::WA_ShowWithoutActivating);
  setAttribute(Qt::WA_TranslucentBackground);
  setAttribute(Qt::WA_QuitOnClose, false);
  setFocusPolicy(Qt::NoFocus);
  setWindowTitle("Selah verse");
  QTextOption wrap;
  wrap.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
  lines.setTextOption(wrap);
  lines.setCacheEnabled(true);
}

void VerseOverlay::start(Ref verse, int translation, int points) {
  ref = verse;
  edition = translation;
  page = 0;
  area = {};
  lines.setFont(Theme::reading(qBound(11, points, 18)));
}

void VerseOverlay::layoutVerse() {
  QString text = bible.verse(edition, ref);
  if (text.isEmpty()) text = "No separate verse in " + bible.editions[edition].id + ".";
  setAccessibleName(bible.label(ref) + " · " + bible.editions[edition].id);
  setAccessibleDescription(text);
  lines.setText(text);
  lines.beginLayout();
  lead = 1;
  while (true) {
    QTextLine line = lines.createLine();
    if (!line.isValid()) break;
    line.setLineWidth(width() - 2 * pad);
    lead = qMax(lead, qCeil(line.height() * 1.22));
  }
  lines.endLayout();
  const int maxHeight = qBound(180, area.height() / 2, 390);
  perPage = qMax(1, (maxHeight - top - bottom) / lead);
}

void VerseOverlay::place(const QRect &bounds) {
  if (bounds.size() != area.size()) {
    const int first = page * perPage;
    const int offset = area.isEmpty() ? 0 : lines.lineAt(first).textStart();
    area = bounds;
    resize(qMin(470, bounds.width() - 2 * inset), height());
    layoutVerse();
    page = lines.lineForTextPosition(offset).lineNumber() / perPage;
  }
  area = bounds;
  const int h = top + qMin(perPage, lines.lineCount() - page * perPage) * lead + bottom;
  setGeometry(bounds.right() + 1 - inset - width(), bounds.bottom() + 1 - inset - h, width(), h);
  update();
}

void VerseOverlay::step(int direction) {
  if (area.isEmpty() || (direction != 1 && direction != -1)) return;
  const int next = page + direction;
  if (next >= 0 && next < pageCount()) {
    page = next;
    return;
  }
  Ref r{ref.b, ref.c, ref.v + direction};
  auto last = [&](Ref at) {
    return qMax(bible.length(at.b, at.c), int(bible.chapter(edition, at.b, at.c).size()));
  };
  if (r.v < 1 || r.v > last(r)) {
    r = bible.adjacent(ref.b, ref.c, direction);
    if (!r.ok()) return;
    r.v = direction > 0 ? 1 : last(r);
  }
  ref = r;
  layoutVerse();
  page = direction > 0 ? 0 : pageCount() - 1;
}

void VerseOverlay::paintEvent(QPaintEvent *) {
  const Theme &t = Theme::now();
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);
  p.setBrush(t.base);
  p.setPen(QPen(t.line, 1));
  p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 10, 10);
  p.fillRect(QRect(pad, 36, width() - 2 * pad, 1), t.line);
  p.fillRect(QRect(pad, 35, 30, 2), t.goldText);
  QFont label = Theme::ui(1, true);
  label.setPixelSize(14);
  p.setFont(label);
  p.setPen(t.accent);
  const QRect heading(pad, 4, width() - 2 * pad, 32);
  const QString count = pageCount() > 1 ? QString("%1 / %2").arg(page + 1).arg(pageCount()) : QString();
  const int room = heading.width() - p.fontMetrics().horizontalAdvance(count) - 6;
  p.drawText(heading, Qt::AlignVCenter | Qt::AlignLeft, p.fontMetrics().elidedText(accessibleName(), Qt::ElideRight, room));
  p.drawText(heading, Qt::AlignVCenter | Qt::AlignRight, count);
  p.setPen(t.text);
  const int first = page * perPage;
  for (int i = 0; i < perPage && i + first < lines.lineCount(); ++i)
    lines.lineAt(first + i).draw(&p, QPointF(pad, top + i * lead));
  label.setPixelSize(12);
  label.setWeight(QFont::Normal);
  p.setFont(label);
  p.setPen(t.dim);
  const QRect keys(pad, height() - bottom + 1, width() - 2 * pad, bottom - 6);
  p.drawText(keys, Qt::AlignVCenter | Qt::AlignLeft, "Ctrl+Shift");
  p.drawText(keys, Qt::AlignVCenter | Qt::AlignRight, "F7 Back    F8 Hide    F9 Next");
}
