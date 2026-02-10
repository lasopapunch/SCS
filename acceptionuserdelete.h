#ifndef ACCEPTIONUSERDELETE_H
#define ACCEPTIONUSERDELETE_H

#include <QDialog>

namespace Ui {
class acceptionUserDelete;
}

class acceptionUserDelete : public QDialog
{
    Q_OBJECT

public:
    explicit acceptionUserDelete(QString, QWidget *parent = nullptr);
    ~acceptionUserDelete();

private:
    Ui::acceptionUserDelete *ui;
    QString userId;

protected:
    void accept() override;

signals:
    void deleteUser(QString);
};

#endif // ACCEPTIONUSERDELETE_H
