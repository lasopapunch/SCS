#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QApplication>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QGuiApplication>
#include <QScreen>
#include <QWidget>
#include <QFontDatabase>
#include <QSizePolicy>
#include <QFileDialog>
#include <QSettings>
#include <QGraphicsOpacityEffect>
#include <statisticssb.h>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    //Загружаем шрифты
    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(30);
    this->setFont(regular);
    this->setStyleSheet("background-color:black; color:white;");

    ui->line->setFixedHeight(2);

    //Слой главного окна
    mainWidgetLayout = new QHBoxLayout();
    mainWidgetLayout->setContentsMargins(0,0,0,0);
    mainWidgetLayout->setSpacing(0);
    mainWidgetLayout->setAlignment(Qt::AlignLeft);
    ui->mainWidget->setLayout(mainWidgetLayout);

    //Верхняя панель
    ui->topBar->layout()->setAlignment(Qt::AlignRight);
    ui->topBar->layout()->setContentsMargins(0,0,10,0);
    ui->topBar->layout()->setSpacing(10);
    ui->topBar->setFixedHeight(40);
    ui->logoWidget->layout()->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    QPixmap logo(":/resources/img/SCSLogo.png");
    ui->logo->setFixedHeight(20);
    ui->logo->setPixmap(logo.scaledToHeight(20,Qt::SmoothTransformation));
    ui->logo->setAlignment(Qt::AlignCenter);
    regular.setPixelSize(20);
    ui->title->setFont(regular);

    //Кнопка свернуть
    ui->hideBtn->setFixedWidth(35);
    ui->hideBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ui->hideBtn->setIcon(QIcon(QPixmap(":/resources/img/minimize.png")));
    ui->hideBtn->setIconSize(QSize(18,18));
    ui->hideBtn->setStyleSheet("QPushButton {outline: none;}");
    connect(ui->hideBtn, SIGNAL(clicked()), SLOT(showMinimized()));

    //Кнопка закрыть
    ui->closeBtn->setFixedWidth(35);
    ui->closeBtn->setIcon(QIcon(QPixmap(":/resources/img/close.png")));
    ui->closeBtn->setIconSize(QSize(17,17));
    ui->closeBtn->setStyleSheet("QPushButton {outline: none;}");
    ui->closeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    connect(ui->closeBtn, SIGNAL(clicked()), SLOT(close()));

    //Боковая панель
    //ui->SideBar->setWindowOpacity(0);
    //op.setOpacity(0.00);
    //ui->SideBar->setGraphicsEffect(op);
    //ui->SideBar->setFixedWidth(0);

    ui->SideBar->layout()->setAlignment(Qt::AlignTop);
    ui->SideBar->layout()->setSpacing(10);
    ui->SideBar->setContentsMargins(20,0,20,0);
    ui->SideBar->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");
    ui->statisticsBtn->setStyleSheet("QPushButton {outline: none;}"
                                     "QPushButton:hover{font-weight: bold;}");
    ui->screensBtn->setStyleSheet("QPushButton {outline: none;}"
                                  "QPushButton:hover{font-weight: bold;}");
    ui->contentBtn->setStyleSheet("QPushButton {outline: none;}"
                                  "QPushButton:hover{font-weight: bold;}");
    ui->templatesBtn->setStyleSheet("QPushButton {outline: none;}"
                                    "QPushButton:hover{font-weight: bold;}");
    ui->mapBtn->setStyleSheet("QPushButton {outline: none;}"
                                 "QPushButton:hover{font-weight: bold;}");
    ui->settingsBtn->setStyleSheet("QPushButton {outline: none;}"
                                   "QPushButton:hover{font-weight: bold;}");
    ui->logoutBtn->setStyleSheet("QPushButton {outline: none;}"
                                   "QPushButton:hover{font-weight: bold;}");
    ui->statisticsBtn->setEnabled(false);
    ui->screensBtn->setEnabled(false);
    ui->contentBtn->setEnabled(false);
    ui->templatesBtn->setEnabled(false);
    ui->mapBtn->setEnabled(false);
    ui->settingsBtn->setEnabled(false);
    ui->logoutBtn->setEnabled(false);

    ui->line1->setFixedHeight(2);
    ui->line2->setFixedHeight(2);
    ui->line3->setFixedHeight(2);
    ui->line4->setFixedHeight(2);
    ui->line5->setFixedHeight(2);
    ui->line6->setFixedHeight(2);

    ui->SideBar->setGeometry(-300,0,300,2500);
    mainWidgetLayout->removeWidget(ui->SideBar);
    ui->SideBar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    QPoint startP = QPoint(-300,ui->SideBar->y());
    QPoint endP = QPoint(0,ui->SideBar->y());

    showSideBarAnim = new QPropertyAnimation(ui->SideBar, "pos");
    showSideBarAnim->setDuration(2000);
    showSideBarAnim->setEasingCurve(QEasingCurve::Type::OutQuart);
    showSideBarAnim->setStartValue(startP);
    showSideBarAnim->setEndValue(endP);
    connect(showSideBarAnim, &QPropertyAnimation::finished, this,&MainWindow::showSideBar);
    // //showSideBarAnim->start(QAbstractAnimation::DeleteWhenStopped);

    hideSideBarAnim = new QPropertyAnimation(ui->SideBar, "pos");
    hideSideBarAnim->setDuration(2000);
    hideSideBarAnim->setEasingCurve(QEasingCurve::Type::OutQuart);
    hideSideBarAnim->setStartValue(endP);
    hideSideBarAnim->setEndValue(startP);
    connect(hideSideBarAnim, &QPropertyAnimation::finished, this,&MainWindow::hideSideBar);
    //hideSideBarAnim->start();

    ui->mainWidget->setStyleSheet("background-color:rgb(30, 30, 30);");

    QSettings* set = new QSettings("settings.ini", QSettings::IniFormat);
    set->beginGroup("SERVER");
    settings.name = set->value("name").toString();
    settings.ip = set->value("ip").toString();
    settings.port = set->value("port").toString();
    set->endGroup();

    networkWorker = new Network(settings.ip, settings.port);

    //Окно поиска экранов в сети
    loginWidget = new LoginWidget();
    mainWidgetLayout->addWidget(loginWidget);
    //connect(loginWidget,&LoginWidget::loginClicked,this, &MainWindow::login);
    connect(loginWidget,&LoginWidget::settingsChanged,this, &MainWindow::acceptNewSettings);
    connect(loginWidget, &LoginWidget::loginClicked,networkWorker,&Network::validateLogin);
    loginWidget->show();

    searchWindow = new SearchWindow();

    videoWidget = new VideoWidget();
    videoWidget->hide();
    mainWidgetLayout->addWidget(videoWidget);
    connect(videoWidget, &VideoWidget::addFileClicked, this, &MainWindow::addFile);
    connect(videoWidget, &VideoWidget::deleteVideo, networkWorker, &Network::deleteVideo);


    screenWidget = new ScreenWidget();
    screenWidget->hide();
    mainWidgetLayout->addWidget(screenWidget);
    connect(screenWidget, &ScreenWidget::searchClicked, this, &MainWindow::showSearchScreenWindow);

    templateWidget = new TemplateWidget(networkWorker);
    mainWidgetLayout->addWidget(templateWidget);
    templateWidget->hide();

    settingsWidget = new SettingsWidget(settings.name, settings.ip, settings.port);
    mainWidgetLayout->addWidget(settingsWidget);
    connect(settingsWidget,&SettingsWidget::requestingUsers,networkWorker,&Network::requestUsers);
    connect(settingsWidget,&SettingsWidget::addUser,networkWorker,&Network::newLogin);
    connect(settingsWidget,&SettingsWidget::deleteUser,networkWorker,&Network::deleteUser);
    connect(settingsWidget,&SettingsWidget::changeUser,networkWorker,&Network::changeUser);
    connect(networkWorker,&Network::userListReady,settingsWidget,&SettingsWidget::setUserList);
    settingsWidget->hide();

    schedulerWidget = new SchedulerWidget(networkWorker);
    mainWidgetLayout->addWidget(schedulerWidget);
    connect(schedulerWidget, &SchedulerWidget::backClicked,this,&MainWindow::showScreenList);
    connect(schedulerWidget, &SchedulerWidget::saveScheduleClicked,networkWorker,&Network::sendSchedule);
    schedulerWidget->hide();

    mapWidget = new MapWidget();
    mainWidgetLayout->addWidget(mapWidget);
    mapWidget->hide();
    connect(this, &MainWindow::loadMap, mapWidget->mapView, &QWebEngineView::reload);


    //Обмен по сети
    connect(settingsWidget,&SettingsWidget::serverSettingsChanged,this,&MainWindow::acceptNewSettings);

    //Конектим нажатие кнопок и сетевой интерфейс
    connect(this, &MainWindow::requestVideoList, networkWorker, &Network::requestVideoList);

    //Конектим ответы от сетевого интерфейса и слоты главного окна
    //connect(networkWorker, &Network::videoListReadyForEdit, this, &MainWindow::showVideoList);
    connect(networkWorker,&Network::videoListReadyForEdit,videoWidget,&VideoWidget::setVideoList);
    connect(networkWorker, &Network::videoListReadyForTemplates, this, &MainWindow::showTemplates);
    connect(networkWorker, &Network::scheduleRecieved, this, &MainWindow::showScheduler);
    connect(networkWorker, &Network::screenListUpdated, this,&MainWindow::showScreenList);
    connect(networkWorker, &Network::validationResult, this, &MainWindow::login);


    //Конектим вкл./выкл. кнопок и начало и конец сетевых запросов
    connect(networkWorker, &Network::requestStatusChanged, videoWidget, &VideoWidget::setEnabled);
    connect(networkWorker, &Network::requestStatusChanged, screenWidget, &ScreenWidget::setEnabled);
    connect(networkWorker, &Network::requestStatusChanged, this,&MainWindow::setBtnsEnable);

    //Кооннектим изменения списка экранов и его перерисовку
    connect(networkWorker, &Network::screenListChanged, searchWindow, &SearchWindow::setScreenList);
    //connect(networkWorker, &Network::screenListOnlineChecked, searchWindow, &SearchWindow::setScreenList);

    //Подключаем нажатие кнопок и их слоты
    connect(ui->contentBtn, &QPushButton::released, this, &MainWindow::showVideoList);
    connect(ui->screensBtn, &QPushButton::released, networkWorker, &Network::requestScreenList);
    connect(ui->templatesBtn, &QPushButton::released, this,[this](){emit requestVideoList(2);});
    connect(ui->mapBtn, &QPushButton::released, this, &MainWindow::showMap);
    connect(ui->settingsBtn, &QPushButton::released, this,&MainWindow::showSettings);
    connect(ui->logoutBtn, &QPushButton::released, this,&MainWindow::logout);

    //Коннектим кнопки окна поиска экранов и сетевой интерфейс
    connect(searchWindow, &SearchWindow::startSearch, networkWorker, &Network::searchScreens);
    connect(searchWindow, &SearchWindow::addScreenClicked, networkWorker, &Network::insertScreen);

    connect(screenWidget, &ScreenWidget::updateClicked, networkWorker, &Network::requestScreenList);
    connect(screenWidget, &ScreenWidget::openSchedule, networkWorker,&Network::requestVideoList);
    connect(screenWidget->newScreenDlg, &NewScreenDialog::addScreen, networkWorker,&Network::insertScreen);
    connect(screenWidget, &ScreenWidget::deleteScreen, networkWorker, &Network::deleteScreen);

    connect(templateWidget, &TemplateWidget::saveTemplateClicked, networkWorker, &Network::sendTemplate);



}

