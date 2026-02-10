#ifndef SCREENSIDEBAR_H
#define SCREENSIDEBAR_H

#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

class ScreenSideBar : public QWidget
{
    Q_OBJECT
public:
    explicit ScreenSideBar(QWidget *parent = nullptr);


private:
    QVBoxLayout *layout;

signals:
};

#endif // SCREENSIDEBAR_H
