#ifndef PINELEMENT_H
#define PINELEMENT_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSvgWidget>

class pinElement : public QWidget
{
    Q_OBJECT
public:
    explicit pinElement(int type, QString name, QWidget *parent = nullptr);

    QLabel *pinName;

    QSvgWidget *pinIcon;

private:
    QVBoxLayout *mainLayout;

    QHBoxLayout *infoLayout;

    QWidget *pinInfo;



    QLabel *pinkLine;


signals:
};

#endif // PINELEMENT_H
