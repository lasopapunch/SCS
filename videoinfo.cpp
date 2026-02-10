#include "videoinfo.h"
#include <QFontDatabase>
#include <QString>
#include <QPixmap>
#include <QDebug>

VideoInfo::VideoInfo(QWidget *parent)
    : QWidget{parent}
{
    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont regular(family);
    regular.setPixelSize(46);
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    lineLayout = new QVBoxLayout();
    lineLayout->setSpacing(10);
    lineLayout->setContentsMargins(10,0,10,0);

    this->setLayout(lineLayout);

    mainWidget = new QWidget();
    mainWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
    mainWidget->setFixedHeight(120);

    mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10,0,10,0);

    addBtn = new QPushButton();
    addBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    addBtn->setFont(regular);
    addBtn->setText("+");
    addBtn->setFlat(true);
    addBtn->setStyleSheet("QPushButton {outline: none;}"
                          "QPushButton:hover{background-color:white;}"
                          "QPushButton:pressed{background:transparent;}");
    connect(addBtn, &QPushButton::released,this,[this](){emit addVideoClicked();});

    mainLayout->addWidget(addBtn);
    mainWidget->setLayout(mainLayout);

    bottomLine = new QLabel();
    bottomLine->setFixedHeight(2);
    bottomLine->setStyleSheet("background-color:hotPink");
    bottomLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    lineLayout->addWidget(mainWidget);
    lineLayout->addWidget(bottomLine);
}

VideoInfo::VideoInfo(QString idIns, QString name, QString duration, int size, QString resolution, QByteArray frame, QWidget *parent)
    : QWidget{parent}
{
    id = idIns;
    id.replace(" ","");
    //Шрифт
    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont regular(family);
    regular.setPixelSize(16);

    //Стили и размер виджета
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    //acceptionDial = new accDeletingV();
    // connect(acceptionDial, &QDialog::accepted, this, [this](){if(!id.isEmpty()&&id.length()==8)
    //                                                             emit deleteVideoClicked(id);
    //                                                             });

    mainWidget = new QWidget();
    mainWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
    mainWidget->setFixedHeight(120);

    preview = new QLabel();
    QPixmap prev;
    prev.loadFromData(frame);
    preview->setFixedWidth(160);
    preview->setFixedHeight(90);
    preview->setPixmap(prev.scaled(preview->size(),Qt::KeepAspectRatio, Qt::SmoothTransformation));
    preview->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    preview->setAlignment(Qt::AlignCenter);

    infoWidget = new QWidget();
    infoWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
    infoWidget->setFixedHeight(120);

    nameLbl = new QLabel();
    nameLbl->setText("<b>Название:</b> <font color=\"#D8BFD8\">" + name + "</>");
    nameLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nameLbl->setFont(regular);
    nameLbl->setStyleSheet("color:White");

    durationLbl = new QLabel();
    durationLbl->setText("<b>Продолжительность:</b> <font color=\"#D8BFD8\">" + duration + "</>");
    durationLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    durationLbl->setFont(regular);
    durationLbl->setStyleSheet("color:White");

    resolutionLbl = new QLabel();
    resolutionLbl->setText("<b>Разрешение:</b> <font color=\"#D8BFD8\">" + resolution + "</>");
    resolutionLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    resolutionLbl->setFont(regular);
    resolutionLbl->setStyleSheet("color:White");

    orientationLbl = new QLabel();
    QStringList resolutionList = resolution.split("x");
    int videoWidth = resolutionList[0].toInt();
    int videoHeight = resolutionList[1].toInt();
    if(videoWidth>=videoHeight)
        orientationLbl->setText("<b>Ориентация:</b> <font color=\"#D8BFD8\">Альбомная</>");
    else
        orientationLbl->setText("<b>Ориентация:</b> <font color=\"#D8BFD8\">Книжная</>");
    orientationLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    orientationLbl->setFont(regular);
    orientationLbl->setStyleSheet("color:White");

    sizeLbl = new QLabel();
    sizeLbl->setText("<b>Размер:</b> <font color=\"#D8BFD8\">" + QString::number(size/1048576)+" МБ</>");
    sizeLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    sizeLbl->setFont(regular);
    sizeLbl->setStyleSheet("color:White");

    infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(0);
    infoLayout->addWidget(nameLbl);
    infoLayout->addWidget(durationLbl);
    infoLayout->addWidget(resolutionLbl);
    infoLayout->addWidget(orientationLbl);
    infoLayout->addWidget(sizeLbl);

    infoWidget->setLayout(infoLayout);
    infoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    deleteBtn = new QPushButton();
    deleteBtn->setFlat(true);
    deleteBtn->setStyleSheet("QPushButton {outline: none;}"
                             "QPushButton:pressed{background:transparent;}");
    QPixmap pixmap(":/resources/img/trash.png");
    QIcon ButtonIcon(pixmap.scaled(30,30,Qt::KeepAspectRatio,Qt::SmoothTransformation));
    deleteBtn->setIcon(ButtonIcon);
    deleteBtn->setIconSize(pixmap.rect().size());
    deleteBtn->setFixedWidth(100);
    deleteBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    connect(deleteBtn, &QPushButton::released, this, [this](){emit deleteVideoClicked(id);});


    mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10,0,10,0);

    mainLayout->addWidget(preview);
    mainLayout->addWidget(infoWidget);
    mainLayout->addWidget(deleteBtn);
    mainWidget->setLayout(mainLayout);

    lineLayout = new QVBoxLayout();
    lineLayout->setSpacing(10);
    lineLayout->setContentsMargins(10,0,10,0);

    bottomLine = new QLabel();
    bottomLine->setFixedHeight(2);
    bottomLine->setStyleSheet("background-color:hotPink");
    bottomLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    lineLayout->addWidget(mainWidget);
    lineLayout->addWidget(bottomLine);
    this->setLayout(lineLayout);

}
