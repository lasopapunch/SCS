#include "settingswidget.h"
#include <QFontDatabase>
#include <QRegularExpressionValidator>
#include <QSettings>

SettingsWidget::SettingsWidget(QString name, QString ip, QString port, QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    newUserDialog = new NewUserDialog();
    connect(newUserDialog, &NewUserDialog::addUser, this, [this](QString name, QString pass, int role){newUserDialog->nameEdit->clear(); newUserDialog->passEdit->clear();
                                                                                                        newUserDialog->doublePassEdit->clear(); newUserDialog->roleBox->setCurrentIndex(0);
                                                                                                        emit addUser(name, pass, role);});

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    windowLayout = new QVBoxLayout();
    windowLayout->setContentsMargins(20,10,20,20);
    windowLayout->setAlignment(Qt::AlignTop);
    windowLayout->setSpacing(10);

    this->setLayout(windowLayout);

    toolBar = new QWidget();
    toolBar->setFixedHeight(50);
    toolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    toolBarLayout = new QHBoxLayout();
    toolBarLayout->setAlignment(Qt::AlignLeft);
    toolBarLayout->setContentsMargins(0,0,0,0);
    toolBarLayout->setSpacing(10);
    toolBar->setLayout(toolBarLayout);

    QFontMetrics font_m(doloman);

    serverBtn = new QPushButton();
    serverBtn->setText("Сервер");
    serverBtn->setFixedSize(QSize(font_m.boundingRect(serverBtn->text()).width()+20,40));
    serverBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    serverBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                             "QPushButton:disabled{color:rgb(130,130,130);} "
                             "QPushButton:disabled{color:rgb(130,130,130);}"
                             "QPushButton:hover{color:white;} "
                             "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    serverBtn->setFont(doloman);
    serverBtn->setFlat(true);
    connect(serverBtn, &QPushButton::released,this,[this](){toolBar->hide(); serverToolBar->show(); serverScrollArea->show();});

    usersBtn = new QPushButton();
    usersBtn->setText("Пользователи");
    usersBtn->setFixedSize(QSize(font_m.boundingRect(usersBtn->text()).width()+20,40));
    usersBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    usersBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                            "QPushButton:disabled{color:rgb(130,130,130);} "
                            "QPushButton:disabled{color:rgb(130,130,130);} "
                            "QPushButton:hover{color:white;} "
                            "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    usersBtn->setFont(doloman);
    usersBtn->setFlat(true);
    connect(usersBtn, &QPushButton::released,this,[this](){emit requestingUsers();});

    // acceptServerBtn = new QPushButton();
    // acceptServerBtn->setText("Сохранить");
    // acceptServerBtn->setFixedSize(QSize(font_m.boundingRect(saveBtn->text()).width()+20,40));
    // acceptServerBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    // acceptServerBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    // acceptServerBtn->setFont(doloman);
    // acceptServerBtn->setFlat(true);
    // acceptServerBtn->setEnabled(false);
    //connect(saveBtn, &QPushButton::released, this,&TemplateWidget::sendTemplate);
    //connect(saveBtn, &QPushButton::released,this,[this](){emit saveClicked();});

    closeWidget = new QWidget();
    closeWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    closeWidget->setFixedHeight(40);

    QHBoxLayout *closeLayout = new QHBoxLayout();
    closeLayout->setContentsMargins(0,0,0,0);
    closeLayout->setAlignment(Qt::AlignRight);

    closeWidget->setLayout(closeLayout);
    //closeWidget->hide();

    closeBtn = new QPushButton();
    closeBtn->setText("Закрыть");
    closeBtn->setFixedSize(QSize(font_m.boundingRect(closeBtn->text()).width()+20,40));
    closeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    closeBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    closeBtn->setFont(doloman);
    closeBtn->setFlat(true);
    connect(closeBtn, &QPushButton::released,this,&SettingsWidget::hide);
    closeLayout->addWidget(closeBtn);

    toolBarLayout->addWidget(serverBtn);
    toolBarLayout->addWidget(usersBtn);
    //toolBarLayout->addWidget(saveBtn);
    toolBarLayout->addWidget(closeWidget);
    windowLayout->addWidget(toolBar);

    //Насторойки сервера
    serverToolBar = new QWidget();
    serverToolBar->setFixedHeight(50);
    serverToolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    serverToolBarLayout = new QHBoxLayout();
    serverToolBarLayout->setAlignment(Qt::AlignLeft);
    serverToolBarLayout->setContentsMargins(0,0,0,0);
    serverToolBarLayout->setSpacing(10);
    serverToolBar->setLayout(serverToolBarLayout);

    acceptServerBtn = new QPushButton();
    acceptServerBtn->setText("Применить");
    acceptServerBtn->setFixedSize(QSize(font_m.boundingRect(acceptServerBtn->text()).width()+20,40));
    acceptServerBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    acceptServerBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    acceptServerBtn->setFont(doloman);
    acceptServerBtn->setFlat(true);
    acceptServerBtn->setEnabled(false);
    connect(acceptServerBtn,&QPushButton::released,this,&SettingsWidget::serverSettingsSave);

    backServerWidget = new QWidget();
    backServerWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    backServerWidget->setFixedHeight(40);

    QHBoxLayout *backServerLayout = new QHBoxLayout();
    backServerLayout->setContentsMargins(0,0,0,0);
    backServerLayout->setAlignment(Qt::AlignRight);

    backServerWidget->setLayout(backServerLayout);

    backServerBtn = new QPushButton();
    backServerBtn->setText("Назад");
    backServerBtn->setFixedSize(QSize(font_m.boundingRect(closeBtn->text()).width()+20,40));
    backServerBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    backServerBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    backServerBtn->setFont(doloman);
    backServerBtn->setFlat(true);
    connect(backServerBtn, &QPushButton::released,this,[this](){serverToolBar->hide(); serverScrollArea->hide();
                                                                acceptServerBtn->setEnabled(false); toolBar->show();});
    backServerLayout->addWidget(backServerBtn);

    serverToolBarLayout->addWidget(acceptServerBtn);
    //toolBarLayout->addWidget(saveBtn);
    serverToolBarLayout->addWidget(backServerWidget);
    windowLayout->addWidget(serverToolBar);
    serverToolBar->hide();

    serverScrollArea = new QScrollArea();
    serverScrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    serverScrollArea->setWidgetResizable(true);
    serverScrollArea->setFrameStyle(0);
    serverScrollArea->setStyleSheet("QScrollBar:horizontal {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; height: 10px;}"
                              "QScrollBar::handle:horizontal {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {border: none; background: none;}"
                              "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {border: none;}"
                              "QScrollBar:vertical {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; width: 10px;}"
                              "QScrollBar::handle:vertical {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {border: none; background: none;}"
                              "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {border: none;}");

    serverWidget = new QWidget();
    serverWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    serverLayout = new QVBoxLayout();
    serverLayout->setContentsMargins(0,0,0,0);
    serverWidget->setLayout(serverLayout);

    nameWidget = new QWidget();
    nameWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    nameWidget->setFixedHeight(30);

    nameLayout = new QHBoxLayout();
    nameLayout->setContentsMargins(0,0,0,0);
    nameLayout->setAlignment(Qt::AlignLeft);
    nameWidget->setLayout(nameLayout);

    nameLabel = new QLabel();
    nameLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    nameLabel->setStyleSheet("background-color:transparent; color:white");
    nameLabel->setFont(doloman);
    nameLabel->setFixedWidth(180);
    nameLabel->setText("Название сервера");

    nameEdit = new QLineEdit();
    nameEdit->setFont(doloman);
    nameEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    nameEdit->setFixedWidth(500);
    nameEdit->setMaximumWidth(50);
    nameEdit->setText(name);

    nameLayout->addWidget(nameLabel);
    nameLayout->addWidget(nameEdit);

    ipWidget = new QWidget();
    ipWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ipWidget->setFixedHeight(30);

    ipLayout = new QHBoxLayout();
    ipLayout->setContentsMargins(0,0,0,0);
    ipLayout->setAlignment(Qt::AlignLeft);
    ipWidget->setLayout(ipLayout);

    ipLabel = new QLabel();
    ipLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ipLabel->setStyleSheet("background-color:transparent; color:white");
    ipLabel->setFont(doloman);
    ipLabel->setFixedWidth(180);
    ipLabel->setText("Адрес сервера");

    ipEdit = new QLineEdit();
    ipEdit->setFont(doloman);
    ipEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    ipEdit->setFixedWidth(150);
    ipEdit->setText(ip);


    QString ipRange = "(([ 0]+)|([ 0]*[0-9] *)|([0-9][0-9] )|([ 0][0-9][0-9])|(1[0-9][0-9])|([2][0-4][0-9])|(25[0-5]))";
    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    QRegularExpression ipRegex ("^" + ipRange
                               + "\\." + ipRange
                               + "\\." + ipRange
                               + "\\." + ipRange + "$");
    QRegularExpressionValidator *ipValidator = new QRegularExpressionValidator(ipRegex, this);
    ipEdit->setValidator(ipValidator);
    ipEdit->setInputMask("000.000.000.000");
    //ipEdit->setCursorPosition(0);

    ipLayout->addWidget(ipLabel);
    ipLayout->addWidget(ipEdit);

    portWidget = new QWidget();
    portWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    portWidget->setFixedHeight(30);

    portLayout = new QHBoxLayout();
    portLayout->setContentsMargins(0,0,0,0);
    portLayout->setAlignment(Qt::AlignLeft);
    portWidget->setLayout(portLayout);

    portLabel = new QLabel();
    portLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    portLabel->setStyleSheet("background-color:transparent; color:white");
    portLabel->setFont(doloman);
    portLabel->setFixedWidth(180);
    portLabel->setText("Порт");

    portEdit = new QLineEdit();
    portEdit->setFont(doloman);
    portEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    portEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    portEdit->setFixedWidth(60);
    portEdit->setAlignment(Qt::AlignLeft);
    //portEdit->setText("80");
    portEdit->setText(port);



    QString portRange = "([0-65535])";
    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    QRegularExpression portRegex ("^" + portRange + "$");
    QRegularExpressionValidator *portValidator = new QRegularExpressionValidator(portRegex, this);
    portEdit->setValidator(portValidator);
    portEdit->setInputMask("00000");
    //portEdit->setCursorPosition(0);

    portLayout->addWidget(portLabel);
    portLayout->addWidget(portEdit);
    serverLayout->addWidget(portWidget);
    serverLayout->addWidget(ipWidget);
    serverLayout->addWidget(nameWidget);

    serverLayout->setAlignment(Qt::AlignTop);
    serverLayout->setContentsMargins(20,10,10,20);
    serverLayout->setSpacing(20);
    serverLayout->setDirection(QBoxLayout::BottomToTop);

    serverScrollArea->setWidget(serverWidget);
    serverScrollArea->hide();

    //настройки пользователя

    userToolBar = new QWidget();
    userToolBar->setFixedHeight(50);
    userToolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    userToolBarLayout = new QHBoxLayout();
    userToolBarLayout->setAlignment(Qt::AlignLeft);
    userToolBarLayout->setContentsMargins(0,0,0,0);
    userToolBarLayout->setSpacing(10);
    userToolBar->setLayout(userToolBarLayout);

    addUserBtn = new QPushButton();
    addUserBtn->setText("Добавить пользователя");
    addUserBtn->setFixedSize(QSize(font_m.boundingRect(addUserBtn->text()).width()+20,40));
    addUserBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    addUserBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                              "QPushButton:disabled{color:rgb(130,130,130);} "
                              "QPushButton:disabled{color:rgb(130,130,130);} "
                              "QPushButton:hover{color:white;} "
                              "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}"
                              "QToolTip { color: white; background-color: black; border: 0px;}");
    addUserBtn->setFont(doloman);
    addUserBtn->setFlat(true);
    addUserBtn->setEnabled(false);
    connect(addUserBtn, &QPushButton::released, newUserDialog, &NewUserDialog::show);

    // acceptUserBtn = new QPushButton();
    // acceptUserBtn->setText("Применить");
    // acceptUserBtn->setFixedSize(QSize(font_m.boundingRect(acceptUserBtn->text()).width()+20,40));
    // acceptUserBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    // acceptUserBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    // acceptUserBtn->setFont(doloman);
    // acceptUserBtn->setFlat(true);
    // acceptUserBtn->setEnabled(false);

    backUserWidget = new QWidget();
    backUserWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    backUserWidget->setFixedHeight(40);

    QHBoxLayout *backUserLayout = new QHBoxLayout();
    backUserLayout->setContentsMargins(0,0,0,0);
    backUserLayout->setAlignment(Qt::AlignRight);

    backUserWidget->setLayout(backUserLayout);

    backUserBtn = new QPushButton();
    backUserBtn->setText("Назад");
    backUserBtn->setFixedSize(QSize(font_m.boundingRect(closeBtn->text()).width()+20,40));
    backUserBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    backUserBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                               "QPushButton:disabled{color:rgb(130,130,130);} "
                               "QPushButton:hover{color:white;} "
                               "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    backUserBtn->setFont(doloman);
    backUserBtn->setFlat(true);
    connect(backUserBtn, &QPushButton::released,this,[this](){userToolBar->hide(); userScrollArea->hide(); toolBar->show();});
    backUserLayout->addWidget(backUserBtn);

    // userToolBarLayout->addWidget(acceptUserBtn);
    userToolBarLayout->addWidget(addUserBtn);
    userToolBarLayout->addWidget(backUserWidget);
    windowLayout->addWidget(userToolBar);
    userToolBar->hide();

    userScrollArea = new QScrollArea();
    userScrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    userScrollArea->setWidgetResizable(true);
    userScrollArea->setFrameStyle(0);
    userScrollArea->setStyleSheet("QScrollBar:horizontal {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; height: 10px;}"
                                    "QScrollBar::handle:horizontal {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                                    "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {border: none; background: none;}"
                                    "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {border: none;}"
                                    "QScrollBar:vertical {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; width: 10px;}"
                                    "QScrollBar::handle:vertical {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                                    "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {border: none; background: none;}"
                                    "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {border: none;}");
    userWidget = new QWidget();
    userWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //userWidget->setStyleSheet("background-color:white");

    userLayout = new QVBoxLayout();
    userLayout->setContentsMargins(0,0,0,0);
    userLayout->setSpacing(0);
    userLayout->setAlignment(Qt::AlignTop);
    userWidget->setLayout(userLayout);

    userScrollArea->setWidget(userWidget);
    //userScrollArea->setStyleSheet("background-color:white");
    userScrollArea->hide();

    line = new QLabel();
    line->setFixedHeight(2);
    line->setStyleSheet("background-color:hotPink");
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    windowLayout->addWidget(line);

    windowLayout->addWidget(serverScrollArea);
    windowLayout->addWidget(userScrollArea);



    connect(portEdit,&QLineEdit::textChanged, this, &SettingsWidget::serverValidation);
    connect(ipEdit,&QLineEdit::textChanged, this, &SettingsWidget::serverValidation);
    connect(nameEdit,&QLineEdit::textChanged, this, &SettingsWidget::serverValidation);
}

