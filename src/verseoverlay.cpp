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

void VerseOverlay::start(Ref verse, int translation, int points) {
  // Hiding the overlay for gameplay keeps the reading position in memory.
  // Choosing another passage or translation in the reader sets a new starting point.
  const bool resume = !area.isEmpty() && source == verse && edition == translation;
  if (resume) startOffset = lines.lineAt(page * perPage).textStart();
  source = verse;
  edition = translation;
  if (!resume) loadSection(verse);
  page = 0;
  area = {};
  lines.setFont(Theme::reading(qBound(11, points, 18)));
}

void VerseOverlay::loadSection(Ref verse) {
  section = bible.section(verse.b, verse.c, verse.v);
  const QStringList chapter = bible.chapter(edition, verse.b, verse.c);
  // Some translations split the last verse of 3 John into two.
  if (section.last == bible.length(verse.b, verse.c))
    section.last = qMax(section.last, int(chapter.size()));
  const QString id = bible.editions[edition].id;
  QString text;
  verseStarts.clear();
  startOffset = 0;
  for (int v = section.first; v <= section.last; ++v) {
    if (v > section.first) text += QChar::LineSeparator;
    verseStarts.append(int(text.size()));
    if (v == verse.v) startOffset = int(text.size());
    const QString body = chapter.value(v - 1);
    text += body.isEmpty() ? "No separate verse in " + id + "." : body;
  }
  setAccessibleName(bible.label(section) + " · " + id);
  setAccessibleDescription(text);
  lines.setText(text);
}

void VerseOverlay::layoutSection() {
  lines.beginLayout();
  lead = 1;
  while (true) {
    QTextLine line = lines.createLine();
    if (!line.isValid()) break;
    line.setLineWidth(width() - 2 * pad - gutter);
    lead = qMax(lead, qCeil(line.height() * 1.22));
  }
  lines.endLayout();
  const int maxHeight = qBound(180, area.height() / 2, 390);
  perPage = qMax(1, (maxHeight - top - bottom) / lead);
}

void VerseOverlay::place(const QRect &bounds) {
  if (bounds.size() != area.size()) {
    const int offset = area.isEmpty() ? startOffset : lines.lineAt(page * perPage).textStart();
    area = bounds;
    resize(qMin(470, bounds.width() - 2 * inset), height());
    layoutSection();
    page = lines.lineForTextPosition(offset).lineNumber() / perPage;
  }
  area = bounds;
  const int h = top + qMin(perPage, lines.lineCount() - page * perPage) * lead + bottom;
  setGeometry(bounds.right() + 1 - inset - width(), bounds.bottom() + 1 - inset - h, width(), h);
  update();
}

void VerseOverlay::navigate(Qt::Key key) {
  if (area.isEmpty()) return;
  const bool paging = key == Qt::Key_Up || key == Qt::Key_Down;
  if (!paging && key != Qt::Key_Left && key != Qt::Key_Right) return;
  const bool forward = key == Qt::Key_Right || key == Qt::Key_Down;
  const int step = forward ? 1 : -1;
  if (paging && page + step >= 0 && page + step < pageCount()) {
    page += step;
    return;
  }
  Ref next{section.b, section.c, forward ? section.last + 1 : section.first - 1};
  if (next.v < 1 || next.v > bible.length(next.b, next.c)) {
    next = bible.adjacent(section.b, section.c, step);
    if (!next.ok()) return;
    next.v = forward ? 1 : bible.length(next.b, next.c);
  }
  loadSection(next);
  layoutSection();
  // Left jumps to the start of a section. Up retraces the last page read.
  page = key == Qt::Key_Up ? pageCount() - 1 : 0;
}

void VerseOverlay::paintEvent(QPaintEvent *) {
  if (!lines.lineCount()) return;
  const Theme &t = Theme::now();
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);
  p.setBrush(t.base);
  p.setPen(QPen(t.line, 1));
  p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 10, 10);
  p.fillRect(QRect(pad, 36, width() - 2 * pad, 1), t.line);
  p.fillRect(QRect(pad, 35, (width() - 2 * pad) * (page + 1) / pageCount(), 2), t.goldText);
  QFont label = Theme::ui(1, true);
  label.setPixelSize(14);
  p.setFont(label);
  p.setPen(t.accent);
  const QRect heading(pad, 4, width() - 2 * pad, 32);
  const QString count = pageCount() > 1 ? QString("%1 / %2").arg(page + 1).arg(pageCount()) : QString();
  const int room = heading.width() - p.fontMetrics().horizontalAdvance(count) - 6;
  p.drawText(heading, Qt::AlignVCenter | Qt::AlignLeft, p.fontMetrics().elidedText(accessibleName(), Qt::ElideRight, room));
  p.drawText(heading, Qt::AlignVCenter | Qt::AlignRight, count);
  const int first = page * perPage;
  label.setPixelSize(13);
  p.setFont(label);
  for (int i = 0; i < perPage && i + first < lines.lineCount(); ++i) {
    const QTextLine line = lines.lineAt(first + i);
    const int y = top + i * lead;
    const int verse = verseStarts.indexOf(line.textStart());
    if (verse >= 0) {
      p.setPen(t.number);
      const QString number = QString::number(section.first + verse);
      p.drawText(QPointF(pad + gutter - 8 - p.fontMetrics().horizontalAdvance(number), y + line.ascent()), number);
    }
    p.setPen(t.text);
    line.draw(&p, QPointF(pad + gutter, y));
  }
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
  const QString sections = "← →", pages = "↑ ↓";
  const int left = pad + span(sections, "Section");
  const QString toggle = left + span(pages, "Page") + span("Insert", "Hide") + pad + 16 > width() ? "Ins" : "Insert";
  const int right = width() - pad - span(toggle, "Hide");
  hint(pad, sections, "Section");
  hint((left + right - span(pages, "Page")) / 2, pages, "Page");
  hint(right, toggle, "Hide");
}
