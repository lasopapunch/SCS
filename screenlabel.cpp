#include "screenlabel.h"
#include <QFontDatabase>
#include <QDebug>

// ScreenLabel::ScreenLabel(QWidget *parent)
//     : QWidget{parent}
// {

// }

ScreenLabel::ScreenLabel(QString name, QString id, QString ip, int pWidth, int pHeight, int size, QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    this->setStyleSheet("background-color:black");

    screenId = id;
    screenIp = ip;
    screenName = name;

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(24);

    mainLayout = new QVBoxLayout();
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setContentsMargins(10,10,10,10);
    mainLayout->setSpacing(10);

    this->setLayout(mainLayout);

    screenImg = new QLabel();
    screenImg->setStyleSheet("background-color:transparent;");
    QPixmap screenPxMap(":/resources/img/screen.png");
    screenImg->setFixedHeight(screenPxMap.width());
    QString orientationStr = "(Альбомная)";
    if(pWidth<pHeight)
    {
        screenPxMap = QPixmap(":/resources/img/screen_vertical.png");
        orientationStr = "(Книжная)";
    }
    screenImg->setPixmap(screenPxMap);
    screenImg->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    screenImg->setAlignment(Qt::AlignCenter);

    QVBoxLayout *imgLayout = new QVBoxLayout();
    imgLayout->setAlignment(Qt::AlignCenter);
    imgLayout->setSpacing(0);
    screenImg->setLayout(imgLayout);

    doloman.setPixelSize(18);

    screenSize = new QLabel();
    screenSize->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    screenSize->setAlignment(Qt::AlignCenter);
    screenSize->setStyleSheet("background-color:transparent; color:snow;");
    screenSize->setFont(doloman);
    QFontMetrics fontS(doloman);
    int sHeight = fontS.boundingRect(QString::number(size)+"\"").height();
    screenSize->setFixedHeight(sHeight);
    screenSize->setText(QString::number(size)+"\"");

    resolution = new QLabel();
    resolution->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    resolution->setAlignment(Qt::AlignCenter);
    resolution->setStyleSheet("background-color:transparent; color:snow;");
    resolution->setFont(doloman);
    QFontMetrics fontR(doloman);
    int rHeight = fontR.boundingRect(QString::number(pWidth)+" x"+QString::number(pHeight)).height();
    resolution->setFixedHeight(rHeight);
    resolution->setText(QString::number(pWidth)+"x"+QString::number(pHeight));

    orientation = new QLabel();
    orientation->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    orientation->setAlignment(Qt::AlignCenter);
    orientation->setStyleSheet("background-color:transparent; color:snow;");
    orientation->setFont(doloman);
    QFontMetrics fontO(doloman);
    int oHeight = fontO.boundingRect(orientationStr).height();
    orientation->setFixedHeight(oHeight);
    orientation->setText(orientationStr);

    imgLayout->addWidget(screenSize);
    imgLayout->addWidget(resolution);
    imgLayout->addWidget(orientation);

    pinkLine = new QLabel();
    pinkLine->setFixedHeight(2);
    pinkLine->setStyleSheet("background-color:hotPink");
    pinkLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    infoWidget = new QWidget();
    infoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    infoWidget->setStyleSheet("background-color:rgb(20,20,20)");
    infoLayout = new QVBoxLayout();
    infoLayout->setContentsMargins(20,0,20,20);
    infoLayout->setSpacing(10);

    doloman.setPixelSize(20);
    nameLbl = new QLabel();
    nameLbl->setText("<b>Название:</b> <font color=\"#D8BFD8\">"+name+"</>");
    nameLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    nameLbl->setFixedHeight(30);
    nameLbl->setFont(doloman);

    idLbl = new QLabel();
    idLbl->setText("<b>ID:</b> <font color=\"#D8BFD8\">"+screenId+"</>");
    idLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    idLbl->setFixedHeight(30);
    idLbl->setFont(doloman);

    ipLbl = new QLabel();
    ipLbl->setText("<b>IP адрес:</b> <font color=\"#D8BFD8\">"+ip+"</>");
    ipLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ipLbl->setFixedHeight(30);
    ipLbl->setFont(doloman);

    status = new QLabel();
    //status->setText("<b>Статус:</b> <font color=\"#D8BFD8\">"+ip+"</>");
    status->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    status->setFixedHeight(30);
    status->setFont(doloman);

    toolBar = new QWidget();
    toolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    toolBar->setFixedHeight(40);

    toolBarLayout = new QHBoxLayout();
    toolBarLayout->setContentsMargins(0,0,0,0);
    toolBarLayout->setSpacing(10);

    toolBar->setLayout(toolBarLayout);


    doloman.setPixelSize(16);
    scheduleBtn = new QPushButton();
    connect(scheduleBtn, &QPushButton::released,this,[this](){emit openScheduleClicked(screenName, screenId);});
    scheduleBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    scheduleBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                               "QPushButton:disabled{color:rgb(130,130,130);} "
                               "QPushButton:hover{color:white;} "
                               "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    scheduleBtn->setFont(doloman);
    scheduleBtn->setFlat(true);
    scheduleBtn->setText("Расписание");
    scheduleBtn->setFixedHeight(40);

    maintainBtn = new QPushButton();
    connect(maintainBtn, &QPushButton::released,this,&ScreenLabel::startSSH);
    maintainBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    maintainBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                               "QPushButton:disabled{color:rgb(130,130,130);} "
                               "QPushButton:hover{color:white;} "
                               "QPushButton:pressed {border: none; color:rgb(216, 191, 216);} "
                               "QToolTip { color: white; background-color: black; border: 0px;}");
    maintainBtn->setFont(doloman);
    maintainBtn->setFlat(true);
    maintainBtn->setText("Управление");
    maintainBtn->setFixedHeight(40);
    maintainBtn->setEnabled(false);

    deleteBtn = new QPushButton();
    connect(deleteBtn, &QPushButton::released,this,[this](){emit deleteClicked(screenId);});
    deleteBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    deleteBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                             "QPushButton:disabled{color:rgb(130,130,130);} "
                             "QPushButton:hover{color:white;} "
                             "QPushButton:pressed {border: none; color:rgb(216, 191, 216);} "
                             "QToolTip { color: white; background-color: black; border: 0px;}");
    deleteBtn->setFont(doloman);
    deleteBtn->setFlat(true);
    deleteBtn->setText("Удалить");
    deleteBtn->setFixedHeight(40);
    deleteBtn->setEnabled(false);

    logBtn = new QPushButton();
    //connect(logBtn, &QPushButton::released,this,[this](){emit openScheduleClicked(screenName, screenId);});
    logBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    logBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:hover{color:white;} "
                          "QPushButton:pressed {border: none; color:rgb(216, 191, 216);} "
                          "QToolTip { color: white; background-color: black; border: 0px;}");
    logBtn->setFont(doloman);
    logBtn->setFlat(true);
    logBtn->setText("Статистика");
    logBtn->setToolTip("Эта функция в разработке");
    logBtn->setFixedHeight(40);
    logBtn->setEnabled(false);

    toolBarLayout->addWidget(scheduleBtn);
    toolBarLayout->addWidget(maintainBtn);
    toolBarLayout->addWidget(logBtn);
    toolBarLayout->addWidget(deleteBtn);

    infoLayout->addWidget(pinkLine);
    infoLayout->addWidget(nameLbl);
    infoLayout->addWidget(idLbl);
    infoLayout->addWidget(ipLbl);
    infoLayout->addWidget(status);


    infoWidget->setLayout(infoLayout);

    mainLayout->addWidget(screenImg);
    mainLayout->addWidget(infoWidget);
    mainLayout->addWidget(toolBar);
}

void ScreenLabel::startSSH()
{
    QString sshCmd = "ssh linaro@";
    sshCmd += screenIp;
    system(sshCmd.toUtf8());
}

void ScreenLabel::setRole(bool role)
{
    maintainBtn->setEnabled(role);
    logBtn->setEnabled(role);
    deleteBtn->setEnabled(role);
    if(!role)
    {
        maintainBtn->setToolTip("У Вас недостаточно прав доступа");
        deleteBtn->setToolTip("У Вас недостаточно прав доступа");
        logBtn->setToolTip("У Вас недостаточно прав доступа");
    }
}

void ScreenLabel::setStatus(bool stat)
{
    if(stat)
    {
        status->setText("<b>Статус:</b> <font color=\"#98FB98\">В сети</>");
    }
    else
    {
        status->setText("<b>Статус:</b> <font color=\"#FA8072\">Не в сети</>");
    }
}

void ScreenLabel::paintEvent(QPaintEvent *pe)
{
    QStyleOption o;
    o.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &o, &p, this);
};
