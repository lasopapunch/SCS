#ifndef VIDEOINFOSMALL_H
#define VIDEOINFOSMALL_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>


class VideoInfoSmall : public QWidget
{
    Q_OBJECT
public:
    explicit VideoInfoSmall(QString idIns, QString name, QString duration, QString resolution, QByteArray frame, QWidget *parent = nullptr);

    QLabel *nameLbl;

    QString id;

private:
    QWidget *mainWidget, *infoWidget;

    QHBoxLayout *mainLayout;

    QVBoxLayout *lineLayout, *infoLayout;

    QLabel *background, *preview, *durationLbl, *resolutionLbl, *bottomLine;

signals:
};

#endif // VIDEOINFOSMALL_H
