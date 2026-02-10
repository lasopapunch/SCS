#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QScrollArea>
#include <QJsonDocument>
#include <QFrame>
#include <QPropertyAnimation>
#include <screenlabel.h>
#include <videoinfo.h>
#include <network.h>
#include <screenwidget.h>
#include <searchwindow.h>
#include <videowidget.h>
#include <schedulerwidget.h>
#include <templatewidget.h>
#include <loginwidget.h>
#include <settingswidget.h>
#include <mapwidget.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

struct Settings
{
    QString name, ip, port;
};


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();



private:
    Ui::MainWindow *ui;
    Network *networkWorker;
    QScrollArea *scrollArea;
    SearchWindow *searchWindow;
    VideoWidget *videoWidget;
    ScreenWidget *screenWidget;
    SchedulerWidget *schedulerWidget;
    TemplateWidget *templateWidget;
    SettingsWidget *settingsWidget;
    LoginWidget *loginWidget;
    MapWidget *mapWidget;
    Settings settings;

    QHBoxLayout *mainWidgetLayout;

    QPropertyAnimation *showSideBarAnim, *hideSideBarAnim;

    QLabel *sideBarDummy;

    QString userId;
    bool isAdmin = false;
    bool userBlock = true;



private slots:
    void showVideoList();
    void showScreenList();
    void showScheduler(QString name, QString id, QJsonDocument schedule);
    void showTemplates();
    void showMap();
    void showSettings();
    void addFile();
    void showSearchScreenWindow();
    void acceptNewSettings();

public slots:
    void setBtnsEnable(bool);
    void login(int, int, QString, int);
    void logout();
    void showSideBar();
    void hideSideBar();

signals:
    void requestVideoList(int emitent, QString name = "", QString id = "");
    void loadMap();
};
#endif // MAINWINDOW_H
