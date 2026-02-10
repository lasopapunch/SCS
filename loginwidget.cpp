#include "loginwidget.h"
#include <QFontDatabase>


LoginWidget::LoginWidget(QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    this->setStyleSheet("background-color:rgba(0,0,0,30);");
    this->setFocusPolicy(Qt::StrongFocus);

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    QSettings* set = new QSettings("settings.ini", QSettings::IniFormat);
    set->beginGroup("SERVER");
    settings.name = set->value("name").toString();
    settings.ip = set->value("ip").toString();
    settings.port = set->value("port").toString();
    set->endGroup();

    mainLayout = new QVBoxLayout();
    mainLayout->setAlignment(Qt::AlignCenter);
    this->setLayout(mainLayout);

    background = new QWidget();
    background->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    background->setStyleSheet("background-color::white;");
    background->setFixedSize(QSize(500,250));

    mainLayout->addWidget(background);

    loginWidget = new QWidget();
    loginWidget->setStyleSheet("background-color:transparent;");
    loginWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    loginWidget->setFixedHeight(60);

    loginLayout = new QVBoxLayout();
    loginLayout->setContentsMargins(0,0,0,0);
    loginLayout->setSpacing(5);
    loginWidget->setLayout(loginLayout);

    loginLabel = new QLabel();
    loginLabel->setStyleSheet("background-color:transparent; color:white;");
    loginLabel->setFont(doloman);
    loginLabel->setAlignment(Qt::AlignCenter);
    loginLabel->setText("Имя пользователя");
    loginLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    loginLabel->setFixedHeight(25);

    login = new QLineEdit();
    login->setFont(doloman);
    login->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    login->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    login->setFixedHeight(30);
    login->setFocus();
    connect(login,&QLineEdit::textChanged, this, &LoginWidget::clearHint);

    loginLayout->addWidget(loginLabel);
    loginLayout->addWidget(login);

    passwordWidget = new QWidget();
    passwordWidget->setStyleSheet("background-color:transparent");
    passwordWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    passwordWidget->setFixedHeight(60);

    passwordLayout = new QVBoxLayout();
    passwordLayout->setContentsMargins(0,0,0,0);
    passwordLayout->setSpacing(5);
    passwordWidget->setLayout(passwordLayout);

    passwordLabel = new QLabel();
    passwordLabel->setFont(doloman);
    passwordLabel->setAlignment(Qt::AlignCenter);
    passwordLabel->setStyleSheet("background-color:transparent; color:white;");
    passwordLabel->setText("Пароль");
    passwordLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    passwordLabel->setFixedHeight(25);

    passwordEditWidget = new QWidget();
    passwordEditWidget->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    passwordEditWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    passwordEditWidget->setFixedHeight(30);

    passwordEditLayout = new QHBoxLayout();
    passwordEditLayout->setContentsMargins(0,0,0,0);
    passwordEditLayout->setSpacing(0);

    passwordEditWidget->setLayout(passwordEditLayout);
    //password->setEchoMode(QLineEdit::Password);
    //connect(password,&QLineEdit::textChanged, this, &LoginWidget::clearHint);

    password = new QLineEdit();
    password->setFont(doloman);
    password->setStyleSheet("background-color:transparent; border: none;");
    password->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    password->setFixedHeight(30);
    password->setEchoMode(QLineEdit::Password);
    connect(password,&QLineEdit::textChanged, this, &LoginWidget::clearHint);

    showPassBtn = new QPushButton();
    showPassBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    showPassBtn->setFixedWidth(40);
    showPassBtn->setStyleSheet("background-color:transparent; outline: none;");
    showPassBtn->setIcon(QIcon(QPixmap(":/resources/img/eye.png")));
    showPassBtn->setIconSize(QSize(25,25));
    showPassBtn->setFlat(true);
    connect(showPassBtn, &QPushButton::released, this, &LoginWidget::showPassword);

    passwordEditLayout->addWidget(password);
    passwordEditLayout->addWidget(showPassBtn);

    passwordLayout->addWidget(passwordLabel);
    passwordLayout->addWidget(passwordEditWidget);

    cellLayout = new QVBoxLayout();
    cellLayout->setAlignment(Qt::AlignBottom);
    cellLayout->setSpacing(10);
    cellLayout->setContentsMargins(20,20,20,20);

    background->setLayout(cellLayout);

    doloman.setPixelSize(24);

    loginBtn = new QPushButton();
    loginBtn->setFont(doloman);
    loginBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:hover{color:white;} QPushButton:pressed {background-color:transparent; border: none; color:rgb(216, 191, 216);}");;
    loginBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    loginBtn->setFixedHeight(30);
    loginBtn->setFixedWidth(200);
    loginBtn->setAutoFillBackground(true);
    loginBtn->setFlat(true);
    loginBtn->setText("Войти");
    connect(loginBtn,&QPushButton::released, this, &LoginWidget::loginAttempt);

    doloman.setPixelSize(18);

    hint = new QLabel();
    hint->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    hint->setFixedSize(QSize(500,60));
    hint->setWordWrap(true);
    hint->setFont(doloman);
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet("background-color:transparent; color: Salmon");
    hint->hide();

    serverWidget = new QWidget();
    serverWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    serverWidget->setFixedHeight(30);
    serverWidget->setStyleSheet("background-color:transparent");

    serverLayout = new QHBoxLayout();
    serverLayout->setContentsMargins(0,0,0,0);
    serverLayout->setAlignment(Qt::AlignRight);
    serverWidget->setLayout(serverLayout);

    settingsBtn = new QPushButton();
    settingsBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    settingsBtn->setFixedHeight(30);
    settingsBtn->setFixedWidth(30);
    settingsBtn->setStyleSheet("background-color:transparent;color:black;border-width:2px 20px 2px 20px; border-style: solid; "
                    "border-color: transparent transparent transparent transparent; outline: none;");
    settingsBtn->setAutoFillBackground(true);
    settingsBtn->setFlat(true);
    settingsBtn->setIcon(QIcon(QPixmap(":/resources/img/wheel.png")));
    settingsBtn->setIconSize(QSize(30,30));
    connect(settingsBtn,&QPushButton::released, this, &LoginWidget::openSettings);

    serverName = new QLabel();
    serverName->setFont(doloman);
    serverName->setStyleSheet("background-color:transparent; color:white;");
    serverName->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    serverName->setFixedHeight(30);
    serverName->setText(settings.name);
    serverName->setAlignment(Qt::AlignLeft);

    serverLayout->addWidget(serverName);
    serverLayout->addWidget(settingsBtn);



    cellLayout->addWidget(loginWidget);
    cellLayout->addWidget(passwordWidget);
    cellLayout->addWidget(loginBtn);
    cellLayout->addWidget(serverWidget);

    cellLayout->setAlignment(loginBtn, Qt::AlignHCenter);
    cellLayout->setAlignment(settingsBtn, Qt::AlignRight);

    mainLayout->addWidget(hint);

    setDialog = new ServerSettingsDialog(settings.name, settings.ip, settings.port);
    connect(setDialog, &ServerSettingsDialog::settingsAccepted, this, &LoginWidget::acceptSettings);
}

