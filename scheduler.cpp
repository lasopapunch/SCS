#include "scheduler.h"
#include <QLabel>
#include <QtWidgets>
#include <QtMath>

Scheduler::Scheduler(QJsonDocument doc, QWidget *parent) : QFrame(parent)
{
    this->setStyleSheet("background-color:transparent; border: none;");
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //this->setFixedWidth(60*scales[scale]*24+1);
    this->setFixedHeight(1181);
    this->setFocusPolicy(Qt::StrongFocus);
    setAcceptDrops(true);

    mainLayout = new QHBoxLayout();
    mainLayout->setAlignment(Qt::AlignCenter);

    this->setLayout(mainLayout);



    int regularId = QFontDatabase::addApplicationFont(":/resources/fonts/CenturyGothicPaneuropeanRegular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(regularId).at(0);
    regular = new QFont(family);
    regular->setPixelSize(24);

    emptyLabel = new QLabel();
    emptyLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    emptyLabel->setStyleSheet("color:rgba(255, 250, 250,150); background-color:transparent");
    emptyLabel->setText("Перенесите видео из списка сюда");
    emptyLabel->setAlignment(Qt::AlignCenter);
    emptyLabel->setFont(*regular);

    regular->setPixelSize(14);

    mainLayout->addWidget(emptyLabel);


    QJsonObject scheduleObj = doc.object();
    QJsonArray videoArr = scheduleObj.value("schedule").toArray();
    if(!videoArr.isEmpty())
    {
        emptyLabel->hide();
        for(int i=0; i<=videoArr.count(); i++)
        {
           QLabel *horizontalLine = new QLabel(this);
           horizontalLine->setFixedHeight(1);
           horizontalLine->setFixedWidth(60*scales[scale]*24+1);
           horizontalLine->setObjectName("hline_"+QString::number(i));
           horizontalLine->move(0,20+(40*i));
           horizontalLine->setStyleSheet("background-color:rgba(255, 105, 180, 50)");
        }

        for(int i=0; i<=24; i++)
        {
           QLabel *verticalLine = new QLabel(this);
           verticalLine->setObjectName("vline_"+QString::number(i));
           verticalLine->setFixedHeight(40*videoArr.count());
           verticalLine->setFixedWidth(1);
           verticalLine->move(scales[scale]*60*i,20);
           verticalLine->setStyleSheet("background-color:rgba(255, 255, 255, 70);");
           QLabel *timemark = new QLabel(this);
           timemark->setObjectName("tm_"+QString::number(i));
           timemark->setFixedSize(QSize(40,20));
           timemark->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
           timemark->setFont(*regular);
           timemark->setStyleSheet("background-color:transparent; color:rgb(255, 255, 255);");
           QTime time = QTime::fromMSecsSinceStartOfDay(i*3600000);
           timemark->setText(time.toString("hh:mm"));
           timemark->move(scales[scale]*60*i+5,0);
        }
    }
    for(int i=0; i<videoArr.count(); i++)
    {
        QJsonObject videoObj = videoArr[i].toObject();
        QStringList keys = videoObj.keys();
        QString videoId = keys.first();
        QJsonArray rangeArr = videoObj.value(videoId).toArray();
        QString videoName = videoObj.value("name").toString();
        QList<ScheduleBlock*> newList;
        for(int j=0; j<rangeArr.count(); j++)
        {
            ScheduleBlock *newBlock = new ScheduleBlock(this);
            newBlock->setAttribute(Qt::WA_DeleteOnClose);
            Range newRange;
            newRange.start = QTime::fromString(rangeArr[j].toObject().value("start").toString(),"hh:mm");
            newRange.duration = rangeArr[j].toObject().value("duration").toInt();
            newBlock->Rng = newRange;
            newBlock->Ind = i;
            newBlock->Id = videoId;
            newBlock->Name  = videoName;
            newBlock->setText(newBlock->Name);
            QTime startOfDay = QTime::fromString("00:00", "hh:mm");
            int y = 20+newBlock->Ind*40;
            newBlock->setGeometry((startOfDay.secsTo(newBlock->Rng.start)/60)*scales[scale],y,scales[scale]*newBlock->Rng.duration,40);
            newBlock->setCol(newBlock->Ind%5, false, false);
            newBlock->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(newBlock, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(showBlockContextMenu(QPoint)));
            newList.append(newBlock);
        }
        scheduleHash.insert(videoId,newList);
    }
}

void Scheduler::showBlockContextMenu(const QPoint &pos)
{
    // Handle global position
    QPoint globalPos = activeBlock->mapToGlobal(pos);

    // Create menu and insert some actions
    QMenu myMenu;
    myMenu.setStyleSheet("QMenu {background-color:black; color:rgb(216, 191, 216)} QMenu::item:selected {color:white;}");
    //myMenu.addAction("Открыть", this, SLOT(openTemplate()));
    myMenu.addAction("Удалить",  this, SLOT(deleteBlock()));

    // Show context menu at handling position
    myMenu.exec(globalPos);
}

void Scheduler::deleteBlock()
{
    if(isActive)
    {
        isActive=false;
        QList<ScheduleBlock*> oldBlockList = scheduleHash[activeBlock->Id];
        oldBlockList.removeAll(activeBlock);
        if(oldBlockList.isEmpty())
        {
            scheduleHash.remove(activeBlock->Id);
        }
        else
        {
            scheduleHash.insert(activeBlock->Id, oldBlockList);
        }
        activeBlock->deleteLater();
        QLabel *childGrid;
        QObjectList children = this->children();
        foreach (QObject *childWidget, children)
        {
            childGrid = dynamic_cast<QLabel*>(childWidget);
            if(childGrid)
            {
                if((childGrid->objectName().contains("tm"))||(childGrid->objectName().contains("vline"))||(childGrid->objectName().contains("hline")))
                {
                    childGrid->deleteLater();
                }
            }
        }
        if(scheduleHash.isEmpty())
        {

            emptyLabel->show();
        }
        else
        {
            for(int i=0; i<=scheduleHash.count(); i++)
            {
                QLabel *horizontalLine = new QLabel(this);
                horizontalLine->setFixedHeight(1);
                horizontalLine->setFixedWidth(60*scales[scale]*24+1);
                horizontalLine->setObjectName("hline_"+QString::number(i));
                horizontalLine->move(0,20+(40*i));
                horizontalLine->setStyleSheet("background-color:rgba(255, 105, 180, 50)");
                horizontalLine->show();
            }

            for(int i=0; i<=24; i++)
            {
                QLabel *verticalLine = new QLabel(this);
                verticalLine->setObjectName("vline_"+QString::number(i));
                verticalLine->setFixedHeight(40*scheduleHash.count());
                verticalLine->setFixedWidth(1);
                verticalLine->move(scales[scale]*60*i,20);
                verticalLine->setStyleSheet("background-color:rgba(255, 255, 255, 70);");
                verticalLine->show();
                QLabel *timemark = new QLabel(this);
                timemark->setObjectName("tm_"+QString::number(i));
                timemark->setFixedSize(QSize(40,20));
                timemark->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                timemark->setFont(*regular);
                timemark->setStyleSheet("background-color:transparent; color:rgb(255, 255, 255);");
                QTime time = QTime::fromMSecsSinceStartOfDay(i*3600000);
                timemark->setText(time.toString("hh:mm"));
                timemark->move(scales[scale]*60*i+5,0);
                timemark->show();
            }
        }
        //invariantFlag = true;
        emit scheduleChanged();
    }
}

QList<Range> Scheduler::findFreeSpace(QString id)
{
    QTime leftBorder = QTime::fromString("00:00", "hh:mm");
    QTime rightBorder = QTime::fromString("23:59", "hh:mm");
    QObjectList allBlocks = this->children();
    QList<ScheduleBlock*> rowBlocks;
    QList<Range> availableRanges;
    for(int i=0; i<allBlocks.length(); i++)
    {
        ScheduleBlock *child = dynamic_cast<ScheduleBlock*>(allBlocks[i]);
        if(!child)
            continue;
        if(child->Id==id)
        {
            rowBlocks.append(child);
        }
    }
    if(!rowBlocks.isEmpty())
    {
        QList<ScheduleBlock*> sortedRowBlocks = bubbleSort(rowBlocks, rowBlocks.length());
        for(int j=0; j<sortedRowBlocks.length(); j++)
        {
            if(leftBorder.secsTo(sortedRowBlocks[j]->Rng.start)>=600)
            {
                Range availableRange;
                availableRange.start = leftBorder;
                availableRange.duration = leftBorder.secsTo(sortedRowBlocks[j]->Rng.start)/60;
                availableRanges.append(availableRange);
            }
            leftBorder = sortedRowBlocks[j]->Rng.start.addSecs(sortedRowBlocks[j]->Rng.duration*60);
        }
    }
    if(leftBorder.secsTo(rightBorder)>=600)
    {
        Range availableRange;
        availableRange.start = leftBorder;
        availableRange.duration = leftBorder.secsTo(rightBorder)/60;
        availableRanges.append(availableRange);
    }
    return availableRanges;
}

QList<ScheduleBlock*> Scheduler::bubbleSort(QList<ScheduleBlock*> list, int listLength)
{
    while(listLength--)
    {
        bool swapped = false;

        for(int i = 0; i < listLength; i++)
        {
            if(list[i]->Rng.start > list[i + 1]->Rng.start)
            {
                std::swap(list[i], list[i + 1]);
                swapped = true;
            }
        }

        if(swapped == false)
            break;
    }
    return list;
}

void Scheduler::dragEnterEvent(QDragEnterEvent *event)
{
    this->setStyleSheet("background-color:rgba(255,105,180,10);");
    if (event->mimeData()->hasFormat("application/x-videoitemdata"))
    {
        if (event->source() != this)
        {
            QTime startOfDay = QTime::fromString("00:00", "hh:mm");
            QByteArray itemData = event->mimeData()->data("application/x-videoitemdata");
            QDataStream dataStream(&itemData, QIODevice::ReadOnly);
            QPoint off;
            QString text;
            QSize size;
            int num;
            dataStream >> num >> size >> off >> text;
            QStringList textlist = text.split("^");

            Range newRange;

            QList<Range> available = findFreeSpace(textlist[1]);        
            if(!available.isEmpty())
            {
                Range nearestRange;
                nearestRange = available.first();
                for(int i=0; i<available.length(); i++)
                {
                    int nearestStartX = (startOfDay.secsTo(nearestRange.start)/60)*scales[scale];
                    int nearestEndX = nearestStartX + nearestRange.duration*scales[scale];
                    int availableStartX = (startOfDay.secsTo(available[i].start)/60)*scales[scale];
                    int availableEndX = availableStartX + available[i].duration*scales[scale];
                    if((qFabs(availableStartX - event->position().x())<qFabs(nearestStartX - event->position().x()))
                        ||(qFabs(availableEndX - event->position().x())<qFabs(nearestEndX - event->position().x())))
                    {
                        nearestRange = available[i];
                    }
                }
                if(nearestRange.duration>=60)
                {
                    newRange.duration = 60;
                    newRange.start = nearestRange.start;
                }
                else
                {
                    newRange.duration = nearestRange.duration;
                    newRange.start = nearestRange.start;
                }
                placeholder = new ScheduleBlock(this);
                placeholder->Id = textlist[1];
                placeholder->Name  = textlist[0];
                placeholder->Ind = 0;
                if(!scheduleHash.isEmpty())
                {
                    QList<int> unavailableIndexes;
                    int maxIndex = 0;
                    QList<int> availableIndexes;
                    foreach (QString key, scheduleHash.keys())
                    {
                        QList<ScheduleBlock*> value = scheduleHash.value(key);
                        if(!value.isEmpty())
                        {
                            if(value.at(0)->Ind>maxIndex)
                                maxIndex = value.at(0)->Ind;
                            unavailableIndexes.append(value.at(0)->Ind);
                        }
                    }
                    for(int i=0; i<=maxIndex;i++)
                    {
                        if(!unavailableIndexes.contains(i))
                        {
                            availableIndexes.append(i);
                            break;
                        }
                    }
                    availableIndexes.append(maxIndex+1);
                    bool newVideo = true;
                    if(scheduleHash.find(textlist[1]) != scheduleHash.end())
                    {
                        newVideo = false;
                    }
                    if(newVideo)
                    {
                        placeholder->Ind = availableIndexes.first();
                        placeholder->Rng = newRange;
                    }
                    else
                    {
                        QList<ScheduleBlock*> oldBlockList = scheduleHash[textlist[1]];
                        ScheduleBlock* lastBlock = oldBlockList.last();
                        placeholder->Rng = newRange;
                        placeholder->Ind = lastBlock->Ind;
                    }
                    QLabel *horizontalLine = new QLabel(this);
                    horizontalLine->setFixedHeight(1);
                    horizontalLine->setFixedWidth(60*scales[scale]*24+1);
                    horizontalLine->move(0,20+(40*(placeholder->Ind+1)));
                    horizontalLine->setObjectName("tmp_hline_"+QString::number(placeholder->Ind+1));
                    horizontalLine->setStyleSheet("background-color:rgba(255, 105, 180, 50)");
                    horizontalLine->show();
                    QLabel *childGrid;
                    QObjectList children = this->children();
                    foreach (QObject *childWidget, children)
                    {
                        childGrid = dynamic_cast<QLabel*>(childWidget);
                        if(childGrid)
                        {
                            if(childGrid->objectName().contains("vline"))
                            {
                                childGrid->setFixedHeight(40*(placeholder->Ind+1));
                            }
                        }
                    }
                }
                else
                {
                    emptyLabel->hide();
                    for(int i=0; i<=1; i++)
                    {
                        QLabel *horizontalLine = new QLabel(this);
                        horizontalLine->setFixedHeight(1);
                        horizontalLine->setFixedWidth(60*scales[scale]*24+1);
                        horizontalLine->move(0,20+(40*i));
                        horizontalLine->setObjectName("tmp_hline_"+QString::number(i));
                        horizontalLine->setStyleSheet("background-color:rgba(255, 105, 180, 50)");
                        horizontalLine->show();
                    }
                    for(int i=0; i<=24; i++)
                    {
                        QLabel *verticalLine = new QLabel(this);
                        verticalLine->setObjectName("tmp_vline_"+QString::number(i));
                        verticalLine->setFixedHeight(40);
                        verticalLine->setFixedWidth(1);
                        verticalLine->move(scales[scale]*60*i,20);
                        verticalLine->setStyleSheet("background-color:rgba(255, 255, 255, 70);");
                        verticalLine->show();
                        QLabel *timemark = new QLabel(this);
                        timemark->setObjectName("tmp_tm_"+QString::number(i));
                        timemark->setFixedSize(QSize(40,20));
                        timemark->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                        timemark->setFont(*regular);
                        timemark->setStyleSheet("background-color:transparent; color:rgb(255, 255, 255);");
                        QTime time = QTime::fromMSecsSinceStartOfDay(i*3600000);
                        timemark->setText(time.toString("hh:mm"));
                        timemark->move(scales[scale]*60*i+5,0);
                        timemark->show();
                    }
                }
                placeholder->setCol(placeholder->Ind%5, false, true);
                int y = 20+placeholder->Ind*40;
                offset = off;
                placeholder->setGeometry((startOfDay.secsTo(newRange.start)/60)*scales[scale],y,scales[scale]*60,40);
                placeholder->show();
            }
            event->acceptProposedAction();
        }
        else
        {
            event->ignore();
        }
    }
    else
    {
        event->ignore();
    }
}

void Scheduler::dragLeaveEvent(QDragLeaveEvent *event)
{
    this->setStyleSheet("background-color:transparent;");
    placeholder->deleteLater();
    if(scheduleHash.isEmpty())
    {
        QLabel *childGrid;
        QObjectList children = this->children();
        foreach (QObject *childWidget, children)
        {
            childGrid = dynamic_cast<QLabel*>(childWidget);
            if(childGrid)
            {
                if((childGrid->objectName().contains("tmp_tm"))||(childGrid->objectName().contains("tmp_vline"))||(childGrid->objectName().contains("tmp_hline")))
                {
                    childGrid->deleteLater();
                }
            }
        }
        emptyLabel->show();
    }
    else
    {
        QLabel *childGrid;
        QObjectList children = this->children();
        foreach (QObject *childWidget, children)
        {
            childGrid = dynamic_cast<QLabel*>(childWidget);
            if(childGrid)
            {
                if(childGrid->objectName().contains("tmp_hline"))
                {
                    childGrid->deleteLater();
                }
                else if(childGrid->objectName().contains("vline"))
                {
                    childGrid->setFixedHeight(40*scheduleHash.count());
                }
            }
        }
    }
    event->accept();
}

void Scheduler::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-videoitemdata"))
    {
        if (event->source() != this)
        {
            movingBlock(placeholder, event->position());
            event->acceptProposedAction();
        }
        else
        {
            event->ignore();
        }
    }
    else
    {
        event->ignore();
    }
}

