#include "jarviswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QRandomGenerator>

JarvisWidget::JarvisWidget(QWidget *parent) : QWidget(parent)
{
    setAutoFillBackground(true);
    setPalette(QPalette(Qt::white));
    setFocusPolicy(Qt::StrongFocus);
}

void JarvisWidget::clear()
{
    points.clear();
    hull.clear();
    update();
}

double JarvisWidget::crossProduct(const QPointF &o, const QPointF &a, const QPointF &b) const
{
    return (a.x() - o.x()) * (b.y() - o.y()) - (a.y() - o.y()) * (b.x() - o.x());
}

QVector<int> JarvisWidget::buildHull() const
{
    QVector<int> res;
    int n = points.size();
    if (n < 3) {
        for (int i = 0; i < n; ++i) res.append(i);
        return res;
    }

    int start = 0;
    for (int i = 1; i < n; ++i) {
        if (points[i].x() < points[start].x() ||
           (points[i].x() == points[start].x() && points[i].y() > points[start].y())) {
            start = i;
        }
    }

    int p = start, q;
    do {
        res.append(p);
        q = (p + 1) % n;
        for (int i = 0; i < n; ++i) {
            if (crossProduct(points[p], points[i], points[q]) < 0) {
                q = i;
            }
        }
        p = q;
    } while (p != start);

    return res;
}

void JarvisWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        points.append(event->pos());
        hull.clear();
        update();
    } else if (event->button() == Qt::RightButton) {
        for (int i = points.size() - 1; i >= 0; --i) {
            if (QLineF(event->pos(), points[i]).length() < 15) {
                points.remove(i);
                hull.clear();
                update();
                return;
            }
        }
    }
}

void JarvisWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space) {
        hull = buildHull();
        update();
    } else if (event->key() == Qt::Key_R) {
        points.clear();
        hull.clear();
        for (int i = 0; i < 20; ++i) {
            double x = 50 + QRandomGenerator::global()->generateDouble() * (width() - 100);
            double y = 50 + QRandomGenerator::global()->generateDouble() * (height() - 100);
            points.append(QPointF(x, y));
        }
        update();
    } else if (event->key() == Qt::Key_C) {
        clear();
    }
}

void JarvisWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.setPen(Qt::black);
    p.drawText(10, 20, QString::fromUtf8(
        "ЛКМ - точка, ПКМ - удалить, Space - построить, R - случайные точки, C - очистить"));

    hull = buildHull();

    if (hull.size() > 1) {
        p.setPen(QPen(Qt::blue, 2));
        for (int i = 0; i < hull.size(); ++i) {
            int next = (i + 1) % hull.size();
            p.drawLine(points[hull[i]], points[hull[next]]);
        }
    }

    p.setBrush(Qt::red);
    p.setPen(Qt::NoPen);
    for (int i = 0; i < points.size(); ++i) {
        p.drawEllipse(points[i], 4, 4);
    }
}