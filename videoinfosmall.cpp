#include "videoinfosmall.h"
#include <QFontDatabase>

VideoInfoSmall::VideoInfoSmall(QString idIns, QString name, QString duration, QString resolution, QByteArray frame, QWidget *parent)
    : QWidget{parent}
{
    id = idIns;
    id.replace(" ","");
    //Шрифт
    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont regular(family);
    regular.setPixelSize(12);

    //Стили и размер виджета
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    this->setStyleSheet("background-color:rgb(31, 0, 10); color:rgb(216, 191, 216);");

    mainWidget = new QWidget();
    mainWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    preview = new QLabel();
    QPixmap prev;
    prev.loadFromData(frame);
    preview->setFixedWidth(48);
    preview->setFixedHeight(27);
    preview->setPixmap(prev.scaledToWidth(preview->width(), Qt::SmoothTransformation));
    preview->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    preview->setAlignment(Qt::AlignCenter);

    infoWidget = new QWidget();
    infoWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    nameLbl = new QLabel();
    nameLbl->setText(name);
    nameLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nameLbl->setFont(regular);
    nameLbl->setStyleSheet("color:White");

    durationLbl = new QLabel();
    durationLbl->setText(duration);
    durationLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    durationLbl->setFont(regular);
    durationLbl->setStyleSheet("color:White");

    resolutionLbl = new QLabel();
    resolutionLbl->setText(resolution);
    resolutionLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    resolutionLbl->setFont(regular);
    resolutionLbl->setStyleSheet("color:White");

    infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(0);
    infoLayout->addWidget(nameLbl);
    infoLayout->addWidget(durationLbl);
    infoLayout->addWidget(resolutionLbl);

    infoWidget->setLayout(infoLayout);
    infoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);


    mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(4);
    mainLayout->setContentsMargins(10,0,10,0);

    mainLayout->addWidget(preview);
    mainLayout->addWidget(infoWidget);
    mainWidget->setLayout(mainLayout);

    lineLayout = new QVBoxLayout();
    lineLayout->setSpacing(0);
    lineLayout->setContentsMargins(10,0,10,0);

    bottomLine = new QLabel();
    bottomLine->setFixedHeight(2);
    bottomLine->setStyleSheet("background-color:hotPink");
    bottomLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    lineLayout->addWidget(mainWidget);
    lineLayout->addWidget(bottomLine);
    this->setLayout(lineLayout);

}
