#include "errordialog.h"
#include "ui_errordialog.h"
#include <QFontDatabase>
#include <QPushButton>

ErrorDialog::ErrorDialog(QString text, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ErrorDialog)
{
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint);
    this->setStyleSheet("background-color:black; color:Snow;");

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(18);

    ui->label->setFont(regular);
    //ui->label->setWordWrap(true);
    ui->label->setText(text);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Ок");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setStyleSheet("background-color:hotPink;color:black;border-width:2px 20px 2px 20px; border-style: solid; "
                                                               "border-color: hotpink hotpink hotpink hotpink; outline: none;");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setAutoFillBackground(true);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setFlat(true);
}

ErrorDialog::~ErrorDialog()
{
    delete ui;
}
