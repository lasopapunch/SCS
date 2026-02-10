/********************************************************************************
** Form generated from reading UI file 'serversettingsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SERVERSETTINGSDIALOG_H
#define UI_SERVERSETTINGSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ServerSettingsDialog
{
public:
    QVBoxLayout *verticalLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *ServerSettingsDialog)
    {
        if (ServerSettingsDialog->objectName().isEmpty())
            ServerSettingsDialog->setObjectName("ServerSettingsDialog");
        ServerSettingsDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(ServerSettingsDialog);
        verticalLayout->setObjectName("verticalLayout");
        buttonBox = new QDialogButtonBox(ServerSettingsDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(ServerSettingsDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, ServerSettingsDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, ServerSettingsDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(ServerSettingsDialog);
    } // setupUi

    void retranslateUi(QDialog *ServerSettingsDialog)
    {
        ServerSettingsDialog->setWindowTitle(QCoreApplication::translate("ServerSettingsDialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ServerSettingsDialog: public Ui_ServerSettingsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SERVERSETTINGSDIALOG_H
