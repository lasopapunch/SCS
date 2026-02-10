/********************************************************************************
** Form generated from reading UI file 'savenewtmpdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SAVENEWTMPDIALOG_H
#define UI_SAVENEWTMPDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SaveNewTmpDialog
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget;
    QVBoxLayout *verticalLayout_2;
    QLabel *hint;
    QLineEdit *nameEdit;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *SaveNewTmpDialog)
    {
        if (SaveNewTmpDialog->objectName().isEmpty())
            SaveNewTmpDialog->setObjectName("SaveNewTmpDialog");
        SaveNewTmpDialog->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(SaveNewTmpDialog->sizePolicy().hasHeightForWidth());
        SaveNewTmpDialog->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(SaveNewTmpDialog);
        verticalLayout->setObjectName("verticalLayout");
        widget = new QWidget(SaveNewTmpDialog);
        widget->setObjectName("widget");
        verticalLayout_2 = new QVBoxLayout(widget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        hint = new QLabel(widget);
        hint->setObjectName("hint");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(hint->sizePolicy().hasHeightForWidth());
        hint->setSizePolicy(sizePolicy1);
        hint->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_2->addWidget(hint);

        nameEdit = new QLineEdit(widget);
        nameEdit->setObjectName("nameEdit");

        verticalLayout_2->addWidget(nameEdit);


        verticalLayout->addWidget(widget);

        buttonBox = new QDialogButtonBox(SaveNewTmpDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(SaveNewTmpDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, SaveNewTmpDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, SaveNewTmpDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(SaveNewTmpDialog);
    } // setupUi

    void retranslateUi(QDialog *SaveNewTmpDialog)
    {
        SaveNewTmpDialog->setWindowTitle(QCoreApplication::translate("SaveNewTmpDialog", "Dialog", nullptr));
        hint->setText(QCoreApplication::translate("SaveNewTmpDialog", "\320\222\320\260\321\210\320\265\320\274\321\203 \321\210\320\260\320\261\320\273\320\276\320\275\321\203 \320\275\320\265\320\276\320\261\321\205\320\276\320\264\320\270\320\274\320\276 \320\277\321\200\320\270\320\264\321\203\320\274\320\260\321\202\321\214 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265, \320\264\320\276\321\201\321\202\320\276\320\271\320\275\320\276\320\265 \320\265\320\263\320\276 \321\201\320\276\320\262\320\265\321\200\321\210\320\265\320\275\321\201\321\202\320\262\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SaveNewTmpDialog: public Ui_SaveNewTmpDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SAVENEWTMPDIALOG_H
