#include "serversettingsdialog.h"
#include "ui_serversettingsdialog.h"
#include <QFontDatabase>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

ServerSettingsDialog::ServerSettingsDialog(QString name, QString ip, QString port, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ServerSettingsDialog)
{
    ui->setupUi(this);

    this->setWindowFlags(Qt::FramelessWindowHint);
    this->setStyleSheet("background-color:black; color:Snow;");
    this->setFixedWidth(500);
    this->setFixedHeight(250);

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
    nameLabel->setText("Название сервера");

    nameEdit = new QLineEdit();
    nameEdit->setFont(regular);
    nameEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    nameEdit->setText(name);
    nameEdit->setMaxLength(50);
    connect(nameEdit,&QLineEdit::textChanged, this, &ServerSettingsDialog::validation);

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
    ipLabel->setFont(regular);
    ipLabel->setFixedWidth(180);
    ipLabel->setText("Адрес сервера");

    ipEdit = new QLineEdit();
    ipEdit->setFont(regular);
    ipEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    ipEdit->setFixedWidth(150);
    ipEdit->setText(ip);
    connect(ipEdit,&QLineEdit::textChanged, this, &ServerSettingsDialog::validation);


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
    portLabel->setFont(regular);
    portLabel->setFixedWidth(180);
    portLabel->setText("Порт");

    portEdit = new QLineEdit();
    portEdit->setFont(regular);
    portEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    portEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    portEdit->setFixedWidth(60);
    portEdit->setAlignment(Qt::AlignLeft);
    portEdit->setText("80");
    portEdit->setText(port);
    connect(portEdit,&QLineEdit::textChanged, this, &ServerSettingsDialog::validation);


    QString portRange = "([0-65535])";
    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    QRegularExpression portRegex ("^" + portRange + "$");
    QRegularExpressionValidator *portValidator = new QRegularExpressionValidator(portRegex, this);
    portEdit->setValidator(portValidator);
    portEdit->setInputMask("00000");
    //portEdit->setCursorPosition(0);

    portLayout->addWidget(portLabel);
    portLayout->addWidget(portEdit);

    ui->verticalLayout->addWidget(portWidget);
    ui->verticalLayout->addWidget(ipWidget);
    ui->verticalLayout->addWidget(nameWidget);

    ui->verticalLayout->setAlignment(Qt::AlignCenter);
    ui->verticalLayout->setContentsMargins(20,10,10,20);
    ui->verticalLayout->setSpacing(20);
    ui->verticalLayout->setDirection(QBoxLayout::BottomToTop);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Сохранить");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setStyleSheet("background-color:hotPink;color:black;border-width:2px 20px 2px 20px; border-style: solid; "
                                                               "border-color: hotpink hotpink hotpink hotpink; outline: none;");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setAutoFillBackground(true);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setFlat(true);

    ui->buttonBox->button(QDialogButtonBox::Cancel)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Назад");

}

void ServerSettingsDialog::validation()
{
    if(invalid)
    {
        invalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        portEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    }
}

void ServerSettingsDialog::accept()
{
    if(nameEdit->text().isEmpty())
    {
        invalid = true;
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(ipEdit->text().isEmpty())
    {
        invalid = true;
        ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(portEdit->text().isEmpty())
    {
        invalid = true;
        portEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else
    {
        emit settingsAccepted(nameEdit->text(), ipEdit->text(), portEdit->text());
        emit accepted();
        close();
    }
}

ServerSettingsDialog::~ServerSettingsDialog()
{
    delete ui;
}
