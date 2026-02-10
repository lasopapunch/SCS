#include "videowidget.h"
#include "QVBoxLayout"
#include <QFontDatabase>

VideoWidget::VideoWidget(QWidget *parent)
    : QWidget{parent}
{
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QString family = QFontDatabase::applicationFontFamilies(0).at(0);
    QFont doloman(family);
    doloman.setPixelSize(18);

    mainLayout = new QVBoxLayout();
    mainLayout->setContentsMargins(20,10,20,20);
    mainLayout->setSpacing(10);
    this->setLayout(mainLayout);


    toolBar = new QWidget(this);
    toolBar->setFixedHeight(50);
    toolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    toolBarLayout = new QHBoxLayout();
    toolBarLayout->setAlignment(Qt::AlignLeft);
    toolBarLayout->setContentsMargins(0,0,0,0);
    toolBarLayout->setSpacing(0);
    toolBar->setLayout(toolBarLayout);

    QFontMetrics font_m(doloman);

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
    closeBtn->setStyleSheet("QPushButton{color:rgb(216, 191, 216); outline: none;} QPushButton:hover{color:white;} QPushButton:pressed {border: none; color:rgb(216, 191, 216);}");
    closeBtn->setFont(doloman);
    closeBtn->setFlat(true);
    connect(closeBtn, &QPushButton::released,this,&VideoWidget::hide);
    closeLayout->addWidget(closeBtn);

    toolBarLayout->addWidget(closeWidget);

    line = new QLabel(this);
    line->setFixedHeight(2);
    line->setStyleSheet("background-color:hotPink");
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    windowWidget = new QWidget(this);
    windowWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    windowLayout = new QGridLayout();
    windowLayout->setContentsMargins(20,10,20,0);
    windowLayout->setSpacing(10);
    windowLayout->setAlignment(Qt::AlignTop);
    //windowLayout->setDefaultPositioning(2, Qt::Horizontal);
    windowWidget->setLayout(windowLayout);

    scrollArea = new QScrollArea(this);
    scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameStyle(0);
    scrollArea->setStyleSheet("QScrollBar:horizontal {border: none; border-radius: 5px; background-color: rgba(75,75,75,150); margin: 0 0 0 0; height: 10px;}"
                             "QScrollBar::handle:horizontal {border:none; border-radius: 5px; background-color:rgba(255, 105, 180,150);}"
                             "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {border: none; background: none;}"
                             "QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {border: none;}");
    scrollArea->setWidget(windowWidget);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    mainLayout->addWidget(toolBar);
    mainLayout->addWidget(line);
    mainLayout->addWidget(scrollArea);
}

void VideoWidget::deletingVideo(QString id)
{
    accDeletingV *dialog = new accDeletingV(id);
    connect(dialog, &accDeletingV::deleteVideo, this, [this, dialog](QString id){dialog->deleteLater();emit deleteVideo(id);});
    dialog->show();
}

void VideoWidget::setVideoList(QList<Video> videoList)
{
    VideoInfo *child;
    QObjectList children = windowWidget->children();
    foreach (QObject *childWidget, children)
    {
        child = dynamic_cast<VideoInfo*>(childWidget);
        if (child)
        {
            childWidget->deleteLater();
        }
    }
    for(int i=0; i<videoList.length(); i++)
    {
        VideoInfo *video = new VideoInfo(videoList[i].id, videoList[i].name, videoList[i].length,
                                         videoList[i].size, videoList[i].resolution,
                                         QByteArray::fromBase64(videoList[i].frame.toUtf8()));
        windowLayout->addWidget(video,i/2, i%2);
        connect(video, &VideoInfo::deleteVideoClicked,this, &VideoWidget::deletingVideo);
    }
    VideoInfo *addVideo = new VideoInfo();
    connect(addVideo, &VideoInfo::addVideoClicked, this,[this](){emit addFileClicked();});
    windowLayout->addWidget(addVideo, videoList.length()/2, videoList.length()%2);
}

void VideoWidget::disable()
{
    this->setEnabled(false);
}