void Scheduler::dropEvent(QDropEvent *event)
{
    this->setStyleSheet("background-color:transparent;");
    if (event->mimeData()->hasFormat("application/x-videoitemdata"))
    {
        QByteArray itemData = event->mimeData()->data("application/x-videoitemdata");
        QDataStream dataStream(&itemData, QIODevice::ReadOnly);

        QPoint offset;
        QString text;
        QSize size;
        int num;
        dataStream >> num >> size >> offset >> text;
        QStringList textlist = text.split("^");

        if (event->source() == this)
        {
            event->ignore();
        }
        else
        {
            Range newRange;
            QList<Range> available = findFreeSpace(textlist[1]);
            if(available.isEmpty())
            {
                event->ignore();
                return;
            }
            ScheduleBlock *newBlock = new ScheduleBlock(this);
            newBlock->setAttribute(Qt::WA_DeleteOnClose);
            newBlock->Rng = placeholder->Rng;
            newBlock->Ind = placeholder->Ind;
            newBlock->Id = textlist[1];
            newBlock->Name  = textlist[0];
            newBlock->setGeometry(placeholder->geometry());

            if(scheduleHash.isEmpty())
            {
                QList<ScheduleBlock*> newBlockList;
                newBlockList.append(newBlock);
                scheduleHash[textlist[1]] = newBlockList;
            }
            else
            {
                bool newVideo = true;
                if(scheduleHash.find(textlist[1]) != scheduleHash.end())
                {
                    newVideo = false;
                }
                if(newVideo)
                {
                    QList<ScheduleBlock*> newBlockList;
                    newBlockList.append(newBlock);
                    scheduleHash[textlist[1]] = newBlockList;
                }
                else
                {
                    QList<ScheduleBlock*> oldBlockList = scheduleHash[textlist[1]];
                    oldBlockList.append(newBlock);
                    scheduleHash.insert(textlist[1], oldBlockList);
                }
            }
            newBlock->setText(newBlock->Name);
            newBlock->setCol(newBlock->Ind%5, false);
            newBlock->setToolTip(newBlock->Name);
            newBlock->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(newBlock, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(showBlockContextMenu(QPoint)));
            newBlock->show();
            placeholder->deleteLater();
            event->acceptProposedAction();
            QLabel *childGrid;
            QObjectList children = this->children();
            foreach (QObject *childWidget, children)
            {
                childGrid = dynamic_cast<QLabel*>(childWidget);
                if(childGrid)
                {
                    if((childGrid->objectName().contains("tmp_tm"))||(childGrid->objectName().contains("tmp_vline"))||(childGrid->objectName().contains("tmp_hline")))
                    {
                        childGrid->setObjectName(childGrid->objectName().replace("tmp_", ""));
                    }
                }
            }
            //invariantFlag = true;
            emit scheduleChanged();
        }
    }
    else
    {
        event->ignore();
    }
}

