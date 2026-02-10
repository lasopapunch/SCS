#include "templateslist.h"
#include <QFontDatabase>

TemplatesList::TemplatesList(QWidget *parent)
    : QWidget{parent}
{
    this->setStyleSheet("background-color:black;");
    this->setWindowFlag(Qt::FramelessWindowHint);
    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(14);
    this->setStyleSheet("background-color:black;");
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    this->setFixedSize(QSize(450,600));
    this->setWindowTitle("Шаблоны");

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
    title->setText("Шаблоны");

    //hideBtn = new QPushButton();
    //hideBtn->setFixedWidth(35);
    //hideBtn->setFlat(true);
    //ui->hideBtn->setStyleSheet("background-color:grey");
    //hideBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    //hideBtn->setIcon(QIcon(QPixmap(":/resources/img/minimize.png")));
    //hideBtn->setIconSize(QSize(22,22));
    //connect(hideBtn, SIGNAL(clicked()), SLOT(showMinimized()));

    //closeBtn = new QPushButton();
    //closeBtn->setFixedWidth(35);
    //closeBtn->setFlat(true);
    //ui->closeBtn->setStyleSheet("background-color:red");
    //closeBtn->setIcon(QIcon(QPixmap(":/resources/img/close.png")));
    //closeBtn->setIconSize(QSize(20,20));
    //closeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    //connect(closeBtn, SIGNAL(clicked()), SLOT(close()));

    topLayout->addWidget(title);
    //topLayout->addWidget(hideBtn);
    //topLayout->addWidget(closeBtn);

    line = new QLabel(this);
    line->setFixedHeight(2);
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    line->setStyleSheet("background-color:hotpink;");

    regular.setPixelSize(18);
    QFontMetrics font_m(regular);

    btnWidget = new QWidget(this);
    btnWidget->setStyleSheet("background-color:rgb(20,20,20);");
    btnWidget->setFixedHeight(50);
    btnWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    btnLayout = new QHBoxLayout();
    btnLayout->setAlignment(Qt::AlignRight);
    btnLayout->setContentsMargins(10,10,10,10);
    btnLayout->setSpacing(10);
    btnWidget->setLayout(btnLayout);

    acceptBtn = new QPushButton();
    acceptBtn->setText("Открыть");
    acceptBtn->setFixedWidth(font_m.boundingRect(acceptBtn->text()).width()+20);
    acceptBtn->setFont(regular);
    acceptBtn->setFlat(true);
    acceptBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);} QPushButton:hover{color:white;}");
    acceptBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    connect(acceptBtn, &QPushButton::released, this, &TemplatesList::openTemplate);

    cancelBtn = new QPushButton();
    cancelBtn->setText("Отмена");
    cancelBtn->setFixedWidth(font_m.boundingRect(acceptBtn->text()).width()+20);
    cancelBtn->setFont(regular);
    cancelBtn->setFlat(true);
    cancelBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);outline: none;} QPushButton:hover{color:white;}");
    cancelBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    connect(cancelBtn, &QPushButton::released, this, &TemplatesList::close);

    btnLayout->addWidget(acceptBtn);
    btnLayout->addWidget(cancelBtn);

    listWidget = new QListWidget(this);
    listWidget->setFont(regular);
    listWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    listWidget->setStyleSheet("QListWidget {background-color:transparent; outline: none; gridline-color:transparent; color:white; border:none;}"
                              "QListWidget::item:hover {outline: none; background-color:rgba(255, 105, 180, 50); border:none}"
                              "QListWidget::item:selected {outline: none; background-color:rgba(255, 105, 180, 150); border:none}");
    connect(listWidget, &QListWidget::itemDoubleClicked, this, &TemplatesList::openTemplate);

    //QStringList tableLabels = {"IP адрес", "ID", "Название", "Разрешение", "Размер", ""};

    layout->addWidget(topBar);
    layout->addWidget(line);
    layout->addWidget(listWidget);
    layout->addWidget(btnWidget);

    this->setLayout(layout);
}

void TemplatesList::setList(QStringList ids, QStringList names, QList<QJsonDocument> datas)
{
    idList = ids;
    nameList = names;
    dataList = datas;
    listWidget->clear();
    listWidget->addItems(names);
}

void TemplatesList::openTemplate()
{
    if(listWidget->currentItem())
    {
        int current = listWidget->currentRow();
        emit templateOpenClicked(dataList.at(current));
        this->close();
    }
}
