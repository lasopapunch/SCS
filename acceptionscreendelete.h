#ifndef ACCEPTIONSCREENDELETE_H
#define ACCEPTIONSCREENDELETE_H

#include <QDialog>

namespace Ui {
class AcceptionScreenDelete;
}

class AcceptionScreenDelete : public QDialog
{
    Q_OBJECT

public:
    explicit AcceptionScreenDelete(QString id, QWidget *parent = nullptr);
    ~AcceptionScreenDelete();

private:
    Ui::AcceptionScreenDelete *ui;
    QString screenId;

protected:
    void accept() override;

signals:
    void deleteScreen(QString);
};

#endif // ACCEPTIONSCREENDELETE_H