void Scheduler::mousePressEvent(QMouseEvent *event)
{
    ScheduleBlock *child;
    QWidget *childWidget = childAt(event->position());
    if (!childWidget)
        return;
    do {
        child = dynamic_cast<ScheduleBlock*>(childWidget);
        childWidget = childWidget->parentWidget();
    } while (child == NULL && childWidget != NULL);
    if (!child)
        return;
    if(event->button() == Qt::LeftButton)
    {
        if((child->pos().x()+20<event->position().x())&&(event->position().x()<child->pos().x()+child->width()-20))
        {
            QByteArray itemData;
            QDataStream dataStream(&itemData, QIODevice::WriteOnly);
            dataStream << child->pos().y()/40 << QSize(child->size()) << QPoint(event->position().toPoint() - child->pos()); //<< child->text();

            QMimeData *mimeData = new QMimeData;
            mimeData->setData("application/x-videoitemdata", itemData);

            isMoving = true;
            offset = QPoint(event->position().toPoint() - child->pos());
            movable = child;
        }
        else
        {
            level = new QLabel(this);
            level->setStyleSheet("background-color:hotPink;");
            levelMark = new QLabel(this);
            levelMark->setStyleSheet("background-color: hotPink; color:black; border-top-left-radius: 5px; "
                                     "border-top-right-radius: 5px; border-bottom-right-radius: 5px; border-bottom-left-radius: 0px;");
            levelMark->setFont(*regular);
            levelMark->setAlignment(Qt::AlignCenter);
            isResizing = true;
            resizable = child;
            if((event->position().x()>child->pos().x()+child->width()-20)&&(event->position().x()<child->pos().x()+child->width()))
            {
                direction = 1;
                level->setGeometry(resizable->x()+resizable->width(),resizable->y(),1,this->height());
                levelMark->setGeometry(resizable->x()+resizable->width(),resizable->y()-20,50,20);
                levelMark->setText(resizable->Rng.start.addSecs(resizable->Rng.duration*60).toString("hh:mm"));
            }
            if((event->position().x()>child->pos().x())&&(event->position().x()<child->pos().x()+20))
            {
                direction = 0;
                level->setGeometry(resizable->x(),resizable->y(),1,this->height());
                levelMark->setGeometry(resizable->x(),resizable->y()-20,50,20);
                levelMark->setText(resizable->Rng.start.toString("hh:mm"));
            }
            level->show();
            levelMark->show();
        }
    }
    if(isActive)
    {
        activeBlock->setCol(activeBlock->Ind%5, false);
    }
    isActive = true;
    activeBlock = child;
    activeBlock->setCol(activeBlock->Ind%5, true);
}

