#ifndef SCHEDULERSIDEBAR_H
#define SCHEDULERSIDEBAR_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QScrollArea>
#include <videoinfosmall.h>
#include <network.h>

class SchedulerSideBar : public QWidget
{
    Q_OBJECT
public:
    explicit SchedulerSideBar(Network *net, QWidget *parent = nullptr);

private:
    QWidget *sideBar, *videoListWidget;

    QVBoxLayout *sideBarLayout, *videoListLayout;

    Network *networker;

    QScrollArea *scrollArea;

    QLineEdit *searchLine;

public slots:
    void filterList(QString text);

signals:

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *pe) override;

};

#endif // SCHEDULERSIDEBAR_H
