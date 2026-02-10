#include "savenewtmpdialog.h"
#include "ui_savenewtmpdialog.h"
#include <QFontDatabase>
#include <QPushButton>

SaveNewTmpDialog::SaveNewTmpDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SaveNewTmpDialog)
{
    ui->setupUi(this);

    this->setWindowFlags(Qt::FramelessWindowHint);
    this->setStyleSheet("background-color:black; color:Snow;");
    this->setFixedWidth(600);

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(20);

    ui->hint->setFont(regular);
    ui->hint->setWordWrap(true);

    ui->nameEdit->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    ui->nameEdit->setFont(regular);
    ui->nameEdit->setPlaceholderText("Введите название здесь");
    ui->nameEdit->setMaxLength(100);
    connect(ui->nameEdit,&QLineEdit::textChanged,this,&SaveNewTmpDialog::nameChanged);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Сохранить");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setStyleSheet("background-color:hotPink;color:black;border-width:2px 20px 2px 20px; border-style: solid; "
                                                               "border-color: hotpink hotpink hotpink hotpink; outline: none;");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setAutoFillBackground(true);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setFlat(true);

    ui->buttonBox->button(QDialogButtonBox::Cancel)->setFont(regular);
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Назад");

}

void SaveNewTmpDialog::clearName()
{
    ui->nameEdit->clear();
}

void SaveNewTmpDialog::nameChanged()
{
    templateName = ui->nameEdit->text();
}

SaveNewTmpDialog::~SaveNewTmpDialog()
{
    delete ui;
}
