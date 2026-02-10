#ifndef SEARCHWINDOW_H
#define SEARCHWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <network.h>

namespace Ui {
class SearchWindow;
}

class SearchWindow : public QWidget
{
    Q_OBJECT

public:
    explicit SearchWindow(QWidget *parent = nullptr);
    ~SearchWindow();

private:
    Ui::SearchWindow *ui;

    QTableWidget *screenTable;
    QVBoxLayout *layout;
    QWidget *btnWidget, *topBar;
    QHBoxLayout *btnLayout, *topLayout;
    QPushButton *hideBtn, *closeBtn, *searchBtn;
    QLabel *title, *line;

public slots:
    void setScreenList(QList<Screen> *screenList);

signals:
    void startSearch();
    void addScreenClicked(QString, QString, QString, int, int, int);

};



#endif // SEARCHWINDOW_H
