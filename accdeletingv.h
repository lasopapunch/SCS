#ifndef ACCDELETINGV_H
#define ACCDELETINGV_H

#include <QDialog>

namespace Ui {
class accDeletingV;
}

class accDeletingV : public QDialog
{
    Q_OBJECT

public:
    explicit accDeletingV(QString id, QWidget *parent = nullptr);
    ~accDeletingV();

private:
    Ui::accDeletingV *ui;

    QString videoId;

protected:
    void accept() override;

signals:
    void deleteVideo(QString);

};

#endif // ACCDELETINGV_H
