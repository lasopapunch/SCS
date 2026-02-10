#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QSettings>
#include <QKeyEvent>
#include <serversettingsdialog.h>

struct Config
{
    QString name, ip, port;
};

class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);

    QLabel *hint;

    bool attemptFailed = false;

    QLineEdit *login, *password;

    ServerSettingsDialog *setDialog;

private:
    QWidget *background, *serverWidget, *loginWidget, *passwordWidget, *passwordEditWidget;
    QHBoxLayout *serverLayout, *passwordEditLayout;
    QVBoxLayout *mainLayout, *cellLayout, *loginLayout, *passwordLayout;

    QLabel *loginLabel, *passwordLabel, *serverName;
    QPushButton *loginBtn, *settingsBtn, *showPassBtn;

    Config settings;



public slots:
    void loginAttempt();
    void clearHint();
    void openSettings();
    void acceptSettings(QString, QString, QString);
    void showPassword();

signals:
    void loginClicked(QString, QString);
    void settingsChanged();

protected:
    void keyPressEvent(QKeyEvent *event) override;

};

#endif // LOGINWIDGET_H
