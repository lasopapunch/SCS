#ifndef SERVERSETTINGSDIALOG_H
#define SERVERSETTINGSDIALOG_H

#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>

namespace Ui {
class ServerSettingsDialog;
}

class ServerSettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ServerSettingsDialog(QString name = "", QString ip = "", QString port = "", QWidget *parent = nullptr);
    ~ServerSettingsDialog();

    QLineEdit *nameEdit, *ipEdit, *portEdit;

private:
    Ui::ServerSettingsDialog *ui;

    QWidget *nameWidget, *ipWidget, *portWidget;
    QHBoxLayout *nameLayout, *ipLayout, *portLayout;
    QLabel *nameLabel, *ipLabel, *portLabel;


    bool invalid = false;

private slots:
    void validation();

signals:
    void settingsAccepted(QString, QString, QString);

protected:
    void accept() override;
};


#endif // SERVERSETTINGSDIALOG_H
