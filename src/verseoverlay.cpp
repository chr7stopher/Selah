#include "verseoverlay.h"
#include "theme.h"
#include <QPainter>
#include <QtMath>

namespace {
constexpr int inset = 12, pad = 18, gutter = 32, top = 46, bottom = 43;
}

VerseOverlay::VerseOverlay(Bible &b)
    : QWidget(nullptr, Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint |
              Qt::WindowDoesNotAcceptFocus | Qt::WindowTransparentForInput), bible(b) {
  setAttribute(Qt::WA_ShowWithoutActivating);
  setAttribute(Qt::WA_TranslucentBackground);
  setAttribute(Qt::WA_QuitOnClose, false);
  setFocusPolicy(Qt::NoFocus);
  setWindowTitle("Selah reading overlay");
  QTextOption wrap;
  wrap.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
  lines.setTextOption(wrap);
  lines.setCacheEnabled(true);
}

void VerseOverlay::start(Ref verse, int translation, int fontPoints) {
  // Hiding the overlay for gameplay keeps the reading position in memory.
  // Choosing another passage or translation in the reader sets a new starting point.
  const bool resume = !area.isEmpty() && source == verse && edition == translation;
  source = verse;
  edition = translation;
  if (!resume) loadSection(verse);
  area = {};
  points = qBound(11, fontPoints, 18);
}

void VerseOverlay::loadSection(Ref verse) {
  section = bible.section(verse.b, verse.c, verse.v, &position);
  const QStringList chapter = bible.chapter(edition, verse.b, verse.c);
  // Some translations split the last verse of 3 John into two.
  if (section.last == bible.length(verse.b, verse.c))
    section.last = qMax(section.last, int(chapter.size()));
  const QString id = bible.editions[edition].id;
  QString text;
  verseStarts.clear();
  area = {};
  for (int v = section.first; v <= section.last; ++v) {
    if (v > section.first) text += QChar::LineSeparator;
    verseStarts.append(int(text.size()));
    const QString body = chapter.value(v - 1);
    text += body.isEmpty() ? "No separate verse in " + id + "." : body;
  }
  setAccessibleName(bible.label(section) + " · " + id + QString(" · Section %1 of %2").arg(position.number).arg(position.total));
  setAccessibleDescription(text);
  lines.setText(text);
}

QSize VerseOverlay::layoutSection(const QSize &available) {
  const int room = available.height() - top - bottom;
  const int narrow = qMin(520, available.width());
  const int wide = qMin(690, available.width());
  const int spread = qMin(1250, available.width());
  // Prefer the requested font. Widen the card, then try two columns before
  // reducing the type. Balance the columns at a verse boundary where possible.
  auto measure = [&](int width, int columns, qreal factor) {
    scale = factor;
    columnWidth = int((width - 2 * pad) / (columns * scale));
    lines.beginLayout();
    lead = 1;
    while (true) {
      QTextLine line = lines.createLine();
      if (!line.isValid()) break;
      line.setLineWidth(columnWidth - gutter);
      lead = qMax(lead, qCeil(line.height() * 1.16));
    }
    lines.endLayout();
    const int n = lines.lineCount();
    split = columns == 1 ? n : (n + 1) / 2;
    rows = qMax(split, n - split);
    if (qCeil(rows * lead * scale) > room) return false;
    if (columns == 2) {
      int best = n;
      for (int offset : verseStarts) {
        const int at = lines.lineForTextPosition(offset).lineNumber();
        const int height = qMax(at, n - at);
        if (at > 0 && height < best && qCeil(height * lead * scale) <= room)
          best = height, split = at;
      }
      rows = qMax(split, n - split);
    }
    return true;
  };
  auto size = [&](int width) { return QSize(width, top + bottom + qCeil(rows * lead * scale)); };
  for (int pt = points; pt >= 10; --pt) {
    lines.setFont(Theme::reading(pt));
    if (measure(narrow, 1, 1)) return size(narrow);
    if (wide > narrow && measure(wide, 1, 1)) return size(wide);
    if (spread >= 850 && measure(spread, 2, 1)) return size(spread);
  }
  // Very small windows may not fit even at 10 pt. Fit all lines together
  // without shrinking the labels, splitting the section or losing the end.
  const int columns = spread >= 850 ? 2 : 1;
  qreal lo = 0, hi = 1;
  for (int i = 0; i < 10; ++i) {
    const qreal mid = (lo + hi) / 2;
    if (measure(spread, columns, mid)) lo = mid;
    else hi = mid;
  }
  measure(spread, columns, qMax(lo, 0.001));
  return size(spread);
}

