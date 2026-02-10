#include "newuserdialog.h"
#include "ui_newuserdialog.h"
#include <QFontDatabase>
#include <QPushButton>

NewUserDialog::NewUserDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::NewUserDialog)
{
    ui->setupUi(this);

    this->setWindowFlags(Qt::FramelessWindowHint);
    this->setStyleSheet("background-color:rgba(0,0,0,100); color:Snow;");
    this->setFixedWidth(600);
    //this->setFixedHeight(250);

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(18);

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
    nameLabel->setFont(regular);
    nameLabel->setFixedWidth(180);
    nameLabel->setText("Имя пользователя");

    nameEdit = new QLineEdit();
    nameEdit->setFont(regular);
    nameEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    connect(nameEdit,&QLineEdit::textChanged, this, &NewUserDialog::applyChanges);

    nameLayout->addWidget(nameLabel);
    nameLayout->addWidget(nameEdit);

    roleWidget = new QWidget();
    roleWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    roleWidget->setFixedHeight(30);

    roleLayout = new QHBoxLayout();
    roleLayout->setContentsMargins(0,0,0,0);
    roleLayout->setAlignment(Qt::AlignLeft);
    roleWidget->setLayout(roleLayout);

    roleLabel = new QLabel();
    roleLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    roleLabel->setStyleSheet("background-color:transparent; color:white");
    roleLabel->setFont(regular);
    roleLabel->setFixedWidth(180);
    roleLabel->setText("Роль в системе");

    roleBox = new QComboBox();
    roleBox->setFont(regular);
    roleBox->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    roleBox->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    roleBox->setMinimumWidth(200);
    roleBox->addItem("Пользователь", 0);
    roleBox->addItem("Администратор", 1);
    //connect(ipEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);


    roleLayout->addWidget(roleLabel);
    roleLayout->addWidget(roleBox);

    passWidget = new QWidget();
    passWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    passWidget->setFixedHeight(30);

    passLayout = new QHBoxLayout();
    passLayout->setContentsMargins(0,0,0,0);
    passLayout->setAlignment(Qt::AlignLeft);
    passWidget->setLayout(passLayout);

    passLabel = new QLabel();
    passLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    passLabel->setStyleSheet("background-color:transparent; color:white");
    passLabel->setFont(regular);
    passLabel->setFixedWidth(180);
    passLabel->setText("Пароль");

    passwordEditWidget = new QWidget();
    passwordEditWidget->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    passwordEditWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    passwordEditWidget->setFixedHeight(30);

    passwordEditLayout = new QHBoxLayout();
    passwordEditLayout->setContentsMargins(0,0,0,0);
    passwordEditLayout->setSpacing(0);

    passwordEditWidget->setLayout(passwordEditLayout);

    passEdit = new QLineEdit();
    passEdit->setFont(regular);
    passEdit->setStyleSheet("background-color:transparent; border: none;");
    passEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    passEdit->setAlignment(Qt::AlignLeft);
    passEdit->setEchoMode(QLineEdit::Password);
    connect(passEdit,&QLineEdit::textChanged, this, &NewUserDialog::applyChanges);

    showPassBtn = new QPushButton();
    showPassBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    showPassBtn->setFixedWidth(40);
    showPassBtn->setStyleSheet("background-color:transparent; outline: none;");
    showPassBtn->setIcon(QIcon(QPixmap(":/resources/img/eye.png")));
    showPassBtn->setIconSize(QSize(25,25));
    showPassBtn->setFlat(true);
    connect(showPassBtn, &QPushButton::released, this, &NewUserDialog::showPassword);

    passwordEditLayout->addWidget(passEdit);
    passwordEditLayout->addWidget(showPassBtn);

    passLayout->addWidget(passLabel);
    passLayout->addWidget(passwordEditWidget);

    doublePassWidget = new QWidget();
    doublePassWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    doublePassWidget->setFixedHeight(30);

    doublePassLayout = new QHBoxLayout();
    doublePassLayout->setContentsMargins(0,0,0,0);
    doublePassLayout->setAlignment(Qt::AlignLeft);
    doublePassWidget->setLayout(doublePassLayout);

    doublePassLabel = new QLabel();
    doublePassLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    doublePassLabel->setStyleSheet("background-color:transparent; color:white");
    doublePassLabel->setFont(regular);
    doublePassLabel->setFixedWidth(180);
    doublePassLabel->setText("Повторите пароль");

    doublePassEdit = new QLineEdit();
    doublePassEdit->setFont(regular);
    doublePassEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    doublePassEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    doublePassEdit->setAlignment(Qt::AlignLeft);
    doublePassEdit->setEchoMode(QLineEdit::Password);
    connect(doublePassEdit,&QLineEdit::textChanged, this, &NewUserDialog::applyChanges);

    doublePassLayout->addWidget(doublePassLabel);
    doublePassLayout->addWidget(doublePassEdit);

    hint = new QLabel();
    hint->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    hint->setFixedHeight(30);
    hint->setWordWrap(true);
    hint->setFont(regular);
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet("background-color:transparent; color: Salmon");
    hint->hide();

    ui->verticalLayout->addWidget(hint);
    ui->verticalLayout->addWidget(doublePassWidget);
    ui->verticalLayout->addWidget(passWidget);
    ui->verticalLayout->addWidget(roleWidget);
    ui->verticalLayout->addWidget(nameWidget);

    ui->verticalLayout->setAlignment(Qt::AlignCenter);
    ui->verticalLayout->setContentsMargins(20,10,10,20);
    ui->verticalLayout->setSpacing(20);
    ui->verticalLayout->setDirection(QBoxLayout::BottomToTop);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Добавить");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setStyleSheet("background-color:hotPink;color:black;border-width:2px 20px 2px 20px; border-style: solid; "
                                                               "border-color: hotpink hotpink hotpink hotpink; outline: none;");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setAutoFillBackground(true);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setFlat(true);

    ui->buttonBox->button(QDialogButtonBox::Cancel)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Назад");
}

