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

void VerseOverlay::navigate(Qt::Key key) {
  if (area.isEmpty()) return;
  if (key == Qt::Key_Left || key == Qt::Key_Right) {
    const Ref chapter = bible.adjacent(ref.b, ref.c, key == Qt::Key_Left ? -1 : 1);
    if (!chapter.ok()) return;
    ref = {chapter.b, chapter.c, 1};
    page = 0;
    layoutVerse();
    return;
  }
  if (key != Qt::Key_Up && key != Qt::Key_Down) return;
  const int direction = key == Qt::Key_Up ? -1 : 1;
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
  const QFontMetrics fm(label);
  const int y = height() - 33;
  const auto hint = [&](int x, const QString &keys, const QString &action) {
    const int w = fm.horizontalAdvance(keys) + 12;
    const QRect cap(x, y, w, 21);
    p.setPen(Qt::NoPen);
    p.setBrush(t.wash);
    p.drawRoundedRect(cap, 4, 4);
    p.setPen(t.accent);
    p.setFont(label);
    p.drawText(cap, Qt::AlignCenter, keys);
    p.setPen(t.dim);
    p.drawText(QRect(x + w + 5, y, fm.horizontalAdvance(action) + 2, 21), Qt::AlignVCenter | Qt::AlignLeft, action);
  };
  const auto span = [&](const QString &keys, const QString &action) {
    return fm.horizontalAdvance(keys) + 17 + fm.horizontalAdvance(action);
  };
  const QString verses = "↑ ↓", chapters = "← →";
  const int left = pad + span(verses, "Verse");
  const int right = width() - pad - span("F8", "Hide");
  hint(pad, verses, "Verse");
  hint((left + right - span(chapters, "Chapter")) / 2, chapters, "Chapter");
  hint(right, "F8", "Hide");
}