bool VerseOverlay::fitsSection() const {
  const int n = lines.lineCount();
  if (!n || split < 1 || split > n) return false;
  const auto last = lines.lineAt(n - 1);
  return last.textStart() + last.textLength() == lines.text().size() &&
         qCeil(qMax(split, n - split) * lead * scale) <= height() - top - bottom &&
         qCeil(columnWidth * scale * (split == n ? 1 : 2)) <= width() - 2 * pad;
}

void VerseOverlay::place(const QRect &bounds) {
  QSize card = size();
  if (bounds.size() != area.size())
    card = layoutSection(bounds.size() - QSize(2 * inset, 2 * inset));
  area = bounds;
  setGeometry(bounds.right() + 1 - inset - card.width(), bounds.bottom() + 1 - inset - card.height(),
              card.width(), card.height());
  update();
}

void VerseOverlay::navigate(Qt::Key key) {
  if (area.isEmpty()) return;
  const bool forward = key == Qt::Key_Right || key == Qt::Key_Down;
  if (!forward && key != Qt::Key_Left && key != Qt::Key_Up) return;
  Ref next{section.b, section.c, forward ? section.last + 1 : section.first - 1};
  if (next.v < 1 || next.v > bible.length(next.b, next.c)) {
    next = bible.adjacent(section.b, section.c, forward ? 1 : -1);
    if (!next.ok()) return;
    next.v = forward ? 1 : bible.length(next.b, next.c);
  }
  const QRect bounds = area;
  loadSection(next);
  place(bounds);
}

void VerseOverlay::paintEvent(QPaintEvent *) {
  if (!lines.lineCount()) return;
  const Theme &t = Theme::now();
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);
  p.setBrush(t.base);
  p.setPen(QPen(t.line, 1));
  p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 10, 10);
  // Each segment represents a section of this chapter.
  for (int i = 0; i < position.total; ++i) {
    const int x = i * (width() - 2 * pad + 3) / position.total;
    const int end = (i + 1) * (width() - 2 * pad + 3) / position.total;
    p.fillRect(pad + x, 35, qMax(1, end - x - 3), 2, i + 1 == position.number ? t.goldText : t.line);
  }
  QFont label = Theme::ui(1, true);
  label.setPixelSize(14);
  p.setFont(label);
  p.setPen(t.accent);
  const QRect heading(pad, 4, width() - 2 * pad, 32);
  const QString count = QString("Section %1/%2").arg(position.number).arg(position.total);
  const QString title = bible.label(section) + " · " + bible.editions[edition].id;
  const int room = heading.width() - p.fontMetrics().horizontalAdvance(count) - 6;
  p.drawText(heading, Qt::AlignVCenter | Qt::AlignLeft, p.fontMetrics().elidedText(title, Qt::ElideRight, room));
  p.setPen(t.goldText);
  p.drawText(heading, Qt::AlignVCenter | Qt::AlignRight, count);
  if (split < lines.lineCount()) {
    p.setPen(t.line);
    p.drawLine(width() / 2 - 3, top, width() / 2 - 3, height() - bottom);
  }
  p.save();
  p.translate(pad, top);
  p.scale(scale, scale);
  label.setPixelSize(13);
  p.setFont(label);
  for (int i = 0; i < lines.lineCount(); ++i) {
    const QTextLine line = lines.lineAt(i);
    const int x = (i < split ? 0 : columnWidth) + gutter;
    const int y = (i < split ? i : i - split) * lead;
    const int verse = verseStarts.indexOf(line.textStart());
    if (verse >= 0) {
      p.setPen(t.number);
      const QString number = QString::number(section.first + verse);
      p.drawText(QPointF(x - 8 - p.fontMetrics().horizontalAdvance(number), y + line.ascent()), number);
    }
    p.setPen(t.text);
    line.draw(&p, QPointF(x, y));
  }
  p.restore();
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
  const int toggleWidth = fm.horizontalAdvance("Insert") + 17 + fm.horizontalAdvance("Hide");
  hint(pad, "← ↑", width() < 360 ? "Prev" : "Previous");
  hint((width() - fm.horizontalAdvance("→ ↓") - fm.horizontalAdvance("Next") - 17) / 2, "→ ↓", "Next");
  hint(width() - pad - toggleWidth, "Insert", "Hide");
}
