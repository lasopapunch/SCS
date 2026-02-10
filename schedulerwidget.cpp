#include "schedulerwidget.h"
#include <QFontDatabase>
#include <QScrollBar>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

SchedulerWidget::SchedulerWidget(Network *net, QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    networker = net;

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    windowLayout = new QVBoxLayout();
    windowLayout->setContentsMargins(20,10,20,20);
    windowLayout->setSpacing(10);

    this->setLayout(windowLayout);

    templatesList = new TemplatesList();
    connect(networker, &Network::templatesListReadyForScheduler, templatesList, &TemplatesList::setList);
    connect(templatesList, &TemplatesList::templateOpenClicked, this, &SchedulerWidget::openSchedule);
    //connect(templateSideBar, &TemplateSideBar::deleteTemplateClicked, net, &Network::deleteTemplate);

    toolBar = new QWidget();
    toolBar->setFixedHeight(50);
    toolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    toolBarLayout = new QHBoxLayout();
    toolBarLayout->setAlignment(Qt::AlignLeft);
    toolBarLayout->setContentsMargins(0,0,0,0);
    toolBarLayout->setSpacing(10);
    toolBar->setLayout(toolBarLayout);

    QFontMetrics font_m(doloman);

    saveBtn = new QPushButton(toolBar);
    saveBtn->setText("Сохранить и выйти");
    saveBtn->setFixedSize(QSize(font_m.boundingRect(saveBtn->text()).width()+20,40));
    saveBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    saveBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    saveBtn->setFont(doloman);
    saveBtn->setFlat(true);
    saveBtn->setEnabled(false);
    connect(saveBtn, &QPushButton::released, this, &SchedulerWidget::saveSchedule);
    //connect(saveBtn, &QPushButton::released,this,[this](){emit saveClicked();});

    clearBtn = new QPushButton(toolBar);
    clearBtn->setText("Очистить");
    clearBtn->setFixedSize(QSize(font_m.boundingRect(clearBtn->text()).width()+20,40));
    clearBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    clearBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    clearBtn->setFont(doloman);
    clearBtn->setFlat(true);


    templateBtn = new QPushButton(toolBar);
    templateBtn->setText("Открыть из шаблона");
    templateBtn->setFixedSize(QSize(font_m.boundingRect(templateBtn->text()).width()+20,40));
    templateBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    templateBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    templateBtn->setFont(doloman);
    templateBtn->setFlat(true);
    connect(templateBtn, &QPushButton::released, this, [this](){networker->requestTemplatesList(0);
                                                                templatesList->show();});

    backBtnWidget = new QWidget(toolBar);
    backBtnWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    backBtnWidget->setFixedHeight(40);

    QHBoxLayout *backLayout = new QHBoxLayout();
    backLayout->setContentsMargins(0,0,0,0);
    backLayout->setAlignment(Qt::AlignRight);

    backBtnWidget->setLayout(backLayout);

    backBtn = new QPushButton(toolBar);
    backBtn->setText("Назад");
    backBtn->setFixedSize(QSize(font_m.boundingRect(backBtn->text()).width()+20,40));
    backBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    backBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    backBtn->setFont(doloman);
    backBtn->setFlat(true);
    backLayout->addWidget(backBtn);

    toolBarLayout->addWidget(saveBtn);
    toolBarLayout->addWidget(clearBtn);
    toolBarLayout->addWidget(templateBtn);
    toolBarLayout->addWidget(backBtnWidget);


    line = new QLabel();
    line->setFixedHeight(2);
    line->setStyleSheet("background-color:hotPink");
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    screenName = new QLabel();
    screenName->setFixedHeight(50);
    screenName->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    screenName->setFont(doloman);
    screenName->setStyleSheet("border: none; background-color:transparent;");



    mainView = new QWidget();
    mainView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    mainViewLayout = new QHBoxLayout();
    mainView->setLayout(mainViewLayout);

    scrollArea = new QScrollArea();
    scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameStyle(0);
    scrollArea->setStyleSheet("QScrollBar:horizontal {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; height: 10px;}"
                              "QScrollBar::handle:horizontal {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {border: none; background: none;}"
                              "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {border: none;}"
                              "QScrollBar:vertical {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; width: 10px;}"
                              "QScrollBar::handle:vertical {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {border: none; background: none;}"
                              "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {border: none;}");
    //scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    //scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    connect(scrollArea->verticalScrollBar(), &QScrollBar::sliderMoved, this, &SchedulerWidget::adjustTimeMark);



    sideBar = new SchedulerSideBar(networker);

    mainViewLayout->addWidget(scrollArea);
    mainViewLayout->addWidget(sideBar);

    windowLayout->addWidget(toolBar);
    windowLayout->addWidget(line);
    windowLayout->addWidget(screenName);
    windowLayout->addWidget(mainView);

    saveDialog = new saveScheduleDialog();
    connect(saveDialog, &QDialog::accepted, this, [this](){saveBtn->setEnabled(false);
                                                            emit backClicked();});
    connect(backBtn, &QPushButton::released,this,[this](){if(invariantFlag)
        saveDialog->show();
    else
        emit backClicked();});
}

void SchedulerWidget::setData(QString name, QString id, QJsonDocument schedule)
{
    screenId = id;
    screenName->setText(name);

    scheduler = new Scheduler(schedule);
    connect(clearBtn, &QPushButton::released,scheduler,&Scheduler::clearAll);
    connect(scheduler, &Scheduler::scheduleChanged,this,&SchedulerWidget::activateSave);

    scrollArea->setWidget(scheduler);

}

void SchedulerWidget::openSchedule(QJsonDocument doc)
{
    scheduler = new Scheduler(doc);
    connect(clearBtn, &QPushButton::released,scheduler,&Scheduler::clearAll);
    connect(scheduler, &Scheduler::scheduleChanged,this,&SchedulerWidget::activateSave);

    scrollArea->setWidget(scheduler);
    activateSave();
}

void SchedulerWidget::saveSchedule()
{
    if(!scheduler->scheduleHash.isEmpty())
    {
        QJsonObject scheduleObject;
        QJsonArray scheduleArray;
        for (QHash<QString, QList<ScheduleBlock*>>::iterator it = scheduler->scheduleHash.begin(); it != scheduler->scheduleHash.end(); ++it)
        {
            QList<ScheduleBlock*> blockList = it.value();
            QJsonObject allRangesObject;
            QJsonArray allRangesArray;
            for(int i=0; i<blockList.length(); i++)
            {
                QJsonObject rangeObject;
                rangeObject.insert("start", blockList.at(i)->Rng.start.toString("hh:mm"));
                rangeObject.insert("duration", blockList.at(i)->Rng.duration);
                allRangesArray.push_back(rangeObject);
            }
            allRangesObject.insert(it.key(),allRangesArray);
            allRangesObject.insert("name",blockList.first()->Name);
            scheduleArray.push_back(allRangesObject);
        }
        scheduleObject.insert("schedule", scheduleArray);
        QJsonDocument scheduleDoc(scheduleObject);
        emit saveScheduleClicked(screenId, scheduleDoc);
    }
    emit backClicked();
}

void SchedulerWidget::adjustTimeMark(int value)
{
    scheduler->redrawTimeMark(value);
}

void SchedulerWidget::activateSave()
{
    invariantFlag = true;
    saveBtn->setEnabled(true);
}
