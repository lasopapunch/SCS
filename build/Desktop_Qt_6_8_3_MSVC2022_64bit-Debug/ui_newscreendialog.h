/********************************************************************************
** Form generated from reading UI file 'newscreendialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWSCREENDIALOG_H
#define UI_NEWSCREENDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_NewScreenDialog
{
public:
    QVBoxLayout *verticalLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *NewScreenDialog)
    {
        if (NewScreenDialog->objectName().isEmpty())
            NewScreenDialog->setObjectName("NewScreenDialog");
        NewScreenDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(NewScreenDialog);
        verticalLayout->setObjectName("verticalLayout");
        buttonBox = new QDialogButtonBox(NewScreenDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(NewScreenDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, NewScreenDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, NewScreenDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(NewScreenDialog);
    } // setupUi

    void retranslateUi(QDialog *NewScreenDialog)
    {
        NewScreenDialog->setWindowTitle(QCoreApplication::translate("NewScreenDialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class NewScreenDialog: public Ui_NewScreenDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWSCREENDIALOG_H
