#ifndef SCREENWIDGET_H
#define SCREENWIDGET_H

#include <QWidget>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QTimer>
#include <screenlabel.h>
#include <network.h>
#include <newscreendialog.h>

class ScreenWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ScreenWidget(QWidget *parent = nullptr);
    QPushButton *updateBtn, *searchBtn, *addBtn, *closeBtn;
    NewScreenDialog *newScreenDlg;

public slots:
    void setScreenList(QList<Screen>, bool);
    void deletingScreen(QString);
    void update();
    void disable();


private:
    QTimer *updateTimer;

    QVBoxLayout *windowLayout;

    QWidget *toolBar, *closeWidget;
    QHBoxLayout *toolBarLayout;

    QLabel *line;

    QWidget *screens;
    QGridLayout *screenLayout;

    QScrollArea *scrollArea;





signals:
    void searchClicked();
    void updateClicked();
    void openSchedule(int, QString, QString);
    void deleteScreen(QString);
};

#endif // SCREENWIDGET_H
