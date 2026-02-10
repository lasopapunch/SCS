#ifndef SCREENLABEL_H
#define SCREENLABEL_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QPainter>
#include <QStyleOption>

class ScreenLabel : public QWidget
{
    Q_OBJECT
public:
    //explicit ScreenLabel(QWidget *parent = nullptr);
    explicit ScreenLabel(QString name, QString id, QString ip, int pWidth, int pHeight, int size, QWidget *parent = nullptr);

    QLabel *status;
    void setStatus(bool);
    void setRole(bool);

    QPushButton *scheduleBtn, *maintainBtn, *logBtn, *deleteBtn;

    QString screenId, screenName, screenIp;


private:
    QWidget *mainWidget, *infoWidget, *toolBar;
    QVBoxLayout *mainLayout, *infoLayout;
    QHBoxLayout *toolBarLayout;
    QLabel *background, *screenImg, *nameLbl, *idLbl, *orientation,
            *ipLbl, *screenSize, *resolution, *pinkLine;

private slots:
    void startSSH();

signals:
    void openScheduleClicked(QString, QString);
    void deleteClicked(QString);

protected:
    void paintEvent(QPaintEvent *pe) override;
};

#endif // SCREENLABEL_H
