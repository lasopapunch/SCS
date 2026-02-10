#ifndef CHANGEUSERDIALOG_H
#define CHANGEUSERDIALOG_H

#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <network.h>

namespace Ui {
class ChangeUserDialog;
}

class ChangeUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ChangeUserDialog(QString id, QString name, QList<User> users, QWidget *parent = nullptr);
    ~ChangeUserDialog();
    QLineEdit *nameEdit, *passEdit, *doublePassEdit;

    QComboBox *roleBox;

    QString userId;
    QString userName;
    QList<User> userList;

private:
    Ui::ChangeUserDialog *ui;

    QWidget *nameWidget, *roleWidget, *passWidget, *doublePassWidget, *allPassWidget, *passwordEditWidget;
    QHBoxLayout *nameLayout, *roleLayout, *passLayout, *doublePassLayout, *passwordEditLayout;
    QVBoxLayout *allPassLayout;
    QLabel *nameLabel, *roleLabel, *passLabel, *doublePassLabel, *hint;
    QPushButton *passBtn, *showPassBtn;


    bool invalid = false;

private slots:
    void applyChanges();

public slots:
    void setUserSets(QString, int, int);
    void setPasswordEdit();
    void unsetPasswordEdit();
    void showPassword();


signals:
    void changeUser(QString, QString, QString, int);

protected:
    void accept() override;
};

#endif // CHANGEUSERDIALOG_H
