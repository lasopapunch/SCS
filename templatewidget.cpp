#include "templatewidget.h"
#include <QFontDatabase>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>

TemplateWidget::TemplateWidget(Network *net, QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //this->setStyleSheet("background-color:white");

    networker = net;
    //height = h;

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    //templatesList = new TemplatesList();

    windowLayout = new QVBoxLayout();
    windowLayout->setContentsMargins(20,10,20,20);
    windowLayout->setSpacing(10);

    this->setLayout(windowLayout);

    toolBar = new QWidget();
    toolBar->setFixedHeight(50);
    toolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    toolBarLayout = new QHBoxLayout();
    toolBarLayout->setAlignment(Qt::AlignLeft);
    toolBarLayout->setContentsMargins(0,0,0,0);
    toolBarLayout->setSpacing(10);
    toolBar->setLayout(toolBarLayout);

    QFontMetrics font_m(doloman);

    newBtn = new QPushButton();
    newBtn->setText("Новый шаблон");
    newBtn->setFixedSize(QSize(font_m.boundingRect(newBtn->text()).width()+20,40));
    newBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    newBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:disabled{color:rgb(130,130,130);} "
                          "QPushButton:hover{color:white;} "
                          "QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    newBtn->setFont(doloman);
    newBtn->setFlat(true);
    connect(newBtn, &QPushButton::released, this, [this](){QJsonDocument doc = QJsonDocument::fromJson("{\"schedule\":[]}");
        QString nm = generateDefaultName();
        QString i = QString(QCryptographicHash::hash((QString::number(QDateTime::currentSecsSinceEpoch()).toUtf8()),QCryptographicHash::Md5).toHex()).left(8);
        updateFlag = false;
        openTemplate(i, nm, doc);
    });

    //openBtn = new QPushButton(toolBar);
    //openBtn->setText("Открыть");
    //openBtn->setFixedSize(QSize(font_m.boundingRect(openBtn->text()).width()+20,40));
    //openBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    //openBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    //openBtn->setFont(doloman);
    //openBtn->setFlat(true);
    //connect(openBtn,&QPushButton::released, networker, &Network::requestTemplatesList);
    //connect(openBtn,&QPushButton::released, this, [this](){templatesList->show();});

    saveBtn = new QPushButton();
    saveBtn->setText("Сохранить");
    saveBtn->setFixedSize(QSize(font_m.boundingRect(saveBtn->text()).width()+20,40));
    saveBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    saveBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    saveBtn->setFont(doloman);
    saveBtn->setFlat(true);
    saveBtn->setEnabled(false);
    connect(saveBtn, &QPushButton::released, this,&TemplateWidget::sendTemplate);
    //connect(saveBtn, &QPushButton::released,this,[this](){emit saveClicked();});

    clearBtn = new QPushButton();
    clearBtn->setText("Очистить");
    clearBtn->setFixedSize(QSize(font_m.boundingRect(clearBtn->text()).width()+20,40));
    clearBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    clearBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    clearBtn->setFont(doloman);
    clearBtn->setFlat(true);
    clearBtn->setEnabled(false);

    //templateBtn = new QPushButton(toolBar);
    //templateBtn->setText("Открыть из шаблона");
    //templateBtn->setFixedSize(QSize(font_m.boundingRect(templateBtn->text()).width()+20,40));
    //templateBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    //templateBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    //templateBtn->setFont(doloman);
    //templateBtn->setFlat(true);

    closeWidget = new QWidget();
    closeWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    closeWidget->setFixedHeight(40);

    QHBoxLayout *closeLayout = new QHBoxLayout();
    closeLayout->setContentsMargins(0,0,0,0);
    closeLayout->setAlignment(Qt::AlignRight);

    closeWidget->setLayout(closeLayout);
    //closeWidget->hide();

    closeBtn = new QPushButton();
    closeBtn->setText("Закрыть");
    closeBtn->setFixedSize(QSize(font_m.boundingRect(closeBtn->text()).width()+20,40));
    closeBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    closeBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    closeBtn->setFont(doloman);
    closeBtn->setFlat(true);
    connect(closeBtn,&QPushButton::released,this,&TemplateWidget::hide);
    closeLayout->addWidget(closeBtn);

    backBtn = new QPushButton();
    backBtn->setText("Назад");
    backBtn->setFixedSize(QSize(font_m.boundingRect(closeBtn->text()).width()+20,40));
    backBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    backBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:disabled{color:rgb(130,130,130);} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    backBtn->setFont(doloman);
    backBtn->setFlat(true);
    backBtn->hide();
    connect(backBtn,&QPushButton::released,this,&TemplateWidget::deleteTemplate);
    closeLayout->addWidget(backBtn);

    toolBarLayout->addWidget(newBtn);
    //toolBarLayout->addWidget(openBtn);
    toolBarLayout->addWidget(saveBtn);
    toolBarLayout->addWidget(clearBtn);
    //toolBarLayout->addWidget(templateBtn);
    toolBarLayout->addWidget(closeWidget);

    windowLayout->addWidget(toolBar);


    line = new QLabel();
    line->setFixedHeight(2);
    line->setStyleSheet("background-color:hotPink");
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    windowLayout->addWidget(line);

    templateName = new QLineEdit();
    templateName->setFixedHeight(50);
    templateName->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    templateName->setFont(doloman);
    templateName->setMaxLength(100);
    templateName->setStyleSheet("border: none; background-color:transparent;");
    templateName->setEnabled(false);
    connect(templateName,&QLineEdit::textChanged,this,[this](){tempName = templateName->text();});

    windowLayout->addWidget(templateName);

    mainView = new QWidget();
    mainView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    mainViewLayout = new QHBoxLayout();
    mainView->setLayout(mainViewLayout);

    //templateView = new QWidget();
    //templateView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    //templateLayout = new QVBoxLayout();
    //templateLayout->setContentsMargins(0,0,0,0);
    //templateLayout->setSpacing(10);
    //templateView->setLayout(templateLayout);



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

    //templateLayout->addWidget(templateName);
    //templateLayout->addWidget(scrollArea);
    mainViewLayout->addWidget(scrollArea);

    videoSideBar = new SchedulerSideBar(net);
    videoSideBar->hide();

    mainViewLayout->addWidget(videoSideBar);

    templateSideBar = new TemplateSideBar(net);
    connect(net, &Network::templatesListReadyForTemplates, templateSideBar, &TemplateSideBar::setList);
    connect(templateSideBar, &TemplateSideBar::templateOpenClicked, this, &TemplateWidget::openTemplate);
    connect(templateSideBar, &TemplateSideBar::deleteTemplateClicked, net, &Network::deleteTemplate);

    mainViewLayout->addWidget(templateSideBar);

    windowLayout->addWidget(mainView);

    //networker->requestTemplatesList(1);
}