void NewUserDialog::showPassword()
{
    if(passEdit->echoMode() == QLineEdit::Password)
    {
        passEdit->setEchoMode(QLineEdit::Normal);
        doublePassEdit->setEchoMode(QLineEdit::Normal);
        showPassBtn->setIcon(QIcon(QPixmap(":/resources/img/noeye.png")));
    }
    else
    {
        passEdit->setEchoMode(QLineEdit::Password);
        doublePassEdit->setEchoMode(QLineEdit::Password);
        showPassBtn->setIcon(QIcon(QPixmap(":/resources/img/eye.png")));
    }
}

void NewUserDialog::accept()
{
    User *tmpUser = new User;
    tmpUser->name = nameEdit->text();
    if(nameEdit->text().isEmpty())
    {
        invalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(userList.contains(*tmpUser))
    {
        invalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid salmon;");
        hint->setText("Пользователь с таким именем существует");
        hint->show();
        return;
    }
    else if(passEdit->text().isEmpty())
    {
        invalid = true;
        passEdit->setStyleSheet("background-color:transparent; border-left: 1px solid salmon; border-top: 1px solid salmon; border-bottom: 1px solid salmon; border-right: none;");
        showPassBtn->setStyleSheet("background-color:transparent; outline: none; border-left: none; border-top: 1px solid salmon; border-bottom: 1px solid salmon; border-right: 1px solid salmon;");
        return;
    }
    else if(doublePassEdit->text().isEmpty())
    {
        invalid = true;
        doublePassEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid salmon;");
        return;
    }
    else if(doublePassEdit->text()!=passEdit->text())
    {
        invalid = true;
        passEdit->setStyleSheet("background-color:transparent; border-left: 1px solid salmon; border-top: 1px solid salmon; border-bottom: 1px solid salmon; border-right: none;");
        showPassBtn->setStyleSheet("background-color:transparent; outline: none; border-left: none; border-top: 1px solid salmon; border-bottom: 1px solid salmon; border-right: 1px solid salmon;");
        doublePassEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid salmon;");
        return;
    }
    else
    {
        emit addUser(nameEdit->text(), passEdit->text(), roleBox->currentData().toInt());
        emit accepted();
        close();
    }
}

void NewUserDialog::setUserList(QList<User> users)
{
    userList = users;
}

void NewUserDialog::applyChanges()
{
    if(invalid)
    {
        invalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        passEdit->setStyleSheet("background-color:transparent; border: none;");
        showPassBtn->setStyleSheet("background-color:transparent; outline: none;");
        doublePassEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        hint->hide();
    }
}

NewUserDialog::~NewUserDialog()
{
    delete ui;
}
