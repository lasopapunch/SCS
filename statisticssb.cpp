#include "statisticssb.h"
#include <QPushButton>
#include <QVBoxLayout>

StatisticsSB::StatisticsSB(QWidget *parent)
    : QWidget{parent}
{
    QPushButton *one_btn = new QPushButton("Первая");
    QPushButton *two_btn = new QPushButton("Вторая");
    QPushButton *three_btn = new QPushButton("Третья");
    QPushButton *four_btn = new QPushButton("Четвертая");
    QPushButton *five_btn = new QPushButton("Пятая");
    QPushButton *six_btn = new QPushButton("Шестая");
    QPushButton *seven_btn = new QPushButton("Седьмая");
    QPushButton *eight_btn = new QPushButton("Восьмая");
    QPushButton *nine_btn = new QPushButton("Девятая");
    QPushButton *ten_btn = new QPushButton("Десятая");

    QVBoxLayout *statistics_layout = new QVBoxLayout(this);
    statistics_layout->addWidget(one_btn);
    statistics_layout->addWidget(two_btn);
    statistics_layout->addWidget(three_btn);
    statistics_layout->addWidget(four_btn);
    statistics_layout->addWidget(five_btn);
    statistics_layout->addWidget(six_btn);
    statistics_layout->addWidget(seven_btn);
    statistics_layout->addWidget(eight_btn);
    statistics_layout->addWidget(nine_btn);
    statistics_layout->addWidget(ten_btn);
}