void Scheduler::mouseReleaseEvent(QMouseEvent *event)
{
    if(isResizing)
    {
        isResizing=false;
        level->deleteLater();
        levelMark->deleteLater();
        event->accept();
    }
    if(isMoving)
    {
        isMoving=false;
        offset = QPoint(0,0);
        event->accept();
    }
}

void Scheduler::mouseMoveEvent(QMouseEvent *event)
{
    QTime startOfDay = QTime::fromString("00:00", "hh:mm");
    if(isResizing)
    {
        int delay = 0;
        if((event->position().x()>resizable->pos().x()+scales[scale]*10)&&(direction==1))
        {
            int delta = (int(event->position().x()-(resizable->pos().x()+resizable->width()))/scales[scale])*scales[scale];
            ScheduleBlock *childRight = nullptr;
            QWidget *childWidgetRight = childAt(QPoint(resizable->x()+resizable->width()+scales[scale],resizable->y()));
            if (childWidgetRight)
            {
                do {
                    childRight = dynamic_cast<ScheduleBlock*>(childWidgetRight);
                    childWidgetRight = childWidgetRight->parentWidget();
                } while (childRight == NULL && childWidgetRight != NULL);
                if (childRight)
                {
                    int childRightPosition = childRight->Rng.start.msecsSinceStartOfDay()/1000/60*scales[scale];
                    if(resizable->pos().x()+resizable->width()+delta>childRightPosition)
                    {
                        delta = childRight->x() - resizable->pos().x() - resizable->width();
                    }
                }
            }
            else
            {
                if(resizable->pos().x()+resizable->width()+delta>=this->width())
                {
                    delta = this->width() - resizable->pos().x() - resizable->width();
                }
            }
            resizable->setGeometry(resizable->x(),resizable->y(),resizable->width()+delta, resizable->height());
            level->setGeometry(resizable->x()+resizable->width(),resizable->y(),1,this->height());
            levelMark->setGeometry(resizable->x()+resizable->width(),resizable->y()-20,50,20);
            delay = resizable->Rng.duration*60;
        }
        else if ((event->position().x()<resizable->pos().x()+resizable->width()-scales[scale]*10)&&(direction==0))
        {
            int delta_pos = int(event->position().x()-resizable->x())/scales[scale]*scales[scale];
            ScheduleBlock *childLeft = nullptr;
            QWidget *childWidgetLeft = childAt(QPoint(resizable->x()-scales[scale],resizable->y()));
            if ((childWidgetLeft)&&(resizable->x()>=event->position().x()))
            {
                do {
                    childLeft = dynamic_cast<ScheduleBlock*>(childWidgetLeft);
                    childWidgetLeft = childWidgetLeft->parentWidget();
                } while (childLeft == NULL && childWidgetLeft != NULL);
                if (childLeft)
                {
                    int delta_size = childLeft->x()+childLeft->Rng.duration*scales[scale] - resizable->x();
                    resizable->setGeometry(childLeft->x()+childLeft->Rng.duration*scales[scale],resizable->y(),resizable->width()-delta_size, resizable->height());
                }
            }
            else
            {
                if(resizable->pos().x()>=0)
                {
                    if((resizable->x()+delta_pos<0))
                    {
                        int delta_size = 0 - resizable->x();
                        resizable->setGeometry(0,resizable->y(),resizable->width()-delta_size, resizable->height());
                    }
                    else if(resizable->width()-delta_pos<=scales[scale]*10)
                    {
                        resizable->setGeometry(resizable->x()+resizable->width()-scales[scale]*10,resizable->y(),40, resizable->height());
                    }
                    else
                    {
                        resizable->setGeometry(resizable->x()+delta_pos,resizable->y(),resizable->width()-delta_pos, resizable->height());
                    }
                }
            }
            level->move(resizable->x(),resizable->y());
            levelMark->move(resizable->x(),resizable->y()-20);
        }
        resizable->Rng.start = startOfDay.addSecs((resizable->x()/scales[scale])*60);
        resizable->Rng.duration = resizable->width()/scales[scale];
        levelMark->setText(resizable->Rng.start.addSecs(delay).toString("hh:mm"));
    }
    if(isMoving)
    {
        movingBlock(movable, event->position());
    }
    //invariantFlag = true;
    emit scheduleChanged();
}