void MainWindow::showVideoList()
{
    //Создаем и показываем список доступных видео
    screenWidget->hide();
    templateWidget->hide();
    schedulerWidget->hide();
    settingsWidget->hide();


    emit requestVideoList(0);
    videoWidget->show();

}

void MainWindow::showScreenList()
{
    if(screenWidget->isHidden())
    {
        //Создаем и показываем список экранов
        videoWidget->hide();
        templateWidget->hide();
        schedulerWidget->hide();
        settingsWidget->hide();
        mapWidget->hide();

        screenWidget->setScreenList(networkWorker->screenList, isAdmin);
        screenWidget->show();
        //scrollArea->setWidget(screenWidget);
    }
    else
    {
        screenWidget->setScreenList(networkWorker->screenList, isAdmin);
    }
}

void MainWindow::showScheduler(QString name, QString id, QJsonDocument schedule)
{
    screenWidget->hide();
    templateWidget->hide();
    videoWidget->hide();
    settingsWidget->hide();
    mapWidget->hide();

    schedulerWidget->setData(name, id, schedule);
    schedulerWidget->sideBar->filterList("");
    schedulerWidget->show();
    //scrollArea->setWidget(schedulerWidget);
}

void MainWindow::showTemplates()
{
    screenWidget->hide();
    videoWidget->hide();
    schedulerWidget->hide();
    settingsWidget->hide();
    mapWidget->hide();
    //TemplateWidget *templateWidget = new TemplateWidget(networkWorker, scrollArea->height()-50);
    networkWorker->requestTemplatesList(1);
    templateWidget->templateSideBar->filterList("");
    templateWidget->videoSideBar->filterList("");
    templateWidget->show();

    //scrollArea->setWidget(templateWidget);
}

