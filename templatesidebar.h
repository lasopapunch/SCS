#ifndef TEMPLATESIDEBAR_H
#define TEMPLATESIDEBAR_H

#include <QWidget>
#include <network.h>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLineEdit>
#include <QListWidget>
#include <QKeyEvent>

class TemplateSideBar : public QWidget
{
    Q_OBJECT
public:
    explicit TemplateSideBar(Network *net, QWidget *parent = nullptr);

    QStringList idList, nameList;
    QList<QJsonDocument> dataList;
    QListWidget *listWidget;

private:
    QWidget *sideBar, *templatesListWidget;

    QVBoxLayout *sideBarLayout, *templatesListLayout;

    Network *networker;

    //QScrollArea *scrollArea;

    QLineEdit *searchLine;

private slots:
    void openTemplate(QListWidgetItem *item);
    void showContextMenu(const QPoint&);
    void deleteItem();


public slots:
    void setList(QStringList ids, QStringList names, QList<QJsonDocument> datas);
    void filterList(QString text);

signals:
    void templateOpenClicked(QString id, QString name, QJsonDocument schedule);
    void deleteTemplateClicked(QString id);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void paintEvent(QPaintEvent *pe) override;
};

#endif // TEMPLATESIDEBAR_H
