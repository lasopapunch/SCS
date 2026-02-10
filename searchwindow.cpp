#include "searchwindow.h"
#include "ui_searchwindow.h"
#include <QFontDatabase>
#include <QDebug>
#include <QHeaderView>

SearchWindow::SearchWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SearchWindow)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(14);
    this->setStyleSheet("background-color:black;");
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    this->setFixedSize(QSize(850,600));
    this->setWindowTitle("Поиск экранов");

    layout = new QVBoxLayout();
    layout->setContentsMargins(4,0,4,4);
    layout->setSpacing(0);
    layout->setAlignment(Qt::AlignHCenter);

    topBar = new QWidget(this);
    topBar->setFixedHeight(40);
    topBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    topLayout = new QHBoxLayout();
    topLayout->setAlignment(Qt::AlignRight);
    topLayout->setContentsMargins(10,0,10,0);
    topLayout->setSpacing(10);
    topBar->setLayout(topLayout);

    title = new QLabel();
    title->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    title->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    title->setStyleSheet("color:white;");
    title->setFont(regular);
    title->setText("Поиск экранов");

    hideBtn = new QPushButton();
    hideBtn->setFixedWidth(35);
    hideBtn->setFlat(true);
    //ui->hideBtn->setStyleSheet("background-color:grey");
    hideBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    hideBtn->setIcon(QIcon(QPixmap(":/resources/img/minimize.png")));
    hideBtn->setIconSize(QSize(18,18));
    connect(hideBtn, SIGNAL(clicked()), SLOT(showMinimized()));

    closeBtn = new QPushButton();
    closeBtn->setFixedWidth(35);
    closeBtn->setFlat(true);
    //ui->closeBtn->setStyleSheet("background-color:red");
    closeBtn->setIcon(QIcon(QPixmap(":/resources/img/close.png")));
    closeBtn->setIconSize(QSize(17,17));
    closeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    connect(closeBtn, SIGNAL(clicked()), SLOT(close()));

    topLayout->addWidget(title);
    topLayout->addWidget(hideBtn);
    topLayout->addWidget(closeBtn);

    line = new QLabel(this);
    line->setFixedHeight(2);
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    line->setStyleSheet("background-color:hotpink;");

    regular.setPixelSize(18);

    btnWidget = new QWidget(this);
    btnWidget->setStyleSheet("background-color:rgb(20,20,20);");
    btnWidget->setFixedHeight(50);
    btnWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    btnLayout = new QHBoxLayout();
    btnLayout->setAlignment(Qt::AlignLeft);
    btnLayout->setContentsMargins(10,10,10,10);
    btnLayout->setSpacing(10);
    btnWidget->setLayout(btnLayout);

    searchBtn = new QPushButton();
    searchBtn->setFixedWidth(150);
    searchBtn->setFont(regular);
    searchBtn->setText(" Начать поиск");
    searchBtn->setFlat(true);
    searchBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);outline: none;} QPushButton:hover{color:white;}");
    searchBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    searchBtn->setIcon(QIcon(QPixmap(":/resources/img/search.png")));
    searchBtn->setIconSize(QSize(20,20));
    connect(searchBtn, &QPushButton::released, this, [this](){emit startSearch();});

    btnLayout->addWidget(searchBtn);

    screenTable = new QTableWidget();
    screenTable->horizontalHeader()->setFont(regular);
    screenTable->verticalHeader()->hide();
    screenTable->setFont(regular);
    screenTable->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    screenTable->setStyleSheet("border:none;");

    screenTable->setStyleSheet("QTableView{gridline-color:transparent; background-color:rgb(20,20,20); color:white; border:none;} "
                               "QHeaderView::section{background-color:rgba(255, 105, 180,150); border:none; color:black;}");

    screenTable->setColumnCount(6);
    screenTable->setColumnWidth(0,150);
    screenTable->setColumnWidth(1,200);
    screenTable->setColumnWidth(2,200);
    screenTable->setColumnWidth(3,130);
    screenTable->setColumnWidth(4,80);
    screenTable->setColumnWidth(5,80);
    QStringList tableLabels = {"IP адрес", "ID", "Название", "Разрешение", "Размер", ""};
    screenTable->setHorizontalHeaderLabels(tableLabels);

    layout->addWidget(topBar);
    layout->addWidget(line);
    layout->addWidget(btnWidget);
    layout->addWidget(screenTable);

    this->setLayout(layout);
}

