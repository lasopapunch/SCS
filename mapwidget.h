#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QWebEngineView>
#include <QPropertyAnimation>
#include <mapsidebar.h>
#include <customwebengineview.h>

class MapWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MapWidget(QWidget *parent = nullptr);
    QPushButton *closeBtn, *cancelBtn, *changeBtn, *saveBtn;

    CustomWebEngineView *mapView;

private:
    QVBoxLayout *windowLayout;

    QWidget *toolBar, *closeWidget, *mainWidget;
    QHBoxLayout *toolBarLayout, *mainLayout;

    QLabel *line, *placeHolder;

    MapSideBar *sideBar;

    QPropertyAnimation *showSideBarAnim, *hideSideBarAnim;

public slots:
    void changeClicked();
    void cancelClicked();
    void showSideBar();
    void hideSideBar();


signals:

};

#endif // MAPWIDGET_H
