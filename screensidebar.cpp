#include "screensidebar.h"
#include <QFontDatabase>

ScreenSideBar::ScreenSideBar(QWidget *parent)
    : QWidget{parent}
{
    this->setFixedWidth(200);
    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(24);

    layout = new QVBoxLayout();
    layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    layout->setContentsMargins(0,10,0,0);
    layout->setSpacing(20);

    updateBtn = new QPushButton(this);
    updateBtn->setText("Обновить");
    updateBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Minimum);
    updateBtn->setFont(doloman);
    updateBtn->setFlat(true);

    searchBtn = new QPushButton(this);
    searchBtn->setText("Поиск экранов");
    searchBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Minimum);
    searchBtn->setFont(doloman);
    searchBtn->setFlat(true);


    layout->addWidget(updateBtn);
    layout->addWidget(searchBtn);

    this->setLayout(layout);
}
