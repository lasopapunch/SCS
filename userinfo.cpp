#include "userinfo.h"
#include <QFontDatabase>

UserInfo::UserInfo(bool isAdmin, QString currId, QString idIns, QString name, int role, int block, QWidget *parent)
    : QWidget{parent}
{
    userId = idIns;
    userId.replace(" ","");

    userName = name;
    userRole = role;
    userBlock = block;
    //Шрифт
    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont regular(family);
    regular.setPixelSize(16);

    //Стили и размер виджета
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    //this->setStyleSheet("background-color:white");
    this->setFixedHeight(40);

    // acceptionDial = new accDeletingV();
    // connect(acceptionDial, &QDialog::accepted, this, [this](){if(!id.isEmpty()&&id.length()==8)
    //         emit deleteVideoClicked(id);
    // });

    //mainWidget = new QWidget();
    //mainWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
    //mainWidget->setFixedHeight(40);

    mainLayout = new QVBoxLayout();
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(10,0,10,0);
    this->setLayout(mainLayout);


    infoWidget = new QWidget();
    infoWidget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    infoWidget->setFixedHeight(38);

    infoLayout = new QHBoxLayout();
    infoLayout->setSpacing(10);
    infoLayout->setContentsMargins(0,0,0,0);
    infoWidget->setLayout(infoLayout);

    nameLbl = new QLabel();
    nameLbl->setText("<b>Имя пользователя:</b> <font color=\"#D8BFD8\">" + name + "</>");
    nameLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nameLbl->setFont(regular);
    nameLbl->setStyleSheet("background-color:transparent; color:White");

    roleLbl = new QLabel();
    QString roleStr = "Пользователь";
    if(role)
    {
        roleStr = "Администратор";
    }
    roleLbl->setText("<b>Роль в системе:</b> <font color=\"#D8BFD8\">" + roleStr + "</>");
    roleLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    roleLbl->setFont(regular);
    roleLbl->setStyleSheet("background-color:transparent; color:White");

    btnWidget = new QWidget();
    btnWidget->setStyleSheet("background-color:transparent");
    btnWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //btnWidget->setFixedHeight(40);

    QFontMetrics font_m(regular);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setContentsMargins(0,0,0,0);
    btnLayout->setAlignment(Qt::AlignRight);

    btnWidget->setLayout(btnLayout);

    confBtn = new QPushButton();
    confBtn->setText("Настроить");
    confBtn->setFixedSize(QSize(font_m.boundingRect(confBtn->text()).width()+20,40));
    confBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    confBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                           "QPushButton:disabled{color:rgb(130,130,130);} "
                           "QPushButton:hover{color:white;} "
                           "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    confBtn->setFont(regular);
    confBtn->setFlat(true);
    connect(confBtn, &QPushButton::released, this, [this](){emit changeUserClicked(userId, userName, userRole, userBlock);});

    deleteBtn = new QPushButton();
    deleteBtn->setText("Удалить");
    deleteBtn->setFixedSize(QSize(font_m.boundingRect(deleteBtn->text()).width()+20,40));
    deleteBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    deleteBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:hover{color:white;} "
                          "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}"
                            "QToolTip { color: white; background-color: black; border: 0px;}");
    deleteBtn->setFont(regular);
    deleteBtn->setFlat(true);
    connect(deleteBtn, &QPushButton::released, this, [this](){emit deleteUserClicked(userId);});

    btnLayout->addWidget(confBtn);
    btnLayout->addWidget(deleteBtn);

    infoLayout->addWidget(nameLbl);
    infoLayout->addWidget(roleLbl);
    infoLayout->addWidget(btnWidget);

    bottomLine = new QLabel();
    bottomLine->setFixedHeight(2);
    bottomLine->setStyleSheet("background-color:hotPink");
    bottomLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    mainLayout->addWidget(infoWidget);
    mainLayout->addWidget(bottomLine);

    if(currId==userId)
        infoWidget->setStyleSheet("background-color:rgba(255, 105, 180,50);");
    if(!isAdmin)
    {
        if(currId!=userId)
        {
            this->setEnabled(false);
        }
        deleteBtn->setEnabled(false);
    }
    else
    {
        if((block)&&(currId!=userId))
        {
            this->setEnabled(false);
        }
        else if((block)&&(currId==userId))
        {
            deleteBtn->setEnabled(false);
            deleteBtn->setToolTip("Этот пользователь является владельцем системы. Его невозможно удалить");
        }
    }
}