void SettingsWidget::setUserPrivelege(QString id, bool role, bool block)
{
    isAdmin = role;
    userBlock = block;
    userId = id;
}



void SettingsWidget::setUserList(QList<User> users)
{
    userList = users;
    newUserDialog->setUserList(userList);
    if(isAdmin)
    {
        addUserBtn->setEnabled(true);
    }
    else
    {
        addUserBtn->setEnabled(false);
        addUserBtn->setToolTip("У Вас недостаточна прав доступа");
    }
    UserInfo *child;
    QObjectList children = userWidget->children();
    foreach (QObject *childWidget, children)
    {
        child = dynamic_cast<UserInfo*>(childWidget);
        if (child)
        {
            childWidget->deleteLater();
        }
    }
    for(int i=0; i<userList.length(); i++)
    {
        UserInfo *user = new UserInfo(isAdmin, userId, userList[i].id, userList[i].name, userList[i].role, userList[i].block);
        userLayout->addWidget(user);
        connect(user, &UserInfo::deleteUserClicked,this, &SettingsWidget::deletingUser);
        connect(user, &UserInfo::changeUserClicked,this, &SettingsWidget::changingUser);
    }
    toolBar->hide();
    userToolBar->show();
    userScrollArea->show();
    //VideoInfo *addVideo = new VideoInfo();
    //connect(addVideo, &VideoInfo::addVideoClicked, this,[this](){emit addFileClicked();});
    //windowLayout->addWidget(addVideo, networker->videoList.length()/2, networker->videoList.length()%2);
}

