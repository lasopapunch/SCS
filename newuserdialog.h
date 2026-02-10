#ifndef NEWUSERDIALOG_H
#define NEWUSERDIALOG_H

#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <network.h>

namespace Ui {
class NewUserDialog;
}

class NewUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NewUserDialog(QWidget *parent = nullptr);
    ~NewUserDialog();

    QLineEdit *nameEdit, *passEdit, *doublePassEdit;

    QComboBox *roleBox;

private:
    Ui::NewUserDialog *ui;

    QWidget *nameWidget, *roleWidget, *passWidget, *doublePassWidget, *passwordEditWidget;
    QHBoxLayout *nameLayout, *roleLayout, *passLayout, *doublePassLayout, *passwordEditLayout;
    QLabel *nameLabel, *roleLabel, *passLabel, *doublePassLabel, *hint;
    QPushButton *showPassBtn;

    QList<User> userList;

    bool invalid = false;

public slots:
    void showPassword();
    void setUserList(QList<User>);

private slots:
    void applyChanges();

signals:
    void addUser(QString, QString, int);

protected:
    void accept() override;
};

#endif // NEWUSERDIALOG_H
