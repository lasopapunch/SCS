#ifndef CUSTOMWEBENGINEVIEW_H
#define CUSTOMWEBENGINEVIEW_H

#include <QWebEngineView>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QMimeData>

class CustomWebEngineView : public QWebEngineView
{
public:
    explicit CustomWebEngineView(QWidget *parent = nullptr);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
};

#endif // CUSTOMWEBENGINEVIEW_H
