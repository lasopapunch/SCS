#include "progressdialog.h"
#include "ui_progressdialog.h"
#include <QVBoxLayout>
#include <QFontDatabase>

ProgressDialog::ProgressDialog(QString text, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProgressDialog)
{
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    this->setStyleSheet("background-color:black");
    this->setFixedHeight(160);

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(26);


    QHBoxLayout * l = new QHBoxLayout();
    l->setAlignment(Qt::AlignCenter);

    label = new QLabel();
    label->setStyleSheet("color:white");
    label->setAlignment(Qt::AlignCenter);
    label->setFont(regular);
    label->setText(text);

    regular.setPixelSize(24);
    percents = new QLabel();
    percents->setAlignment(Qt::AlignCenter);
    percents->setFont(regular);
    percents->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    percents->setFixedSize(120,120);
    percents->setStyleSheet("color:hotpink; background-color:transparent");

    cpbar = new CPBar(percents);
    cpbar->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    cpbar->setStyleSheet("background-color:transparent");


    l->addWidget(percents);
    l->addWidget(label);
    l->setAlignment(percents, Qt::AlignHCenter);
    l->setSpacing(30);
    l->setContentsMargins(30,10,30,10);
    this->setLayout(l);
}

ProgressDialog::ProgressDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProgressDialog)
{
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    this->setStyleSheet("background-color:black");
    this->setFixedHeight(160);

    progressTimer = new QTimer(this);
    progressTimer->setInterval(10);
    connect(progressTimer, &QTimer::timeout, this, [this](){cpbarseg->upd();});
    progressTimer->start();

    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont regular(family);
    regular.setPixelSize(26);


    QHBoxLayout * l = new QHBoxLayout();
    l->setAlignment(Qt::AlignCenter);

    label = new QLabel();
    label->setStyleSheet("color:white");
    label->setAlignment(Qt::AlignCenter);
    label->setFont(regular);
    label->setText("Одно мгновение...");

    cpbarseg = new CPBarSegment();
    cpbarseg->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    cpbarseg->setStyleSheet("background-color:transparent");

    l->addWidget(cpbarseg);
    l->addWidget(label);

    l->setAlignment(cpbarseg, Qt::AlignHCenter);
    l->setSpacing(30);
    l->setContentsMargins(30,10,30,10);
    this->setLayout(l);
}

void ProgressDialog::update(qint64 value, qint64 max)
{
    double perc = (double)value/(double)max;
    percents->setText(QString::number(int(perc*100))+"%");
    cpbar->upd((qreal)value / (qreal)max);
}

ProgressDialog::~ProgressDialog()
{
    delete ui;
}
