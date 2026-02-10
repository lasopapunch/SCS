#include "acceptionscreendelete.h"
#include "ui_acceptionscreendelete.h"
#include <QFontDatabase>
#include <QPushButton>

AcceptionScreenDelete::AcceptionScreenDelete(QString id, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AcceptionScreenDelete)
{
    screenId = id;
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint);
    this->setStyleSheet("background-color:black; color:Snow;");

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(20);

    ui->label->setFont(regular);
    ui->label->setWordWrap(true);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Да");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setStyleSheet("background-color:hotPink;color:black;border-width:2px 20px 2px 20px; border-style: solid; "
                                                               "border-color: hotpink hotpink hotpink hotpink; outline: none;");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setAutoFillBackground(true);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setFlat(true);

    ui->buttonBox->button(QDialogButtonBox::Cancel)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Нет");
}

void AcceptionScreenDelete::accept()
{
    emit deleteScreen(screenId);
    emit accepted();
}

AcceptionScreenDelete::~AcceptionScreenDelete()
{
    delete ui;
}