void LoginWidget::showPassword()
{
    if(password->echoMode() == QLineEdit::Password)
    {
        password->setEchoMode(QLineEdit::Normal);
        showPassBtn->setIcon(QIcon(QPixmap(":/resources/img/noeye.png")));
    }
    else
    {
        password->setEchoMode(QLineEdit::Password);
        showPassBtn->setIcon(QIcon(QPixmap(":/resources/img/eye.png")));
    }
}

void LoginWidget::openSettings()
{
    clearHint();
    setDialog->show();
}

void LoginWidget::loginAttempt()
{
    if((settings.ip.isEmpty())&&(settings.name.isEmpty())&&(settings.port.isEmpty()))
    {
        attemptFailed = true;
        hint->setText("Для начала работы необходимо указать адрес сервера");
        hint->show();
    }
    else if(login->text().isEmpty())
    {
        attemptFailed = true;
        hint->setText("Поле 'Имя пользователя' должно быть заполнено");
        hint->show();
    }
    else if(password->text().isEmpty())
    {
        attemptFailed = true;
        hint->setText("Поле 'Пароль' должно быть заполнено");
        hint->show();
    }
    else if((!login->text().isEmpty())&&(!password->text().isEmpty()))
    {
        emit loginClicked(login->text(), password->text());
    }

}

void LoginWidget::acceptSettings(QString name, QString ip, QString port)
{
    QSettings set("settings.ini", QSettings::IniFormat);
    set.beginGroup("SERVER");
    set.setValue("name", name);
    set.setValue("ip", ip);
    set.setValue("port", port);
    set.sync();
    settings.name = set.value("name").toString();
    settings.ip = set.value("ip").toString();
    settings.port = set.value("port").toString();
    set.endGroup();
    serverName->setText(name);
    emit settingsChanged();
}

void LoginWidget::clearHint()
{
    if(attemptFailed)
    {
        hint->clear();
        hint->hide();
        attemptFailed = false;
    }
}

void LoginWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->key()==Qt::Key_Return)
    {
        loginAttempt();
    }
}
