#include "screenwidget.h"
#include <QFontDatabase>
#include <acceptionscreendelete.h>

ScreenWidget::ScreenWidget(QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    windowLayout = new QVBoxLayout();
    windowLayout->setContentsMargins(20,10,20,20);
    windowLayout->setSpacing(10);

    this->setLayout(windowLayout);

    toolBar = new QWidget(this);
    toolBar->setFixedHeight(50);
    toolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    toolBarLayout = new QHBoxLayout();
    toolBarLayout->setAlignment(Qt::AlignLeft);
    toolBarLayout->setContentsMargins(0,0,0,0);
    toolBarLayout->setSpacing(0);
    toolBar->setLayout(toolBarLayout);

    QFontMetrics font_m(doloman);

    searchBtn = new QPushButton(toolBar);
    searchBtn->setText("Поиск экранов");
    searchBtn->setFixedSize(QSize(font_m.boundingRect(searchBtn->text()).width()+20,40));
    searchBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    searchBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                             "QPushButton:disabled{color:rgb(130,130,130);} "
                             "QPushButton:hover{color:white;} "
                             "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    searchBtn->setFont(doloman);
    searchBtn->setFlat(true);
    connect(searchBtn, &QPushButton::released,this,[this](){emit searchClicked();});

    addBtn = new QPushButton(toolBar);
    addBtn->setText("Добавить экран");
    addBtn->setFixedSize(QSize(font_m.boundingRect(addBtn->text()).width()+20,40));
    addBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    addBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:hover{color:white;} "
                          "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}"
                          "QToolTip { color: white; background-color: black; border: 0px;}");
    addBtn->setFont(doloman);
    addBtn->setFlat(true);
    addBtn->setEnabled(false);

    updateBtn = new QPushButton(toolBar);
    updateBtn->setText("Обновить");
    updateBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);outline: none;} "
                             "QPushButton:disabled{color:rgb(130,130,130);} "
                             "QPushButton:hover{color:white;} "
                             "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    updateBtn->setFixedSize(QSize(font_m.boundingRect(updateBtn->text()).width()+20,40));
    updateBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    updateBtn->setFont(doloman);
    updateBtn->setFlat(true);
    connect(updateBtn, &QPushButton::released,this,[this](){emit updateClicked();});



    closeWidget = new QWidget();
    closeWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    closeWidget->setFixedHeight(40);

    QHBoxLayout *closeLayout = new QHBoxLayout();
    closeLayout->setContentsMargins(0,0,0,0);
    closeLayout->setAlignment(Qt::AlignRight);

    closeWidget->setLayout(closeLayout);

    closeBtn = new QPushButton();
    closeBtn->setText("Закрыть");
    closeBtn->setFixedSize(QSize(font_m.boundingRect(closeBtn->text()).width()+20,40));
    closeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    closeBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                            "QPushButton:disabled{color:rgb(130,130,130);} "
                            "QPushButton:hover{color:white;} "
                            "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    closeBtn->setFont(doloman);
    closeBtn->setFlat(true);
    connect(closeBtn, &QPushButton::released,this,&ScreenWidget::hide);
    closeLayout->addWidget(closeBtn);

    toolBarLayout->addWidget(searchBtn);
    toolBarLayout->addWidget(addBtn);
    toolBarLayout->addWidget(updateBtn);
    toolBarLayout->addWidget(closeWidget);

    line = new QLabel(this);
    line->setFixedHeight(2);
    line->setStyleSheet("background-color:hotPink");
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    screens = new QWidget(this);
    screenLayout = new QGridLayout();
    screenLayout->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    screenLayout->setContentsMargins(0,20,0,20);
    screenLayout->setSpacing(30);
    screens->setLayout(screenLayout);
    //screens->setStyleSheet("background-color:white");

    scrollArea = new QScrollArea(this);
    scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameStyle(0);
    scrollArea->setStyleSheet("QScrollBar:horizontal {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; height: 10px;}"
                              "QScrollBar::handle:horizontal {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {border: none; background: none;}"
                              "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {border: none;}");
    scrollArea->setWidget(screens);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    windowLayout->addWidget(toolBar);
    windowLayout->addWidget(line);
    windowLayout->addWidget(scrollArea);

    newScreenDlg = new NewScreenDialog();
    connect(addBtn, &QPushButton::released,newScreenDlg,&NewScreenDialog::show);

    updateTimer = new QTimer();
    updateTimer->setInterval(120000);
    connect(updateTimer,&QTimer::timeout,this,&ScreenWidget::update);
    updateTimer->start();
}

void ScreenWidget::update()
{
    if(!this->isHidden())
        emit updateClicked();
}

void ScreenWidget::setScreenList(QList<Screen> screenList, bool role)
{
    addBtn->setEnabled(role);
    if(!role)
        addBtn->setToolTip("У Вас недостаточно прав доступа");
    ScreenLabel *child;
    QObjectList children = screens->children();
    foreach (QObject *childWidget, children)
    {
        child = dynamic_cast<ScreenLabel*>(childWidget);
        if (child)
        {
            childWidget->deleteLater();
        }
    }
    if(!screenList.isEmpty())
    {
        int length = screenList.length();
        for(int i=0; i<length; i++)
        {
            ScreenLabel *screen = new ScreenLabel(screenList[i].name, screenList[i].id, screenList[i].ip, screenList[i].pWidth, screenList[i].pHeight,screenList[i].size, this);
            connect(screen,&ScreenLabel::openScheduleClicked, [this](QString name, QString id){emit openSchedule(1, name, id);});
            connect(screen,&ScreenLabel::deleteClicked, this, &ScreenWidget::deletingScreen);
            screen->setStatus(screenList[i].status);
            screen->setRole(role);
            screenLayout->addWidget(screen, i/4, i%4);
        }
        if(length%4>0)
        {
            for(int j=0; j<4-length%4; j++)
            {
                QWidget *dummy = new QWidget();
                dummy->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                screenLayout->addWidget(dummy, length/4, length%4+j);
            }
        }
    }
}

void ScreenWidget::deletingScreen(QString id)
{
    AcceptionScreenDelete *dialog = new AcceptionScreenDelete(id);
    connect(dialog, &AcceptionScreenDelete::deleteScreen, this, [this, dialog](QString id){dialog->deleteLater();emit deleteScreen(id);});
    dialog->show();
}

void ScreenWidget::disable()
{
    this->setEnabled(false);
}