void SettingsWidget::deletingUser(QString id)
{
    acceptionUserDelete *dialog = new acceptionUserDelete(id);
    connect(dialog, &acceptionUserDelete::deleteUser, this, [this, dialog](QString id){dialog->deleteLater();emit deleteUser(id);});
    dialog->show();
}

void SettingsWidget::changingUser(QString id, QString name, int role, int block)
{
    ChangeUserDialog *dialog = new ChangeUserDialog(id, name, userList);
    dialog->setUserSets(name, role, block);
    //connect(dialog, &acceptionUserDelete::changeUser, this, [this, dialog](QString id){dialog->deleteLater();emit deleteUser(id);});
    connect(dialog, &ChangeUserDialog::changeUser, this, [this, dialog](QString id, QString name, QString pass, int role){dialog->deleteLater(); emit changeUser(id, name, pass, role);});
    dialog->show();
}

void SettingsWidget::serverValidation()
{
    acceptServerBtn->setEnabled(true);
    if(serverInvalid)
    {
        serverInvalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        portEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    }
}

void SettingsWidget::serverSettingsSave()
{
    if(nameEdit->text().isEmpty())
    {
        serverInvalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(ipEdit->text().isEmpty())
    {
        serverInvalid = true;
        ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(portEdit->text().isEmpty())
    {
        serverInvalid = true;
        portEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else
    {
        QSettings set("settings.ini", QSettings::IniFormat);
        set.beginGroup("SERVER");
        set.setValue("name", nameEdit->text());
        set.setValue("ip", ipEdit->text());
        set.setValue("port", portEdit->text());
        set.endGroup();
        set.sync();
        emit serverSettingsChanged();
        //emit serverSettingsAccepted(nameEdit->text(), ipEdit->text(), portEdit->text());
        serverToolBar->hide();
        serverScrollArea->hide();
        toolBar->show();
        acceptServerBtn->setEnabled(false);
    }
}