void TemplateWidget::openTemplate(QString id, QString name, QJsonDocument doc)
{
    //templatesList->close();
    scheduler = new Scheduler(doc);
    QJsonObject json = doc.object();
    connect(clearBtn, &QPushButton::released,scheduler,&Scheduler::clearAll);
    connect(scheduler, &Scheduler::scheduleChanged,this,&TemplateWidget::activateSave);
    scrollArea->setWidget(scheduler);
    tempId = id;
    tempName = name;
    templateName->setText(tempName);
    templateName->setEnabled(true);
    if(updateFlag)
        clearBtn->setEnabled(true);
    templateSideBar->hide();
    videoSideBar->show();
    closeBtn->hide();
    backBtn->show();
}

void TemplateWidget::deleteTemplate()
{
    if(scrollArea->widget())
    {
        scrollArea->widget()->deleteLater();
        QWidget *dummy = new QWidget(this);
        dummy->setFixedSize(QSize(0,0));
        scrollArea->setWidget(dummy);
        scrollArea->widget()->deleteLater();
        closeBtn->show();
        backBtn->hide();;
    }
    invariantFlag = false;
    updateFlag = true;
    tempId = "";
    tempName = "";
    templateName->setText("");
    templateName->setEnabled(false);
    saveBtn->setEnabled(false);
    clearBtn->setEnabled(false);
    videoSideBar->hide();
    templateSideBar->show();

}

void TemplateWidget::sendTemplate()
{
    QString newName = templateName->text();
    newName.remove("\u2022");
    tempName = newName;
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
        emit saveTemplateClicked(updateFlag, tempId, tempName, scheduleDoc);
    }
    deleteTemplate();
    networker->requestTemplatesList(1);
    //saveDialog->clearName();
}

void TemplateWidget::activateSave()
{
    invariantFlag = true;
    saveBtn->setEnabled(true);
    if(!clearBtn->isEnabled())
        clearBtn->setEnabled(true);
    if(!templateName->text().isEmpty())
    {
        QString newName = templateName->text();
        newName.remove("\u2022");
        newName += "\u2022";
        templateName->setText(newName);
    }
}

QString TemplateWidget::generateDefaultName()
{
    QString name = "Новый шаблон";
    int number = 0;
    if(!templateSideBar->nameList.isEmpty())
    {
        for(int i=0; i<templateSideBar->nameList.length(); i++)
        {
            if(templateSideBar->nameList.at(i).contains("Новый шаблон"))
            {
                QStringList nameList = templateSideBar->nameList.at(i).split("н");
                if((!nameList[1].isEmpty())&&(number<nameList[1].toInt()))
                {
                    number = nameList[1].toInt()+1;
                }
                else
                {
                    number = 1;
                }
            }
        }
    }
    if(number > 0)
        name += QString::number(number);
    return name;
}



