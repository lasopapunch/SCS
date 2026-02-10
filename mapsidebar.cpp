#include "mapsidebar.h"

MapSideBar::MapSideBar(QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    this->setFixedWidth(200);
    this->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");
    //this->setFocusPolicy(Qt::StrongFocus);
    //this->setMinimumHeight(height);


    //sideBar = new QWidget(this);
    //sideBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //sideBar->setStyleSheet("background-color:rgba(255, 105, 180, 20); color:white;");
    //sideBar->setGeometry(0, 0, 300, height-80);

    sideBarLayout = new QVBoxLayout();
    sideBarLayout->setAlignment(Qt::AlignTop);
    sideBarLayout->setSpacing(10);
    sideBarLayout->setContentsMargins(20,0,20,0);

    this->setLayout(sideBarLayout);

    pinListWidget = new QWidget();
    pinListWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    pinListWidget->setStyleSheet("background-color:transparent;");

    pinListLayout = new QVBoxLayout();
    pinListLayout->setAlignment(Qt::AlignTop);
    pinListLayout->setContentsMargins(0,10,0,10);

    pinListWidget->setLayout(pinListLayout);

    pinElement *pin0 = new pinElement(0, "Кафе");
    pinListLayout->addWidget(pin0);

    pinElement *pin1 = new pinElement(1, "Культура");
    pinListLayout->addWidget(pin1);

    pinElement *pin2 = new pinElement(2, "Образование");
    pinListLayout->addWidget(pin2);

    pinElement *pin3 = new pinElement(3, "Детская площадка");
    pinListLayout->addWidget(pin3);

    pinElement *pin4 = new pinElement(4, "Природа");
    pinListLayout->addWidget(pin4);

    pinElement *pin5 = new pinElement(5, "Памятник");
    pinListLayout->addWidget(pin5);

    pinElement *pin6 = new pinElement(6, "Аренда");
    pinListLayout->addWidget(pin6);

    pinElement *pin7 = new pinElement(7, "Соседи");
    pinListLayout->addWidget(pin7);

    pinElement *pin8 = new pinElement(8, "Спорт");
    pinListLayout->addWidget(pin8);

    scrollArea = new QScrollArea();
    scrollArea->setStyleSheet("background-color:transparent");
    scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameStyle(0);
    scrollArea->setWidget(pinListWidget);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setStyleSheet("QScrollBar:vertical {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; width: 10px;}"
                              "QScrollBar::handle:vertical {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                              "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {border: none; background: none;}"
                              "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {border: none;}"
                              "QScrollArea {background-color: transparent;}");

    sideBarLayout->addWidget(scrollArea);
}

void MapSideBar::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-pinitemdata")) {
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

void MapSideBar::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-pinitemdata")) {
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

void MapSideBar::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        pinElement *child;
        QWidget *childWidget = childAt(event->position());
        if (!childWidget)
            return;
        do {
            child = dynamic_cast<pinElement*>(childWidget);
            childWidget = childWidget->parentWidget();
        } while (child == NULL && childWidget != NULL);
        if (!child)
            return;
        QPixmap pixmap = child->pinIcon->grab();
        QByteArray itemData;
        QDataStream dataStream(&itemData, QIODevice::WriteOnly);
        dataStream << QSize(child->size()) << QPoint(event->position().toPoint() - child->pos()) << child->pinName->text();
        QMimeData *mimeData = new QMimeData;
        mimeData->setData("application/x-pinitemdata", itemData);

        QDrag *drag = new QDrag(this);
        drag->setMimeData(mimeData);
        drag->setPixmap(pixmap);
        drag->setHotSpot(QPoint(drag->pixmap().size().width()/4,drag->pixmap().size().height()/4));

        if (drag->exec(Qt::CopyAction | Qt::MoveAction, Qt::CopyAction) == Qt::MoveAction)
        {
            child->setParent(this);
            child->move(drag->hotSpot());
            child->show();
        }
    }
}

