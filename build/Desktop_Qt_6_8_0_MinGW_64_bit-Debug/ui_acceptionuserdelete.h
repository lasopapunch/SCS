/********************************************************************************
** Form generated from reading UI file 'acceptionuserdelete.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ACCEPTIONUSERDELETE_H
#define UI_ACCEPTIONUSERDELETE_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_acceptionUserDelete
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *acceptionUserDelete)
    {
        if (acceptionUserDelete->objectName().isEmpty())
            acceptionUserDelete->setObjectName("acceptionUserDelete");
        acceptionUserDelete->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(acceptionUserDelete->sizePolicy().hasHeightForWidth());
        acceptionUserDelete->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(acceptionUserDelete);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(acceptionUserDelete);
        label->setObjectName("label");
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        buttonBox = new QDialogButtonBox(acceptionUserDelete);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(acceptionUserDelete);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, acceptionUserDelete, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, acceptionUserDelete, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(acceptionUserDelete);
    } // setupUi

    void retranslateUi(QDialog *acceptionUserDelete)
    {
        acceptionUserDelete->setWindowTitle(QCoreApplication::translate("acceptionUserDelete", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("acceptionUserDelete", "\320\237\320\276\320\273\321\214\320\267\320\276\320\262\320\260\321\202\320\265\320\273\321\214 \320\261\321\203\320\264\320\265\321\202 \321\203\320\264\320\260\320\273\320\265\320\275 \320\261\320\265\320\267\320\262\320\276\320\267\320\262\321\200\320\260\321\202\320\275\320\276. \320\222\321\213 \321\203\320\262\320\265\321\200\320\265\320\275\321\213?", nullptr));
    } // retranslateUi

};

namespace Ui {
    class acceptionUserDelete: public Ui_acceptionUserDelete {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ACCEPTIONUSERDELETE_H
