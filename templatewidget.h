#ifndef TEMPLATEWIDGET_H
#define TEMPLATEWIDGET_H

#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <scheduler.h>
#include <schedulersidebar.h>
#include <templatesidebar.h>
#include <savenewtmpdialog.h>

class TemplateWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TemplateWidget(Network *net, QWidget *parent = nullptr);

    QPushButton *newBtn, *openBtn, *saveBtn, *clearBtn, *closeBtn, *backBtn;

    TemplateSideBar *templateSideBar;

    SchedulerSideBar *videoSideBar;

private:
    Network *networker;

    bool invariantFlag = false, updateFlag = true;
    QString tempId, tempName;

    QWidget *toolBar, *mainView, *closeWidget, *templateView;

    QHBoxLayout *toolBarLayout, *mainViewLayout;

    QVBoxLayout *windowLayout, *templateLayout;

    Scheduler *scheduler;

    QScrollArea *scrollArea;

    SaveNewTmpDialog *saveDialog;

    QLabel *line;

    QLineEdit *templateName;

    QString generateDefaultName();



private slots:
    void openTemplate(QString id, QString name, QJsonDocument doc);
    void deleteTemplate();
    void sendTemplate();
    void activateSave();

signals:
    void saveTemplateClicked(bool, QString, QString, QJsonDocument);
};

#endif // TEMPLATEWIDGET_H
