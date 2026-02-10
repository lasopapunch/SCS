#ifndef MAPSIDEBAR_H
#define MAPSIDEBAR_H

#include <QWidget>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QDrag>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDragLeaveEvent>
#include <QMimeData>
#include <QMouseEvent>
#include <pinelement.h>

class MapSideBar : public QWidget
{
    Q_OBJECT
public:
    explicit MapSideBar(QWidget *parent = nullptr);

    QWidget *sideBar, *pinListWidget;

    QVBoxLayout *sideBarLayout, *pinListLayout;

    QScrollArea *scrollArea;

signals:

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
};

#endif // MAPSIDEBAR_H
