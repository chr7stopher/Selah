#pragma once
#include "bible.h"
#include <QTextLayout>
#include <QWidget>

// The overlay's session position is independent of saved reading progress.
class VerseOverlay : public QWidget {
public:
  explicit VerseOverlay(Bible &bible);
  void start(Ref verse, int edition, int points);
  void place(const QRect &area);
  void navigate(Qt::Key key);
  Range current() const { return section; }
  SectionPosition sectionPosition() const { return position; }
  bool fitsSection() const;
protected:
  void paintEvent(QPaintEvent *) override;
private:
  void loadSection(Ref verse);
  QSize layoutSection(const QSize &available);
  Bible &bible;
  Ref source;
  Range section;
  SectionPosition position;
  int edition = 0, points = 12;
  QRect area;
  QTextLayout lines;
  QList<int> verseStarts;
  int split = 0, lead = 0, columnWidth = 0, rows = 0;
  qreal scale = 1;
};
