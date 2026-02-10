/********************************************************************************
** Form generated from reading UI file 'newuserdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWUSERDIALOG_H
#define UI_NEWUSERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_NewUserDialog
{
public:
    QVBoxLayout *verticalLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *NewUserDialog)
    {
        if (NewUserDialog->objectName().isEmpty())
            NewUserDialog->setObjectName("NewUserDialog");
        NewUserDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(NewUserDialog);
        verticalLayout->setObjectName("verticalLayout");
        buttonBox = new QDialogButtonBox(NewUserDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(NewUserDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, NewUserDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, NewUserDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(NewUserDialog);
    } // setupUi

    void retranslateUi(QDialog *NewUserDialog)
    {
        NewUserDialog->setWindowTitle(QCoreApplication::translate("NewUserDialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class NewUserDialog: public Ui_NewUserDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWUSERDIALOG_H