void SearchWindow::setScreenList(QList<Screen> *screenList)
{
    if(!screenList->isEmpty())
    {
        screenTable->setRowCount(screenList->length());
        for(int i=0; i<screenList->length(); i++)
        {
            QTableWidgetItem* ptwi1 = new QTableWidgetItem(screenList->at(i).ip);
            QTableWidgetItem* ptwi2 = new QTableWidgetItem(screenList->at(i).id);
            QTableWidgetItem* ptwi3 = new QTableWidgetItem(screenList->at(i).name);
            QTableWidgetItem* ptwi4 = new QTableWidgetItem(QString::number(screenList->at(i).pWidth)+"x"+QString::number(screenList->at(i).pHeight));
            QTableWidgetItem* ptwi5 = new QTableWidgetItem(QString::number(screenList->at(i).size));
            ptwi1->setTextAlignment(Qt::AlignCenter);
            ptwi1->setFlags(ptwi1->flags() ^ Qt::ItemIsEditable ^ Qt::ItemIsSelectable);
            ptwi2->setTextAlignment(Qt::AlignCenter);
            ptwi2->setFlags(ptwi2->flags() ^ Qt::ItemIsEditable ^ Qt::ItemIsSelectable);
            ptwi3->setTextAlignment(Qt::AlignCenter);
            ptwi3->setFlags(ptwi3->flags() ^ Qt::ItemIsEditable ^ Qt::ItemIsSelectable);
            ptwi4->setTextAlignment(Qt::AlignCenter);
            ptwi4->setFlags(ptwi4->flags() ^ Qt::ItemIsEditable ^ Qt::ItemIsSelectable);
            ptwi5->setTextAlignment(Qt::AlignCenter);
            ptwi5->setFlags(ptwi5->flags() ^ Qt::ItemIsEditable ^ Qt::ItemIsSelectable);
            QPushButton *checked = new QPushButton();
            checked->setStyleSheet("background-color:transparent;");
            //checked->setAlignment(Qt::AlignCenter);
            checked->setFixedHeight(screenTable->rowHeight(i));
            checked->setFlat(true);
            if(screenList->at(i).isRegistered)
            {
                checked->setIcon(QIcon(QPixmap(":/resources/img/checked.png").scaledToHeight(checked->height()-10,Qt::SmoothTransformation)));
                checked->setEnabled(false);
            }
            else
            {
                checked->setIcon(QIcon(QPixmap(":/resources/img/add.png").scaledToHeight(checked->height()-10,Qt::SmoothTransformation)));
                connect(checked, &QPushButton::released, this, [this, screenList, i](){emit addScreenClicked(screenList->at(i).id,screenList->at(i).name,screenList->at(i).ip,screenList->at(i).size,
                                                                                                   screenList->at(i).pWidth,screenList->at(i).pHeight);});
            }
            if(i%2)
            {
                ptwi1->setBackground(QBrush(QColor(255, 105, 180, 35)));
                ptwi2->setBackground(QBrush(QColor(255, 105, 180, 35)));
                ptwi3->setBackground(QBrush(QColor(255, 105, 180, 35)));
                ptwi4->setBackground(QBrush(QColor(255, 105, 180, 35)));
                ptwi5->setBackground(QBrush(QColor(255, 105, 180, 35)));
                checked->setStyleSheet("background-color:rgba(255,105,180,35);");
            }
            screenTable->setItem(i, 0, ptwi1);
            screenTable->setItem(i, 1, ptwi2);
            screenTable->setItem(i, 2, ptwi3);
            screenTable->setItem(i, 3, ptwi4);
            screenTable->setItem(i, 4, ptwi5);
            screenTable->setCellWidget(i,5,checked);
        }
    }
}

SearchWindow::~SearchWindow()
{
    delete ui;
}
