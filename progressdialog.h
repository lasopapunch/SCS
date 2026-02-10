#ifndef PROGRESSDIALOG_H
#define PROGRESSDIALOG_H

#include <QDialog>
#include <QPainter>
#include <QPainterPath>
#include <QLabel>
#include <QTimer>

class CPBar : public QWidget {
    //Q_OBJECT
    qreal p; // progress 0.0 to 1.0
public:
    CPBar(QWidget * p = 0) : QWidget(p), p(0) {
        setMinimumSize(120, 120);
    }
    void upd(qreal pp) {
        if (p == pp) return;
        p = pp;
        update();
    }
    void paintEvent(QPaintEvent *) {
        qreal pd = p * 360;
        //qreal rd = 360 - pd;
        QPainter p(this);
        p.translate(6, 6);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath path, path2;
        path.moveTo(54, 0);
        path.arcTo(QRectF(0, 0, 108, 108), 90, -pd);
        QPen pen, pen2;
        pen.setCapStyle(Qt::FlatCap);
        pen.setColor(QColor(255, 105, 180));
        pen.setWidth(12);
        p.strokePath(path, pen);
        path2.moveTo(54, 0);
        pen2.setWidth(12);
        pen2.setColor(QColor(255, 105, 180));
        pen2.setCapStyle(Qt::FlatCap);
        pen2.setDashPattern(QVector<qreal>{0.23, 1.0});
        path2.arcTo(QRectF(0, 0, 108, 108), 90, 360);
        pen2.setDashOffset(3.2);
        p.strokePath(path2, pen2);
    }

};

class CPBarSegment : public QWidget {
    //Q_OBJECT
    qreal t; // progress 0.0 to 1.0
    int direction = 1;
public:
    CPBarSegment(QWidget * p = 0) : QWidget(p), t(0) {
        setMinimumSize(120, 120);
    }
    void upd() {
        if(t == 360)
        {
            direction = !direction;
            t=0;
        }
        else if (t == 180)
            direction = !direction;
        t += 1;
        update();
    }
    void paintEvent(QPaintEvent *) {
        QPainter p(this);
        p.translate(6, 6);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath path, path2;
        path.arcMoveTo(QRectF(0, 0, 108, 108), 90-t);
        if(direction == 1)
            path.arcTo(QRectF(0, 0, 108, 108), 90-t, -2*t);
        else
            path.arcTo(QRectF(0, 0, 108, 108), 90-t, 360-((t-180)*2));
        QPen pen, pen2;
        pen.setCapStyle(Qt::FlatCap);
        pen.setColor(QColor(255, 105, 180));
        pen.setWidth(12);
        p.strokePath(path, pen);
        path2.moveTo(54, 0);
        pen2.setWidth(12);
        pen2.setColor(QColor(255, 105, 180));
        pen2.setCapStyle(Qt::FlatCap);
        pen2.setDashPattern(QVector<qreal>{0.23, 1.0});
        path2.arcTo(QRectF(0, 0, 108, 108), 90, 360);
        pen2.setDashOffset(3.2);
        p.strokePath(path2, pen2);
    }

};

namespace Ui {
class ProgressDialog;
}

class ProgressDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProgressDialog(QString text, QWidget *parent = nullptr);
    explicit ProgressDialog(QWidget *parent = nullptr);
    ~ProgressDialog();
    QLabel *label;
    QLabel *percents;

private:
    Ui::ProgressDialog *ui;
    CPBar *cpbar;
    CPBarSegment *cpbarseg;
    QTimer *progressTimer;


public slots:
    void update(qint64, qint64);
};

#endif // PROGRESSDIALOG_H
