/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QWidget *topBar;
    QHBoxLayout *horizontalLayout;
    QWidget *logoWidget;
    QHBoxLayout *horizontalLayout_3;
    QLabel *logo;
    QLabel *title;
    QPushButton *hideBtn;
    QPushButton *closeBtn;
    QLabel *line;
    QWidget *mainWidget;
    QHBoxLayout *horizontalLayout_2;
    QWidget *SideBar;
    QVBoxLayout *verticalLayout_2;
    QPushButton *statisticsBtn;
    QLabel *line1;
    QPushButton *contentBtn;
    QLabel *line2;
    QPushButton *templatesBtn;
    QLabel *line3;
    QPushButton *screensBtn;
    QLabel *line4;
    QPushButton *mapBtn;
    QLabel *line5;
    QPushButton *settingsBtn;
    QLabel *line6;
    QPushButton *logoutBtn;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->setWindowModality(Qt::WindowModality::NonModal);
        MainWindow->resize(800, 600);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        MainWindow->setMinimumSize(QSize(300, 0));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        topBar = new QWidget(centralwidget);
        topBar->setObjectName("topBar");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::MinimumExpanding, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(topBar->sizePolicy().hasHeightForWidth());
        topBar->setSizePolicy(sizePolicy1);
        topBar->setMinimumSize(QSize(0, 40));
        topBar->setMaximumSize(QSize(16777215, 70));
        horizontalLayout = new QHBoxLayout(topBar);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 10);
        logoWidget = new QWidget(topBar);
        logoWidget->setObjectName("logoWidget");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(logoWidget->sizePolicy().hasHeightForWidth());
        logoWidget->setSizePolicy(sizePolicy2);
        logoWidget->setMinimumSize(QSize(0, 0));
        horizontalLayout_3 = new QHBoxLayout(logoWidget);
        horizontalLayout_3->setSpacing(20);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(10, 0, 10, 0);
        logo = new QLabel(logoWidget);
        logo->setObjectName("logo");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(logo->sizePolicy().hasHeightForWidth());
        logo->setSizePolicy(sizePolicy3);
        logo->setMinimumSize(QSize(0, 0));
        logo->setMaximumSize(QSize(16777215, 16777215));
        logo->setFrameShape(QFrame::Shape::NoFrame);
        logo->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_3->addWidget(logo);

        title = new QLabel(logoWidget);
        title->setObjectName("title");
        sizePolicy1.setHeightForWidth(title->sizePolicy().hasHeightForWidth());
        title->setSizePolicy(sizePolicy1);

        horizontalLayout_3->addWidget(title);


        horizontalLayout->addWidget(logoWidget);

        hideBtn = new QPushButton(topBar);
        hideBtn->setObjectName("hideBtn");
        QSizePolicy sizePolicy4(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(hideBtn->sizePolicy().hasHeightForWidth());
        hideBtn->setSizePolicy(sizePolicy4);
        hideBtn->setMinimumSize(QSize(0, 0));

        horizontalLayout->addWidget(hideBtn);

        closeBtn = new QPushButton(topBar);
        closeBtn->setObjectName("closeBtn");
        sizePolicy4.setHeightForWidth(closeBtn->sizePolicy().hasHeightForWidth());
        closeBtn->setSizePolicy(sizePolicy4);
        closeBtn->setMinimumSize(QSize(0, 0));

        horizontalLayout->addWidget(closeBtn);


        verticalLayout->addWidget(topBar);

        line = new QLabel(centralwidget);
        line->setObjectName("line");
        QSizePolicy sizePolicy5(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy5.setHorizontalStretch(0);
        sizePolicy5.setVerticalStretch(0);
        sizePolicy5.setHeightForWidth(line->sizePolicy().hasHeightForWidth());
        line->setSizePolicy(sizePolicy5);
        line->setStyleSheet(QString::fromUtf8("background-color:hotPink"));

        verticalLayout->addWidget(line);

        mainWidget = new QWidget(centralwidget);
        mainWidget->setObjectName("mainWidget");
        sizePolicy2.setHeightForWidth(mainWidget->sizePolicy().hasHeightForWidth());
        mainWidget->setSizePolicy(sizePolicy2);
        horizontalLayout_2 = new QHBoxLayout(mainWidget);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        SideBar = new QWidget(mainWidget);
        SideBar->setObjectName("SideBar");
        sizePolicy.setHeightForWidth(SideBar->sizePolicy().hasHeightForWidth());
        SideBar->setSizePolicy(sizePolicy);
        SideBar->setMinimumSize(QSize(300, 0));
        verticalLayout_2 = new QVBoxLayout(SideBar);
        verticalLayout_2->setSpacing(10);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        statisticsBtn = new QPushButton(SideBar);
        statisticsBtn->setObjectName("statisticsBtn");
        sizePolicy5.setHeightForWidth(statisticsBtn->sizePolicy().hasHeightForWidth());
        statisticsBtn->setSizePolicy(sizePolicy5);
        statisticsBtn->setMinimumSize(QSize(0, 60));
        statisticsBtn->setFlat(true);

        verticalLayout_2->addWidget(statisticsBtn);

        line1 = new QLabel(SideBar);
        line1->setObjectName("line1");
        sizePolicy5.setHeightForWidth(line1->sizePolicy().hasHeightForWidth());
        line1->setSizePolicy(sizePolicy5);
        line1->setMinimumSize(QSize(0, 4));
        line1->setStyleSheet(QString::fromUtf8("background-color:hotPink"));
        line1->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_2->addWidget(line1);

        contentBtn = new QPushButton(SideBar);
        contentBtn->setObjectName("contentBtn");
        sizePolicy5.setHeightForWidth(contentBtn->sizePolicy().hasHeightForWidth());
        contentBtn->setSizePolicy(sizePolicy5);
        contentBtn->setMinimumSize(QSize(0, 60));
        contentBtn->setFlat(true);

        verticalLayout_2->addWidget(contentBtn);

        line2 = new QLabel(SideBar);
        line2->setObjectName("line2");
        sizePolicy5.setHeightForWidth(line2->sizePolicy().hasHeightForWidth());
        line2->setSizePolicy(sizePolicy5);
        line2->setMinimumSize(QSize(0, 4));
        line2->setStyleSheet(QString::fromUtf8("background-color:hotPink"));

        verticalLayout_2->addWidget(line2);

        templatesBtn = new QPushButton(SideBar);
        templatesBtn->setObjectName("templatesBtn");
        sizePolicy5.setHeightForWidth(templatesBtn->sizePolicy().hasHeightForWidth());
        templatesBtn->setSizePolicy(sizePolicy5);
        templatesBtn->setMinimumSize(QSize(0, 60));
        templatesBtn->setFlat(true);

        verticalLayout_2->addWidget(templatesBtn);

        line3 = new QLabel(SideBar);
        line3->setObjectName("line3");
        sizePolicy5.setHeightForWidth(line3->sizePolicy().hasHeightForWidth());
        line3->setSizePolicy(sizePolicy5);
        line3->setMinimumSize(QSize(0, 4));
        line3->setStyleSheet(QString::fromUtf8("background-color:hotPink"));

        verticalLayout_2->addWidget(line3);

        screensBtn = new QPushButton(SideBar);
        screensBtn->setObjectName("screensBtn");
        sizePolicy5.setHeightForWidth(screensBtn->sizePolicy().hasHeightForWidth());
        screensBtn->setSizePolicy(sizePolicy5);
        screensBtn->setMinimumSize(QSize(0, 60));
        screensBtn->setFlat(true);

        verticalLayout_2->addWidget(screensBtn);

        line4 = new QLabel(SideBar);
        line4->setObjectName("line4");
        sizePolicy5.setHeightForWidth(line4->sizePolicy().hasHeightForWidth());
        line4->setSizePolicy(sizePolicy5);
        line4->setMinimumSize(QSize(0, 4));
        line4->setStyleSheet(QString::fromUtf8("background-color:hotPink"));

        verticalLayout_2->addWidget(line4);

        mapBtn = new QPushButton(SideBar);
        mapBtn->setObjectName("mapBtn");
        sizePolicy5.setHeightForWidth(mapBtn->sizePolicy().hasHeightForWidth());
        mapBtn->setSizePolicy(sizePolicy5);
        mapBtn->setMinimumSize(QSize(0, 60));
        mapBtn->setFlat(true);

        verticalLayout_2->addWidget(mapBtn);

        line5 = new QLabel(SideBar);
        line5->setObjectName("line5");
        sizePolicy5.setHeightForWidth(line5->sizePolicy().hasHeightForWidth());
        line5->setSizePolicy(sizePolicy5);
        line5->setMinimumSize(QSize(0, 4));
        line5->setStyleSheet(QString::fromUtf8("background-color:hotPink"));

        verticalLayout_2->addWidget(line5);

        settingsBtn = new QPushButton(SideBar);
        settingsBtn->setObjectName("settingsBtn");
        sizePolicy5.setHeightForWidth(settingsBtn->sizePolicy().hasHeightForWidth());
        settingsBtn->setSizePolicy(sizePolicy5);
        settingsBtn->setMinimumSize(QSize(0, 60));
        settingsBtn->setFlat(true);

        verticalLayout_2->addWidget(settingsBtn);

        line6 = new QLabel(SideBar);
        line6->setObjectName("line6");
        sizePolicy5.setHeightForWidth(line6->sizePolicy().hasHeightForWidth());
        line6->setSizePolicy(sizePolicy5);
        line6->setMinimumSize(QSize(0, 4));
        line6->setStyleSheet(QString::fromUtf8("background-color:hotPink"));

        verticalLayout_2->addWidget(line6);

        logoutBtn = new QPushButton(SideBar);
        logoutBtn->setObjectName("logoutBtn");
        sizePolicy5.setHeightForWidth(logoutBtn->sizePolicy().hasHeightForWidth());
        logoutBtn->setSizePolicy(sizePolicy5);
        logoutBtn->setMinimumSize(QSize(0, 60));
        logoutBtn->setFlat(true);

        verticalLayout_2->addWidget(logoutBtn);


        horizontalLayout_2->addWidget(SideBar);


        verticalLayout->addWidget(mainWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\242\321\203\321\202 \320\261\321\203\320\264\320\265\321\202 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        logo->setText(QString());
        title->setText(QCoreApplication::translate("MainWindow", "\320\242\321\203\321\202 \320\261\321\203\320\264\320\265\321\202 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        hideBtn->setText(QString());
        closeBtn->setText(QString());
        line->setText(QString());
        statisticsBtn->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\202\320\270\321\201\321\202\320\270\320\272\320\260", nullptr));
        line1->setText(QString());
        contentBtn->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\275\321\202\320\265\320\275\321\202", nullptr));
        line2->setText(QString());
        templatesBtn->setText(QCoreApplication::translate("MainWindow", "\320\250\320\260\320\261\320\273\320\276\320\275\321\213", nullptr));
        line3->setText(QString());
        screensBtn->setText(QCoreApplication::translate("MainWindow", "\320\255\320\272\321\200\320\260\320\275\321\213", nullptr));
        line4->setText(QString());
        mapBtn->setText(QCoreApplication::translate("MainWindow", "\320\232\320\260\321\200\321\202\320\260 \320\277\320\260\321\200\320\272\320\260", nullptr));
        line5->setText(QString());
        settingsBtn->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270", nullptr));
        line6->setText(QString());
        logoutBtn->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\271\321\202\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
