#include "templatesidebar.h"
#include <QFontDatabase>
#include <QMenu>

TemplateSideBar::TemplateSideBar(Network *net, QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    this->setFixedWidth(300);
    this->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(14);

    networker = net;

    //sideBar = new QWidget();
    //sideBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //sideBar->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");
    //sideBar->setGeometry(0, 0, 300, height);

    sideBarLayout = new QVBoxLayout();
    sideBarLayout->setAlignment(Qt::AlignTop);
    sideBarLayout->setSpacing(10);
    sideBarLayout->setContentsMargins(20,20,20,20);

    this->setLayout(sideBarLayout);

    searchLine = new QLineEdit();
    searchLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    searchLine->setFixedHeight(30);
    searchLine->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    searchLine->setPlaceholderText("Поиск");
    //connect(searchLine, &QLineEdit::textChanged, this, &SchedulerSideBar::filterList);
    sideBarLayout->addWidget(searchLine);

    templatesListWidget = new QWidget();
    templatesListWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    templatesListWidget->setStyleSheet("background-color:transparent;");

    templatesListLayout = new QVBoxLayout();
    templatesListLayout->setAlignment(Qt::AlignTop);
    templatesListLayout->setContentsMargins(0,10,0,10);

    templatesListWidget->setLayout(templatesListLayout);

    listWidget = new QListWidget(this);
    listWidget->setFont(regular);
    listWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    listWidget->setStyleSheet("QListWidget {background-color:transparent; gridline-color:transparent; color:white; border:none;}"
                              "QListWidget::item:hover {background-color:rgba(255, 105, 180, 50); border:none}"
                              "QListWidget::item:selected {background-color:rgba(255, 105, 180, 150); border:none}"
                              "QListWidget QMenu::item::selected{ color: rgb(255, 0, 0)}");
    connect(listWidget, &QListWidget::itemDoubleClicked, this, &TemplateSideBar::openTemplate);
    listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(listWidget, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(showContextMenu(QPoint)));
    // listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    // connect(listWidget, &QListWidget::customContextMenuRequested, [this](const QPoint& pos) {
    //     static QMenu* menu = nullptr;

    //     if (!menu) {
    //         menu = new QMenu();
    //         menu->addAction(new QAction("Открыть", this));
    //         menu->addAction(new QAction("Удалить", this));
    //     }
    //     menu->popup( mapToGlobal(pos) );
    // });

    //scrollArea = new QScrollArea(sideBar);
    //scrollArea->setStyleSheet("background-color:transparent");
    //scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //scrollArea->setWidgetResizable(true);
    //scrollArea->setFrameStyle(0);
    //scrollArea->setWidget(templatesListWidget);
    //scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //scrollArea->setStyleSheet("QScrollBar:vertical {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; width: 10px;}"
    //                          "QScrollBar::handle:vertical {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
    //                          "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {border: none; background: none;}"
    //                          "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {border: none;}"
    //                          "QScrollArea {background-color: transparent;}");
    sideBarLayout->addWidget(listWidget);

    //for(int i=0; i<networker->videoList.length(); i++)
    //{
        //VideoInfoSmall *video = new VideoInfoSmall(networker->videoList[i].id, networker->videoList[i].name, networker->videoList[i].length,
        //                                           networker->videoList[i].size, networker->videoList[i].resolution,
        //                                           QByteArray::fromBase64(networker->videoList[i].frame.toUtf8()));
        //videoListLayout->addWidget(video);
    //}
}

void TemplateSideBar::setList(QStringList ids, QStringList names, QList<QJsonDocument> datas)
{
    idList = ids;
    nameList = names;
    dataList = datas;
    listWidget->clear();
    listWidget->addItems(names);
}

void TemplateSideBar::openTemplate(QListWidgetItem *item)
{
    if(listWidget->currentItem())
    {
        int current = listWidget->currentRow();
        emit templateOpenClicked(idList.at(current), nameList.at(current), dataList.at(current));
    }
}

void TemplateSideBar::filterList(QString text)
{
    listWidget->clear();
    for(int i=0; i<nameList.length(); i++)
    {
        if(nameList.at(i).contains(text, Qt::CaseInsensitive))
        {
            listWidget->addItem(nameList[i]);
        }
    }
}

void TemplateSideBar::showContextMenu(const QPoint &pos)
{
    // Handle global position
    QPoint globalPos = listWidget->mapToGlobal(pos);

    // Create menu and insert some actions
    QMenu myMenu;
    myMenu.setStyleSheet("QMenu {background-color:black; color:rgb(216, 191, 216)} QMenu::item:selected {color:white;}");
    myMenu.addAction("Открыть", this, SLOT(openTemplate()));
    myMenu.addAction("Удалить",  this, SLOT(deleteItem()));

    // Show context menu at handling position
    myMenu.exec(globalPos);
}

void TemplateSideBar::keyPressEvent(QKeyEvent *event)
{
    if (event->key()==Qt::Key_Delete)
    {
        deleteItem();
    }
}

void TemplateSideBar::deleteItem()
{
    if(listWidget->currentItem())
    {
        int current = listWidget->currentRow();
        emit deleteTemplateClicked(idList.at(current));
        idList.removeAt(current);
        nameList.removeAt(current);
        dataList.removeAt(current);
        listWidget->clear();
        listWidget->addItems(nameList);
    }
}

void TemplateSideBar::paintEvent(QPaintEvent *pe)
{
    QStyleOption o;
    o.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &o, &p, this);
};