void MainWindow::showMap()
{
    screenWidget->hide();
    templateWidget->hide();
    videoWidget->hide();
    schedulerWidget->hide();
    settingsWidget->hide();

    mapWidget->show();
    emit loadMap();
}

void MainWindow::showSettings()
{
    screenWidget->hide();
    templateWidget->hide();
    videoWidget->hide();
    schedulerWidget->hide();
    mapWidget->hide();

    settingsWidget->show();
}

void MainWindow::showSearchScreenWindow()
{
    //Показываем окно поиска экранов
    searchWindow->show();
    searchWindow->setScreenList(&networkWorker->screenList);
}


void MainWindow::addFile()
{
    //Окно выбора файла для загрузки на сервер
    QString fileName = QFileDialog::getOpenFileName(this,
                                            tr("Открыть видео"), "/", tr("Файлы видео (*.mp4 *.avi)"));
    if(fileName.isEmpty())
        return;
    Video *video = new Video;
    QStringList list = fileName.split("/");
    video->name = list.last();
    if((!networkWorker->videoList.isEmpty())&&(networkWorker->videoList.contains(*video)))
    {
        networkWorker->errorMessage(0,1);
        return;
    }
    networkWorker->uploadVideo(fileName);
}

void MainWindow::setBtnsEnable(bool en)
{
    //Деактивация кнопок боковой панели
    ui->statisticsBtn->setEnabled(en);
    ui->screensBtn->setEnabled(en);
    ui->contentBtn->setEnabled(en);
    ui->templatesBtn->setEnabled(en);
    ui->mapBtn->setEnabled(en);
    ui->settingsBtn->setEnabled(en);
    ui->logoutBtn->setEnabled(en);
}

