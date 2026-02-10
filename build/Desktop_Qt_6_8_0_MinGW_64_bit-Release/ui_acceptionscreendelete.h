/********************************************************************************
** Form generated from reading UI file 'acceptionscreendelete.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ACCEPTIONSCREENDELETE_H
#define UI_ACCEPTIONSCREENDELETE_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AcceptionScreenDelete
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *AcceptionScreenDelete)
    {
        if (AcceptionScreenDelete->objectName().isEmpty())
            AcceptionScreenDelete->setObjectName("AcceptionScreenDelete");
        AcceptionScreenDelete->resize(400, 300);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(AcceptionScreenDelete->sizePolicy().hasHeightForWidth());
        AcceptionScreenDelete->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(AcceptionScreenDelete);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(AcceptionScreenDelete);
        label->setObjectName("label");
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label);

        buttonBox = new QDialogButtonBox(AcceptionScreenDelete);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        buttonBox->setCenterButtons(true);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(AcceptionScreenDelete);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, AcceptionScreenDelete, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, AcceptionScreenDelete, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(AcceptionScreenDelete);
    } // setupUi

    void retranslateUi(QDialog *AcceptionScreenDelete)
    {
        AcceptionScreenDelete->setWindowTitle(QCoreApplication::translate("AcceptionScreenDelete", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("AcceptionScreenDelete", "\320\255\320\272\321\200\320\260\320\275 \320\261\321\203\320\264\320\265\321\202 \321\203\320\264\320\260\320\273\320\265\320\275 \320\261\320\265\320\267\320\262\320\276\320\267\320\262\321\200\320\260\321\202\320\275\320\276. \320\222\321\213 \321\203\320\262\320\265\321\200\320\265\320\275\321\213?", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AcceptionScreenDelete: public Ui_AcceptionScreenDelete {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ACCEPTIONSCREENDELETE_H
