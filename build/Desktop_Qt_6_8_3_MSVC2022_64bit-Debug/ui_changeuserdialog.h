/********************************************************************************
** Form generated from reading UI file 'changeuserdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHANGEUSERDIALOG_H
#define UI_CHANGEUSERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ChangeUserDialog
{
public:
    QVBoxLayout *verticalLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *ChangeUserDialog)
    {
        if (ChangeUserDialog->objectName().isEmpty())
            ChangeUserDialog->setObjectName("ChangeUserDialog");
        ChangeUserDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(ChangeUserDialog);
        verticalLayout->setObjectName("verticalLayout");
        buttonBox = new QDialogButtonBox(ChangeUserDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(ChangeUserDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, ChangeUserDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, ChangeUserDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(ChangeUserDialog);
    } // setupUi

    void retranslateUi(QDialog *ChangeUserDialog)
    {
        ChangeUserDialog->setWindowTitle(QCoreApplication::translate("ChangeUserDialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChangeUserDialog: public Ui_ChangeUserDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHANGEUSERDIALOG_H
