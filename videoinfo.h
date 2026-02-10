#ifndef VIDEOINFO_H
#define VIDEOINFO_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <accdeletingv.h>

class VideoInfo : public QWidget
{
    Q_OBJECT
public:
    explicit VideoInfo(QWidget *parent = nullptr);
    explicit VideoInfo(QString idIns, QString name, QString duration, int size, QString resolution, QByteArray frame, QWidget *parent = nullptr);

private:
    QWidget *mainWidget, *infoWidget;

    QHBoxLayout *mainLayout;

    QVBoxLayout *lineLayout, *infoLayout;

    QLabel *background, *preview, *nameLbl, *durationLbl, *orientationLbl, *sizeLbl, *resolutionLbl, *bottomLine;

    QPushButton *deleteBtn, *addBtn;

    accDeletingV *acceptionDial;

    QString id;

signals:
    void deleteVideoClicked(QString id);
    void addVideoClicked();
};

#endif // VIDEOINFO_H
