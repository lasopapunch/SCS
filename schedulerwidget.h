#ifndef SCHEDULERWIDGET_H
#define SCHEDULERWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QScrollArea>
#include <QJsonDocument>
#include <scheduler.h>
#include <network.h>
#include <videoinfosmall.h>
#include <schedulersidebar.h>
#include <savescheduledialog.h>
#include <templateslist.h>

class SchedulerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SchedulerWidget(Network *net, QWidget *parent = nullptr);

    QPushButton *saveBtn, *clearBtn, *backBtn, *templateBtn;

    QString screenId;

    SchedulerSideBar *sideBar;

    void setData(QString name, QString id, QJsonDocument schedule);

public slots:
    void saveSchedule();
    void activateSave();
    void openSchedule(QJsonDocument doc);

private:

    QVBoxLayout *windowLayout;

    Network *networker;

    QWidget *toolBar;
    QHBoxLayout *toolBarLayout;

    Scheduler *scheduler;

    QLabel *screenName;

    QScrollArea *scrollArea;

    QWidget *mainView, *backBtnWidget;
    QHBoxLayout *mainViewLayout;

    saveScheduleDialog *saveDialog;

    TemplatesList *templatesList;

    QLabel *line;

    bool invariantFlag = false;

private slots:
    void adjustTimeMark(int);

signals:
    void backClicked();
    void saveScheduleClicked(QString, QJsonDocument);
};

#endif // SCHEDULERWIDGET_H
