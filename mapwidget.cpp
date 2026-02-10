#include "mapwidget.h"
#include <QFontDatabase>
#include <QGuiApplication>
#include <QScreen>

MapWidget::MapWidget(QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    int screenWidth = QGuiApplication::primaryScreen()->geometry().width();

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    windowLayout = new QVBoxLayout();
    windowLayout->setContentsMargins(20,10,20,20);
    windowLayout->setSpacing(10);
    windowLayout->setAlignment(Qt::AlignTop);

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

    changeBtn = new QPushButton();
    changeBtn->setText("Изменить");
    changeBtn->setFixedSize(QSize(font_m.boundingRect(changeBtn->text()).width()+20,40));
    changeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    changeBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                             "QPushButton:disabled{color:rgb(130,130,130);} "
                             "QPushButton:hover{color:white;} "
                             "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    changeBtn->setFont(doloman);
    changeBtn->setFlat(true);
    connect(changeBtn, &QPushButton::released,this,&MapWidget::changeClicked);

    saveBtn = new QPushButton(toolBar);
    saveBtn->setText("Сохранить");
    saveBtn->setFixedSize(QSize(font_m.boundingRect(saveBtn->text()).width()+20,40));
    saveBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    saveBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:hover{color:white;} "
                          "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}"
                          "QToolTip { color: white; background-color: black; border: 0px;}");
    saveBtn->setFont(doloman);
    saveBtn->setFlat(true);
    saveBtn->setEnabled(false);
    saveBtn->hide();

    // updateBtn = new QPushButton(toolBar);
    // updateBtn->setText("Обновить");
    // updateBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);outline: none;} "
    //                          "QPushButton:disabled{color:rgb(130,130,130);} "
    //                          "QPushButton:hover{color:white;} "
    //                          "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    // updateBtn->setFixedSize(QSize(font_m.boundingRect(updateBtn->text()).width()+20,40));
    // updateBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    // updateBtn->setFont(doloman);
    // updateBtn->setFlat(true);
    // connect(updateBtn, &QPushButton::released,this,[this](){emit updateClicked();});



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
    connect(closeBtn, &QPushButton::released,this,&MapWidget::hide);

    cancelBtn = new QPushButton();
    cancelBtn->setText("Отменить");
    cancelBtn->setFixedSize(QSize(font_m.boundingRect(cancelBtn->text()).width()+20,40));
    cancelBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    cancelBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                            "QPushButton:disabled{color:rgb(130,130,130);} "
                            "QPushButton:hover{color:white;} "
                            "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    cancelBtn->setFont(doloman);
    cancelBtn->setFlat(true);
    connect(cancelBtn, &QPushButton::released,this,&MapWidget::cancelClicked);

    closeLayout->addWidget(closeBtn);
    closeLayout->addWidget(cancelBtn);
    cancelBtn->hide();

    toolBarLayout->addWidget(changeBtn);
    toolBarLayout->addWidget(saveBtn);
    //toolBarLayout->addWidget(updateBtn);
    toolBarLayout->addWidget(closeWidget);

    line = new QLabel(this);
    line->setFixedHeight(2);
    line->setStyleSheet("background-color:hotPink");
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    mainWidget = new QWidget();
    mainWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    mainLayout = new QHBoxLayout();
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);
    mainWidget->setLayout(mainLayout);

    mapView = new CustomWebEngineView();
    mapView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mapView->setStyleSheet("background-color:transparent;");
    mapView->setUrl(QUrl("http://192.168.3.252/main_convertible.html"));
    mapView->setAcceptDrops(true);

    sideBar = new MapSideBar(mainWidget);
    sideBar->setGeometry(mainWidget->width(),0,200,2500);

    sideBar->show();

    mainLayout->addWidget(mapView);
    //mainLayout->addWidget(sideBar);

    placeHolder = new QLabel();
    placeHolder->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    placeHolder->setStyleSheet("background-color:transparent;");
    placeHolder->setFixedWidth(200);

    mainLayout->addWidget(placeHolder);
    placeHolder->hide();

    QPoint startP = QPoint(screenWidth-340,0);
    QPoint endP = QPoint(screenWidth-340-sideBar->width(),0);

    showSideBarAnim = new QPropertyAnimation(sideBar, "pos");
    showSideBarAnim->setDuration(2000);
    showSideBarAnim->setEasingCurve(QEasingCurve::Type::OutQuart);
    showSideBarAnim->setStartValue(startP);
    showSideBarAnim->setEndValue(endP);
    connect(showSideBarAnim, &QPropertyAnimation::finished, this,&MapWidget::showSideBar);
    //showSideBarAnim->start(QAbstractAnimation::DeleteWhenStopped);

    hideSideBarAnim = new QPropertyAnimation(sideBar, "pos");
    hideSideBarAnim->setDuration(2000);
    hideSideBarAnim->setEasingCurve(QEasingCurve::Type::OutQuart);
    hideSideBarAnim->setStartValue(endP);
    hideSideBarAnim->setEndValue(startP);
    connect(hideSideBarAnim, &QPropertyAnimation::finished, this,&MapWidget::hideSideBar);

    windowLayout->addWidget(toolBar);
    windowLayout->addWidget(line);
    windowLayout->addWidget(mainWidget);

}

void MapWidget::changeClicked()
{
    closeBtn->hide();
    changeBtn->hide();
    cancelBtn->show();
    placeHolder->show();
    saveBtn->show();
    showSideBarAnim->start();
}

void MapWidget::cancelClicked()
{
    cancelBtn->hide();
    saveBtn->hide();
    changeBtn->show();
    closeBtn->show();
    hideSideBarAnim->start();
}

void MapWidget::showSideBar()
{
    mainLayout->removeWidget(placeHolder);
    placeHolder->hide();
    mainLayout->insertWidget(1,sideBar);
    //mapView->reload();
}

void MapWidget::hideSideBar()
{
    mainLayout->removeWidget(sideBar);
    mainLayout->insertWidget(1,placeHolder);
    placeHolder->hide();
    //mapView->reload();
}

