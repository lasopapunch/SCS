#include "schedulersidebar.h"
#include <QtWidgets>


SchedulerSideBar::SchedulerSideBar(Network *net, QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    this->setFixedWidth(300);
    this->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");
    //this->setMinimumHeight(height);

    networker = net;

    //sideBar = new QWidget(this);
    //sideBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //sideBar->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");
    //sideBar->setGeometry(0, 0, 300, height-80);

    sideBarLayout = new QVBoxLayout();
    sideBarLayout->setAlignment(Qt::AlignTop);
    sideBarLayout->setSpacing(10);
    sideBarLayout->setContentsMargins(20,20,20,20);

    this->setLayout(sideBarLayout);

    searchLine = new QLineEdit();
    searchLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    searchLine->setFixedHeight(30);
    searchLine->setStyleSheet("background-color:rgba(105, 105, 105, 105); border: none;");
    searchLine->setPlaceholderText("Поиск");
    connect(searchLine, &QLineEdit::textChanged, this, &SchedulerSideBar::filterList);
    sideBarLayout->addWidget(searchLine);

    videoListWidget = new QWidget();
    videoListWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    videoListWidget->setStyleSheet("background-color:transparent;");

    videoListLayout = new QVBoxLayout();
    videoListLayout->setAlignment(Qt::AlignTop);
    videoListLayout->setContentsMargins(0,10,0,10);

    videoListWidget->setLayout(videoListLayout);


    scrollArea = new QScrollArea();
    scrollArea->setStyleSheet("background-color:transparent");
    scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameStyle(0);
    scrollArea->setWidget(videoListWidget);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setStyleSheet("QScrollBar:vertical {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; width: 10px;}"
                              "QScrollBar::handle:vertical {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {border: none; background: none;}"
                              "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {border: none;}"
                              "QScrollArea {background-color: transparent;}");

    sideBarLayout->addWidget(scrollArea);

    //for(int i=0; i<networker->videoList.length(); i++)
    //{
    //    VideoInfoSmall *video = new VideoInfoSmall(networker->videoList[i].id, networker->videoList[i].name, networker->videoList[i].length,
    //                                               networker->videoList[i].resolution, QByteArray::fromBase64(networker->videoList[i].frame.toUtf8()));
    //    videoListLayout->addWidget(video);
    //}
    //filterList("");
}

void SchedulerSideBar::filterList(QString text)
{
    QObjectList allCards = videoListWidget->children();
    if(!allCards.isEmpty())
    {
        for(int i=0; i<allCards.length(); i++)
        {
            VideoInfoSmall *child = dynamic_cast<VideoInfoSmall*>(allCards.at(i));
            if(child)
            {
                child->deleteLater();
            }
        }
    }
    for(int i=0; i<networker->videoList.length(); i++)
    {
        if(networker->videoList[i].name.contains(text, Qt::CaseInsensitive))
        {
            VideoInfoSmall *video = new VideoInfoSmall(networker->videoList[i].id, networker->videoList[i].name, networker->videoList[i].length,
                                                       networker->videoList[i].resolution, QByteArray::fromBase64(networker->videoList[i].frame.toUtf8()));
            videoListLayout->addWidget(video);
        }
    }
}

void SchedulerSideBar::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-videoitemdata")) {
        if (event->source() == this) {
            event->setDropAction(Qt::MoveAction);
            event->accept();
        } else {
            event->acceptProposedAction();
        }
    } else {
        event->ignore();
    }
}

void SchedulerSideBar::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-videoitemdata")) {
        if (event->source() == this) {
            event->setDropAction(Qt::MoveAction);
            event->accept();
        } else {
            event->acceptProposedAction();
        }
    } else {
        event->ignore();
    }
}

void SchedulerSideBar::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        VideoInfoSmall *child;
        QWidget *childWidget = childAt(event->position());
        if (!childWidget)
            return;
        do {
            child = dynamic_cast<VideoInfoSmall*>(childWidget);
            childWidget = childWidget->parentWidget();
        } while (child == NULL && childWidget != NULL);
        if (!child)
            return;
        QPixmap pixmap = child->grab();
        QByteArray itemData;
        QDataStream dataStream(&itemData, QIODevice::WriteOnly);
        dataStream << 0 << QSize(child->size()) << QPoint(event->position().toPoint() - child->pos()) << child->nameLbl->text() + "^" + child->id;
        QMimeData *mimeData = new QMimeData;
        mimeData->setData("application/x-videoitemdata", itemData);

        QDrag *drag = new QDrag(this);
        drag->setMimeData(mimeData);
        drag->setPixmap(pixmap);
        drag->setHotSpot(event->position().toPoint() - child->pos());

        if (drag->exec(Qt::CopyAction | Qt::MoveAction, Qt::CopyAction) == Qt::MoveAction)
        {
            child->setParent(this);
            child->move(event->position().toPoint() - drag->hotSpot());
            child->show();
        }
    }
}

void SchedulerSideBar::paintEvent(QPaintEvent *pe)
{
    QStyleOption o;
    o.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &o, &p, this);
}
