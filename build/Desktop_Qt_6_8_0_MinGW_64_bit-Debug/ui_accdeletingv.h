/********************************************************************************
** Form generated from reading UI file 'accdeletingv.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ACCDELETINGV_H
#define UI_ACCDELETINGV_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_accDeletingV
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *accDeletingV)
    {
        if (accDeletingV->objectName().isEmpty())
            accDeletingV->setObjectName("accDeletingV");
        accDeletingV->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(accDeletingV->sizePolicy().hasHeightForWidth());
        accDeletingV->setSizePolicy(sizePolicy);
        accDeletingV->setModal(false);
        verticalLayout = new QVBoxLayout(accDeletingV);
        verticalLayout->setSpacing(20);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(20, 20, 20, 20);
        label = new QLabel(accDeletingV);
        label->setObjectName("label");
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        buttonBox = new QDialogButtonBox(accDeletingV);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(accDeletingV);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, accDeletingV, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, accDeletingV, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(accDeletingV);
    } // setupUi

    void retranslateUi(QDialog *accDeletingV)
    {
        accDeletingV->setWindowTitle(QCoreApplication::translate("accDeletingV", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("accDeletingV", "\320\222\320\270\320\264\320\265\320\276 \320\261\321\203\320\264\320\265\321\202 \321\203\320\264\320\260\320\273\320\265\320\275\320\276 \320\261\320\265\320\267\320\262\320\276\320\267\320\262\321\200\320\260\321\202\320\275\320\276. \320\222\321\213 \321\203\320\262\320\265\321\200\320\265\320\275\321\213?", nullptr));
    } // retranslateUi

};

namespace Ui {
    class accDeletingV: public Ui_accDeletingV {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ACCDELETINGV_H
