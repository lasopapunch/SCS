#include "pinelement.h"
#include <QFontDatabase>

pinElement::pinElement(int type, QString name,QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    this->setFixedHeight(48);
    this->setStyleSheet("background-color:");

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont regular(family);
    regular.setPixelSize(12);

    mainLayout = new QVBoxLayout();
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    this->setLayout(mainLayout);

    pinInfo = new QWidget();
    pinInfo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    infoLayout = new QHBoxLayout();
    infoLayout->setContentsMargins(0,5,0,5);
    infoLayout->setSpacing(10);

    pinInfo->setLayout(infoLayout);

    pinIcon = new QSvgWidget();
    pinIcon->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    pinIcon->setFixedSize(QSize(31,38));
    switch (type) {
    case 0:
        pinIcon->load(QString(":/resources/img/icons/pin-cafe.svg"));
        break;
    case 1:
        pinIcon->load(QString(":/resources/img/icons/pin-culture.svg"));
        break;
    case 2:
        pinIcon->load(QString(":/resources/img/icons/pin-education.svg"));
        break;
    case 3:
        pinIcon->load(QString(":/resources/img/icons/pin-kids.svg"));
        break;
    case 4:
        pinIcon->load(QString(":/resources/img/icons/pin-nature.svg"));
        break;
    case 5:
        pinIcon->load(QString(":/resources/img/icons/pin-pamat.svg"));
        break;
    case 6:
        pinIcon->load(QString(":/resources/img/icons/pin-rent.svg"));
        break;
    case 7:
        pinIcon->load(QString(":/resources/img/icons/pin-sosedi.svg"));
        break;
    case 8:
        pinIcon->load(QString(":/resources/img/icons/pin-sport.svg"));
        break;
    }
    //pinIcon->setStyleSheet("background-color:white;");

    pinName = new QLabel();
    pinName->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    pinName->setFixedHeight(38);
    pinName->setFont(regular);
    pinName->setText(name);
    //pinName->setStyleSheet("background-color:grey");

    infoLayout->addWidget(pinIcon);
    infoLayout->addWidget(pinName);

    pinkLine = new QLabel();
    pinkLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    pinkLine->setFixedHeight(2);
    pinkLine->setStyleSheet("background-color:hotpink;");

    mainLayout->addWidget(pinInfo);
    mainLayout->addWidget(pinkLine);
}
