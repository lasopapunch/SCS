#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <QFrame>
#include <QLabel>
#include <QHBoxLayout>
#include <QPushButton>
#include <QJsonDocument>
#include <QKeyEvent>
#include <network.h>

struct Range
{
    QTime start;
    int duration;
};

//struct Schedule
//{
    //QString id, name;

    //QList<Range> ranges;
//};

class ScheduleBlock : public QWidget
{
    QHash<int, QString> colorsHash;
    QLabel *textLabel, *rightBorder,*leftBorder;
    //QString Id, Name;
    //Range Rng;

    public:
        QString Id, Name;
        Range Rng;
        int Ind;
        ScheduleBlock(QWidget *parent = 0) : QWidget(parent) {
            //Id = id;
            //Name = name;
            //Rng = rng;
            //Ind = ind;
            colorsHash[0] = "(255, 192, 203, 0.7)";
            colorsHash[1] = "(255, 255, 224, 0.7)";
            colorsHash[2] = "(192, 251, 192, 0.7)";
            colorsHash[3] = "(224, 255, 255, 0.7)";
            colorsHash[4] = "(230, 230, 250, 0.7)";
            //colorsHash[5] = "(255, 192, 203, 100)";

            QHBoxLayout *blockLayout = new QHBoxLayout(this);
            blockLayout->setContentsMargins(0,0,0,0);
            blockLayout->setSpacing(0);
            this->setLayout(blockLayout);
            this->setMinimumWidth(40);



            textLabel = new QLabel(this);
            textLabel->setMinimumWidth(2);
            textLabel->setStyleSheet("background-color:transparent; border:none; border-radius: 0;");
            textLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            //textLabel->setText(textlist[0]);
            textLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            QPixmap slider(":/resources/img/slider.png");

            leftBorder = new QLabel(this);
            leftBorder->setMinimumWidth(18);
            leftBorder->setFixedWidth(18);
            leftBorder->setStyleSheet("background-color:transparent; border:none; border-radius: 0;");
            leftBorder->setPixmap(slider);
            leftBorder->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
            leftBorder->setCursor(Qt::SizeHorCursor);


            rightBorder = new QLabel(this);
            rightBorder->setMinimumWidth(18);
            rightBorder->setFixedWidth(18);
            rightBorder->setStyleSheet("background-color:transparent; border:none; border-radius: 0;");
            rightBorder->setPixmap(slider);
            rightBorder->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
            rightBorder->setCursor(Qt::SizeHorCursor);


            blockLayout->addWidget(leftBorder);
            blockLayout->addWidget(textLabel);
            blockLayout->addWidget(rightBorder);
        }


        void setText(QString txt)
        {
            textLabel->setText(txt);
        }

        void setCol(int index, bool active, bool hold = false)
        {
            if(active)
                this->setStyleSheet("QWidget {background-color:rgba"+colorsHash[index]+"; color:black; border: 2 solid LightCyan; border-radius:5;} QToolTip {background-color:black;}");
            else if(hold)
                this->setStyleSheet("QWidget {background-color:transparent; color:black; border: 2 solid rgba"+colorsHash[index]+"; border-radius:5;} QToolTip {background-color:black;}");
            else
                this->setStyleSheet("QWidget {background-color:rgba"+colorsHash[index]+"; color:black; border: 1 solid rgb(30, 30, 30); border-radius:5;} QToolTip {background-color:black;}");
        }

        friend bool operator == (const ScheduleBlock &lhs, const ScheduleBlock &rhs)
        {
            return lhs.Id == rhs.Id
            && lhs.Ind == rhs.Ind
            && lhs.Name == rhs.Name
            && lhs.Rng.start == rhs.Rng.start
            && lhs.Rng.duration == rhs.Rng.duration;
        }

};

class Scheduler : public QFrame
{
    Q_OBJECT
public:
    Scheduler(QJsonDocument doc, QWidget *parent = nullptr);

    QList<Video> videoList;

    QHash<QString, QList<ScheduleBlock*>> scheduleHash;

    void redrawTimeMark(int);

private:

    ScheduleBlock *resizable;
    ScheduleBlock *movable;
    ScheduleBlock *activeBlock;
    QLabel *level;
    QLabel *levelMark;
    QLabel *emptyLabel;
    QHBoxLayout *mainLayout;
    ScheduleBlock *placeholder;

    int direction = 0;
    int scale = 2;
    int scales[4] = {1,2,4,8};
    bool isResizing = false;
    bool isMoving = false;
    bool isActive = false;
    QPoint offset;

    QFont *regular;

    QList<Range> findFreeSpace(QString id);
    QList<ScheduleBlock*> bubbleSort(QList<ScheduleBlock*> list, int listLength);
    void movingBlock(ScheduleBlock*, QPointF eventPosition);
    void redrawAll();
    //QList<Schedule> *schedules;



signals:
    void scheduleChanged();

public slots:
    void clearAll();
    void showBlockContextMenu(const QPoint &pos);
    void deleteBlock();


protected:
    void keyPressEvent(QKeyEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

};

#endif // SCHEDULER_H
