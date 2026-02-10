#include "newscreendialog.h"
#include "ui_newscreendialog.h"
#include <QFontDatabase>
#include <QRegularExpressionValidator>
#include <QPushButton>
#include <QRandomGenerator>

NewScreenDialog::NewScreenDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::NewScreenDialog)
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

    idWidget = new QWidget();
    idWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    idWidget->setFixedHeight(30);

    idLayout = new QHBoxLayout();
    idLayout->setContentsMargins(0,0,0,0);
    idLayout->setAlignment(Qt::AlignLeft);
    idWidget->setLayout(idLayout);

    idLabel = new QLabel();
    idLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    idLabel->setStyleSheet("background-color:transparent; color:white");
    idLabel->setFont(regular);
    idLabel->setFixedWidth(180);
    idLabel->setText("ID");

    idEdit = new QLineEdit();
    idEdit->setFont(regular);
    idEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    idEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    idEdit->setMaxLength(16);
    connect(idEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);

    idLayout->addWidget(idLabel);
    idLayout->addWidget(idEdit);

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
    nameLabel->setText("Название");

    nameEdit = new QLineEdit();
    nameEdit->setFont(regular);
    nameEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    connect(nameEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);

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
    ipLabel->setText("IP адрес");

    ipEdit = new QLineEdit();
    ipEdit->setFont(regular);
    ipEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    ipEdit->setFixedWidth(150);
    //ipEdit->setText(ip);
    connect(ipEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);


    QString ipRange = "(([ 0]+)|([ 0]*[0-9] *)|([0-9][0-9] )|([ 0][0-9][0-9])|(1[0-9][0-9])|([2][0-4][0-9])|(25[0-5]))";
    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    QRegularExpression ipRegex ("^" + ipRange
                               + "\\." + ipRange
                               + "\\." + ipRange
                               + "\\." + ipRange + "$");
    QRegularExpressionValidator *ipValidator = new QRegularExpressionValidator(ipRegex, this);
    ipEdit->setValidator(ipValidator);
    ipEdit->setInputMask("000.000.000.000");
    ipEdit->setCursorPosition(0);

    ipLayout->addWidget(ipLabel);
    ipLayout->addWidget(ipEdit);

    sizeWidget = new QWidget();
    sizeWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sizeWidget->setFixedHeight(30);

    sizeLayout = new QHBoxLayout();
    sizeLayout->setContentsMargins(0,0,0,0);
    sizeLayout->setAlignment(Qt::AlignLeft);
    sizeWidget->setLayout(sizeLayout);

    sizeLabel = new QLabel();
    sizeLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    sizeLabel->setStyleSheet("background-color:transparent; color:white");
    sizeLabel->setFont(regular);
    sizeLabel->setFixedWidth(180);
    sizeLabel->setText("Размер");

    sizeEdit = new QLineEdit();
    sizeEdit->setFont(regular);
    sizeEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    sizeEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    sizeEdit->setFixedWidth(60);
    sizeEdit->setAlignment(Qt::AlignLeft);
    //sizeEdit->setText("80");
    //sizeEdit->setText(port);
    connect(sizeEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);


     QString sizeRange = "([0-99999])";
    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    QRegularExpression sizeRegex ("^" + sizeRange + "$");
    QRegularExpressionValidator *sizeValidator = new QRegularExpressionValidator(sizeRegex, this);
    sizeEdit->setValidator(sizeValidator);
    sizeEdit->setInputMask("00000");
    sizeEdit->setCursorPosition(0);

    sizeLayout->addWidget(sizeLabel);
    sizeLayout->addWidget(sizeEdit);

    widthWidget = new QWidget();
    widthWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    widthWidget->setFixedHeight(30);

    widthLayout = new QHBoxLayout();
    widthLayout->setContentsMargins(0,0,0,0);
    widthLayout->setAlignment(Qt::AlignLeft);
    widthWidget->setLayout(widthLayout);

    widthLabel = new QLabel();
    widthLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    widthLabel->setStyleSheet("background-color:transparent; color:white");
    widthLabel->setFont(regular);
    widthLabel->setFixedWidth(180);
    widthLabel->setText("Ширина");

    widthEdit = new QLineEdit();
    widthEdit->setFont(regular);
    widthEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    widthEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    widthEdit->setFixedWidth(60);
    widthEdit->setAlignment(Qt::AlignLeft);
    //sizeEdit->setText("80");
    //sizeEdit->setText(port);
    connect(widthEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);


    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    widthEdit->setValidator(sizeValidator);
    widthEdit->setInputMask("00000");
    widthEdit->setCursorPosition(0);

    widthLayout->addWidget(widthLabel);
    widthLayout->addWidget(widthEdit);

    heightWidget = new QWidget();
    heightWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    heightWidget->setFixedHeight(30);

    heightLayout = new QHBoxLayout();
    heightLayout->setContentsMargins(0,0,0,0);
    heightLayout->setAlignment(Qt::AlignLeft);
    heightWidget->setLayout(heightLayout);

    heightLabel = new QLabel();
    heightLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    heightLabel->setStyleSheet("background-color:transparent; color:white");
    heightLabel->setFont(regular);
    heightLabel->setFixedWidth(180);
    heightLabel->setText("Высота");

    heightEdit = new QLineEdit();
    heightEdit->setFont(regular);
    heightEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    heightEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    heightEdit->setFixedWidth(60);
    heightEdit->setAlignment(Qt::AlignLeft);
    //sizeEdit->setText("80");
    //sizeEdit->setText(port);
    connect(sizeEdit,&QLineEdit::textChanged, this, &NewScreenDialog::applyChanges);


    // You may want to use QRegularExpression for new code with Qt 5 (not mandatory).
    heightEdit->setValidator(sizeValidator);
    heightEdit->setInputMask("00000");
    heightEdit->setCursorPosition(0);

    heightLayout->addWidget(heightLabel);
    heightLayout->addWidget(heightEdit);

    ui->verticalLayout->addWidget(heightWidget);
    ui->verticalLayout->addWidget(widthWidget);
    ui->verticalLayout->addWidget(sizeWidget);
    ui->verticalLayout->addWidget(ipWidget);
    ui->verticalLayout->addWidget(nameWidget);
    ui->verticalLayout->addWidget(idWidget);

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

void NewScreenDialog::accept()
{
    if(idEdit->text().isEmpty())
    {
        invalid = true;
        idEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(nameEdit->text().isEmpty())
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
    else if(sizeEdit->text().isEmpty())
    {
        invalid = true;
        sizeEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(widthEdit->text().isEmpty())
    {
        invalid = true;
        widthEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else if(heightEdit->text().isEmpty())
    {
        invalid = true;
        heightEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: 1px solid rgba(255,0,0,100);");
        return;
    }
    else
    {
        emit addScreen(idEdit->text(), nameEdit->text(), ipEdit->text(), sizeEdit->text().toInt(), widthEdit->text().toInt(), heightEdit->text().toInt());
        emit accepted();
        close();
    }
}

void NewScreenDialog::applyChanges()
{
    if(invalid)
    {
        invalid = true;
        idEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        ipEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        sizeEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        widthEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
        heightEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    }
}

NewScreenDialog::~NewScreenDialog()
{
    delete ui;
}
