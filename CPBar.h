#ifndef CPBAR_H
#define CPBAR_H

#endif // CPBAR_H

#include <QWidget>
#include <QPainter>
#include <QPainterPath>

class CPBar : public QWidget {
    Q_OBJECT
    qreal p; // progress 0.0 to 1.0
public:
    CPBar(QWidget * p = 0) : QWidget(p), p(0) {
        setMinimumSize(208, 208);
    }
    void upd(qreal pp) {
        if (p == pp) return;
        p = pp;
        update();
    }
    void paintEvent(QPaintEvent *) {
        qreal pd = p * 360;
        qreal rd = 360 - pd;
        QPainter p(this);
        p.fillRect(rect(), Qt::white);
        p.translate(8, 8);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath path, path2;
        path.moveTo(100, 0);
        path.arcTo(QRectF(0, 0, 200, 200), 90, -pd);
        QPen pen, pen2;
        pen.setCapStyle(Qt::FlatCap);
        pen.setColor(QColor("#FF69B4"));
        pen.setWidth(16);
        p.strokePath(path, pen);
        //path2.moveTo(100, 0);
        //pen2.setWidth(16);
        //pen2.setColor(QColor("#d7d7d7"));
        //pen2.setCapStyle(Qt::FlatCap);
        //pen2.setDashPattern(QVector<qreal>{0.5, 1.105});
        //path2.arcTo(QRectF(0, 0, 200, 200), 90, rd);
        //pen2.setDashOffset(2.2);
        //p.strokePath(path2, pen2);
    }
};