void MainWindow::showSideBar()
{
    mainWidgetLayout->insertWidget(0,ui->SideBar);
    setBtnsEnable(true);
}

void MainWindow::hideSideBar()
{
    mainWidgetLayout->removeWidget(ui->SideBar);
    setBtnsEnable(false);
    loginWidget->show();
}

void MainWindow::login(int result, int role, QString id, int block)
{
    if(result == 0)
    {
        isAdmin = role;
        userBlock = block;
        userId = id;
        settingsWidget->setUserPrivelege(userId, isAdmin, userBlock);
        loginWidget->hide();
        showSideBarAnim->start();

    }
    else
    {
        switch (result) {
        case 1:
            loginWidget->attemptFailed = true;
            loginWidget->hint->setText("Неверный пароль");
            loginWidget->hint->show();
            break;
        case 2:
            loginWidget->attemptFailed = true;
            loginWidget->hint->setText("Пользователь не найден");
            loginWidget->hint->show();
            break;
        case 3:
            loginWidget->attemptFailed = true;
            loginWidget->hint->setText("Сервер не отвечает слишком долго");
            loginWidget->hint->show();
            break;
        case 4:
            loginWidget->attemptFailed = true;
            loginWidget->hint->setText("Ошибка сетевого соединения");
            loginWidget->hint->show();
            break;
        }
    }
}

void MainWindow::logout()
{
    screenWidget->hide();
    templateWidget->hide();
    videoWidget->hide();
    schedulerWidget->hide();
    settingsWidget->hide();
    mapWidget->hide();
    isAdmin = false;
    userBlock = true;
    userId = "";
    hideSideBarAnim->start();
    setBtnsEnable(false);
    loginWidget->login->clear();
    loginWidget->password->clear();
    //loginWidget->show();
}

void MainWindow::acceptNewSettings()
{
    QSettings* set = new QSettings("settings.ini", QSettings::IniFormat);
    set->beginGroup("SERVER");
    settings.name = set->value("name").toString();
    settings.ip = set->value("ip").toString();
    settings.port = set->value("port").toString();
    set->endGroup();
    networkWorker->Ip = settings.ip;
    networkWorker->Port = settings.port;
    loginWidget->setDialog->nameEdit->setText(settings.name);
    loginWidget->setDialog->ipEdit->setText(settings.ip);
    loginWidget->setDialog->portEdit->setText(settings.port);
    settingsWidget->nameEdit->setText(settings.name);
    settingsWidget->ipEdit->setText(settings.ip);
    settingsWidget->portEdit->setText(settings.port);
}

MainWindow::~MainWindow()
{
    delete ui;
}

