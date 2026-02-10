#ifndef SAVESCHEDULEDIALOG_H
#define SAVESCHEDULEDIALOG_H

#include <QDialog>

namespace Ui {
class saveScheduleDialog;
}

class saveScheduleDialog : public QDialog
{
    Q_OBJECT

public:
    explicit saveScheduleDialog(QWidget *parent = nullptr);
    ~saveScheduleDialog();

private:
    Ui::saveScheduleDialog *ui;
};

#endif // SAVESCHEDULEDIALOG_H
