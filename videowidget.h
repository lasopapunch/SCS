#ifndef VIDEOWIDGET_H
#define VIDEOWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include <QGridLayout>
#include <network.h>
#include <videoinfo.h>
#include <QScrollArea>
#include <QPushButton>

class VideoWidget : public QWidget
{
    Q_OBJECT
public:
    explicit VideoWidget(QWidget *parent = nullptr);

public slots:
    void deletingVideo(QString);
    void setVideoList(QList<Video>);
    void disable();

private:
    QGridLayout *windowLayout;

    QHBoxLayout *toolBarLayout;

    QVBoxLayout *mainLayout;

    QWidget *toolBar, *windowWidget, *mainWidget, *closeWidget;

    QPushButton *closeBtn;

    QScrollArea *scrollArea;

    QLabel *line;



signals:
    void addFileClicked();
    void deleteVideo(QString);
};

#endif // VIDEOWIDGET_H
