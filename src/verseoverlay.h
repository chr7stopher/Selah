#pragma once
#include "bible.h"
#include <QTextLayout>
#include <QWidget>

// An independent reading position. Paging here never records progress or
// changes the open chapter, selection, or saved word in the main reader.
class VerseOverlay : public QWidget {
public:
  explicit VerseOverlay(Bible &bible);
  void start(Ref verse, int edition, int points);
  void place(const QRect &area);
  void navigate(Qt::Key key);
  Range current() const { return section; }
  SectionPosition sectionPosition() const { return position; }
  int pageCount() const { return (lines.lineCount() + perPage - 1) / perPage; }
  int pageIndex() const { return page; }
protected:
  void paintEvent(QPaintEvent *) override;
private:
  void loadSection(Ref verse);
  void layoutSection();
  Bible &bible;
  Ref source;
  Range section;
  SectionPosition position;
  int edition = 0;
  QRect area;
  QTextLayout lines;
  QList<int> verseStarts;
  int startOffset = 0;
  int page = 0, perPage = 1, lead = 0;
};
