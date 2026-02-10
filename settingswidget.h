#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QLineEdit>
#include <QTableWidget>
#include <userinfo.h>
#include <network.h>
#include <acceptionuserdelete.h>
#include <changeuserdialog.h>
#include <newuserdialog.h>

class SettingsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SettingsWidget(QString, QString, QString, QWidget *parent = nullptr);

    QPushButton *serverBtn, *usersBtn, *acceptServerBtn, *backServerBtn, *addUserBtn, *backUserBtn, *closeBtn;
    QLineEdit *nameEdit, *ipEdit, *portEdit;

    QString userId;

    bool isAdmin, userBlock;
    QList<User> userList;

private:


    QWidget *toolBar, *serverToolBar, *userToolBar, *mainView, *backServerWidget, *backUserWidget, *closeWidget;

    QHBoxLayout *toolBarLayout, *serverToolBarLayout, *userToolBarLayout, *mainViewLayout;

    QVBoxLayout *windowLayout;

    QLabel *line;

    QScrollArea *serverScrollArea;
    QWidget *serverWidget, *nameWidget, *ipWidget, *portWidget;
    QVBoxLayout *serverLayout;
    QHBoxLayout *nameLayout, *ipLayout, *portLayout;
    QLabel *nameLabel, *ipLabel, *portLabel;

    QScrollArea *userScrollArea;
    QWidget *userWidget;
    QVBoxLayout *userLayout;

    NewUserDialog *newUserDialog;


    bool serverInvalid = false;

    //QScrollArea *userScrollArea;

public slots:
    void setUserList(QList<User>);
    void setUserPrivelege(QString, bool, bool);

private slots:
    void serverValidation();
    void serverSettingsSave();
    void deletingUser(QString);
    void changingUser(QString, QString, int, int);

signals:
    void serverSettingsChanged();
    void requestingUsers();
    void deleteUser(QString);
    void addUser(QString, QString, int);
    void changeUser(QString, QString, QString, int);
};

#endif // SETTINGSWIDGET_H
