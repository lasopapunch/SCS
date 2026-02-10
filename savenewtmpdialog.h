#ifndef SAVENEWTMPDIALOG_H
#define SAVENEWTMPDIALOG_H

#include <QDialog>

namespace Ui {
class SaveNewTmpDialog;
}

class SaveNewTmpDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SaveNewTmpDialog(QWidget *parent = nullptr);
    ~SaveNewTmpDialog();

    QString templateName;
    void clearName();

private:
    Ui::SaveNewTmpDialog *ui;

private slots:
    void nameChanged();
};

#endif // SAVENEWTMPDIALOG_H
