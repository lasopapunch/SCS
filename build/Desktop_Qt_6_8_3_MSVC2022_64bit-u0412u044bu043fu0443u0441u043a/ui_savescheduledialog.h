/********************************************************************************
** Form generated from reading UI file 'savescheduledialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SAVESCHEDULEDIALOG_H
#define UI_SAVESCHEDULEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_saveScheduleDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *saveScheduleDialog)
    {
        if (saveScheduleDialog->objectName().isEmpty())
            saveScheduleDialog->setObjectName("saveScheduleDialog");
        saveScheduleDialog->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(saveScheduleDialog->sizePolicy().hasHeightForWidth());
        saveScheduleDialog->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(saveScheduleDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(saveScheduleDialog);
        label->setObjectName("label");
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        buttonBox = new QDialogButtonBox(saveScheduleDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(saveScheduleDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, saveScheduleDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, saveScheduleDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(saveScheduleDialog);
    } // setupUi

    void retranslateUi(QDialog *saveScheduleDialog)
    {
        saveScheduleDialog->setWindowTitle(QCoreApplication::translate("saveScheduleDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("saveScheduleDialog", "\320\222\321\201\320\265 \320\275\320\265\321\201\320\276\321\205\321\200\320\260\320\275\320\265\320\275\320\275\321\213\320\265 \320\264\320\260\320\275\320\275\321\213\320\265 \320\261\321\203\320\264\321\203\321\202 \320\277\320\276\321\202\320\265\321\200\321\217\320\275\321\213. \320\222\321\213 \321\203\320\262\320\265\321\200\320\265\320\275\321\213?", nullptr));
    } // retranslateUi

};

namespace Ui {
    class saveScheduleDialog: public Ui_saveScheduleDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SAVESCHEDULEDIALOG_H
