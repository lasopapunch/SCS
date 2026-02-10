#ifndef TEMPLATESLIST_H
#define TEMPLATESLIST_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QJsonDocument>

class TemplatesList : public QWidget
{
    Q_OBJECT
public:
    explicit TemplatesList(QWidget *parent = nullptr);

    QStringList idList, nameList;
    QList<QJsonDocument> dataList;

private:
    QListWidget *listWidget;

    QVBoxLayout *layout;
    QHBoxLayout *topLayout, *btnLayout;

    QPushButton *cancelBtn, *acceptBtn;

    QLabel *title, *line;

    QWidget *topBar, *btnWidget;

private slots:
    void openTemplate();

public slots:
    void setList(QStringList ids, QStringList names, QList<QJsonDocument> datas);

signals:
    void templateOpenClicked(QJsonDocument schedule);
};

#endif // TEMPLATESLIST_H
