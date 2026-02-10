#ifndef NEWSCREENDIALOG_H
#define NEWSCREENDIALOG_H

#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>

namespace Ui {
class NewScreenDialog;
}

class NewScreenDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NewScreenDialog(QWidget *parent = nullptr);
    ~NewScreenDialog();

private:
    Ui::NewScreenDialog *ui;

    QWidget *idWidget, *nameWidget, *ipWidget, *widthWidget, *heightWidget, *sizeWidget;
    QHBoxLayout *idLayout, *nameLayout, *ipLayout, *widthLayout, *heightLayout, *sizeLayout;
    QLabel *idLabel, *nameLabel, *ipLabel, *widthLabel, *heightLabel, *sizeLabel;
    QLineEdit *idEdit, *nameEdit, *ipEdit, *widthEdit, *heightEdit, *sizeEdit;

    bool invalid = false;

private slots:
    void applyChanges();

signals:
    void addScreen(QString, QString, QString, int, int, int);

protected:
    void accept() override;
};

#endif // NEWSCREENDIALOG_H