void Scheduler::movingBlock(ScheduleBlock* block, QPointF eventPosition)
{
    int x = ((int(eventPosition.x()) - offset.x())/scales[scale])*scales[scale];
    ScheduleBlock *childLeft = nullptr;
    ScheduleBlock *childRight = nullptr;
    QWidget *childWidgetLeft = childAt(QPoint(block->x()-scales[scale],block->y()));
    QWidget *childWidgetRight = childAt(QPoint(block->x()+block->width()+scales[scale],block->y()));
    if (childWidgetLeft)
    {
        do {
            childLeft = dynamic_cast<ScheduleBlock*>(childWidgetLeft);
            childWidgetLeft = childWidgetLeft->parentWidget();
        } while (childLeft == NULL && childWidgetLeft != NULL);
        if (childLeft)
        {
            if (x<childLeft->x()+childLeft->width())
            {
                QWidget *obstacleWidgetLeft = childAt(QPoint(childLeft->x()-block->width(),block->y()));
                ScheduleBlock *obstacleLeft = nullptr;
                if(obstacleWidgetLeft)
                {
                    do {
                        obstacleLeft = dynamic_cast<ScheduleBlock*>(obstacleWidgetLeft);
                        obstacleWidgetLeft = obstacleWidgetLeft->parentWidget();
                    } while (obstacleLeft == NULL && obstacleWidgetLeft != NULL);
                }
                if((x<childLeft->x()+childLeft->width()/2)&&(!obstacleLeft)&&(childLeft->x()-block->width()>=0))
                {
                    x = childLeft->x() - block->width();
                }
                else
                {
                    x=childLeft->x()+childLeft->width();
                }
            }

        }
    }
    else if (childWidgetRight)
    {
        do {
            childRight = dynamic_cast<ScheduleBlock*>(childWidgetRight);
            childWidgetRight = childWidgetRight->parentWidget();
        } while (childRight == NULL && childWidgetRight != NULL);
        if (childRight)
        {
            if(x+block->width()>childRight->x())
            {
                QWidget *obstacleWidgetRight = childAt(QPoint(childRight->x()+childRight->width()+block->width(),block->y()));
                ScheduleBlock *obstacleRight = nullptr;
                if(obstacleWidgetRight)
                {
                    do {
                        obstacleRight = dynamic_cast<ScheduleBlock*>(obstacleWidgetRight);
                        obstacleWidgetRight = obstacleWidgetRight->parentWidget();
                    } while (obstacleRight == NULL && obstacleWidgetRight != NULL);
                }
                if((x>=childRight->x()+childRight->width()/2)&&(!obstacleRight)&&(childRight->x()+childRight->width()+block->width()<=this->width()))
                {
                    x = childRight->x() + childRight->width();
                }
                else
                {
                    x=childRight->x()-block->width();
                }
            }
        }
    }
    else
    {
        if (x<0)
        {
            x=0;
        }
        else if(x+block->width()>this->width())
        {
            x=this->width()-block->width();
        }
    }
    block->move(x, block->pos().y());
    block->Rng.start = QTime::fromMSecsSinceStartOfDay((x/scales[scale])*60000);
    block->Rng.duration = block->width()/scales[scale];
}

void Scheduler::keyPressEvent(QKeyEvent *event)
{
    if (event->key()==Qt::Key_Delete)
    {
        deleteBlock();
    }

}

void Scheduler::wheelEvent(QWheelEvent* event)
{
    QPoint numDegrees = event->angleDelta() / 8;
    if (numDegrees.y()<0)
    {
        if(scale == 0)
        {
            scale = 0;
        }
        else
        {
            scale--;
        }
    }
    else if (numDegrees.y()>0)
    {
        if(scale == 3)
        {
            scale = 3;
        }
        else
        {
            scale++;
        }
    }
    redrawAll();
}

void Scheduler::redrawAll()
{
    ScheduleBlock *child;
    QLabel *childTm;
    QObjectList children = this->children();
    foreach (QObject *childWidget, children)
    {
        child = dynamic_cast<ScheduleBlock*>(childWidget);
        childTm = dynamic_cast<QLabel*>(childWidget);
        if (child)
        {
            QTime startOfDay = QTime::fromString("00:00", "hh:mm");
            int y = 20+child->Ind*40;
            int x = (startOfDay.secsTo(child->Rng.start)/60)*scales[scale];
            child->setGeometry(x,y,scales[scale]*child->Rng.duration,40);
        }
        if(childTm)
        {
            if(childTm->objectName().contains("tm"))
            {
                QStringList list = childTm->objectName().split("_");
                //qDebug() << childTm->y();
                childTm->move(scales[scale]*60*list[1].toInt()+5,childTm->y());
            }
            else if(childTm->objectName().contains("vline"))
            {
                QStringList list = childTm->objectName().split("_");
                //qDebug() << childTm->y();
                childTm->move(scales[scale]*60*list[1].toInt(),childTm->y());
            }
        }
    }
    this->setFixedWidth(60*scales[scale]*24+1);

    // foreach (QList<ScheduleBlock*> blocks, scheduleHash)
    // {
    //     for(int i=0; i<blocks.length(); i++)
    //     {
    //         ScheduleBlock *block = blocks.at(i);

    //     }
    // }

    //for(int i=0; i<this->height()/40; i++)
    //{
    //    QLabel *horizontalLine = new QLabel(this);
    //    horizontalLine->setFixedHeight(1);
    //    horizontalLine->setFixedWidth(this->width());
    //    horizontalLine->move(0,20+(40*i));
    //    horizontalLine->setStyleSheet("background-color:rgba(255, 105, 180, 50)");
    //    horizontalLine->show();
    //}

    // for(int i=0; i<=24; i++)
    // {
    //     QLabel *verticalLine = new QLabel(this);
    //     verticalLine->setFixedHeight(this->height());
    //     verticalLine->setFixedWidth(1);
    //     verticalLine->move(scales[scale]*60*i,20);
    //     verticalLine->setStyleSheet("background-color:rgba(255, 255, 255, 70);");
    //     verticalLine->show();
        //QLabel *timemark = new QLabel(this);
        //timemark->setFixedSize(QSize(40,20));
        //timemark->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        //timemark->setFont(*regular);
        //timemark->setStyleSheet("background-color:transparent; color:rgba(255, 255, 255, 150);");
        //QTime time = QTime::fromMSecsSinceStartOfDay(i*3600000);
        //timemark->setText(time.toString("hh:mm"));
        //timemark->move(scales[scale]*60*i,0);
        //timemark->show();
    // }
    // QLabel *childTm;
    // QObjectList childrenTm = this->children();
    // foreach (QObject *childWidgetTm, children)
    // {
    //     childTm = dynamic_cast<QLabel*>(childWidgetTm);
    //     if (childTm)
    //     {

    //     }
    // }
}

void Scheduler::redrawTimeMark(int y)
{
    QLabel *child;
    QObjectList children = this->children();
    foreach (QObject *childWidget, children)
    {
        child = dynamic_cast<QLabel*>(childWidget);
        if (child)
        {
            if(child->objectName().contains("tm"))
            {
                QStringList list = child->objectName().split("_");
                child->move(scales[scale]*60*list[1].toInt()+5,y);
            }

        }
    }
}

void Scheduler::clearAll()
{
    ScheduleBlock *child;
    QObjectList children = this->children();
    foreach (QObject *childWidget, children)
    {
        child = dynamic_cast<ScheduleBlock*>(childWidget);
        if (child)
        {
            childWidget->deleteLater();
        }
    }
    scheduleHash.clear();
    //invariantFlag = true;
    emit scheduleChanged();
}
