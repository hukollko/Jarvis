#ifndef JARVISWIDGET_H
#define JARVISWIDGET_H

#include <QPointF>
#include <QVector>
#include <QWidget>

class QMouseEvent;
class QPaintEvent;
class QKeyEvent;

class JarvisWidget : public QWidget
{
    Q_OBJECT

public:
    explicit JarvisWidget(QWidget *parent = nullptr);
    void clear();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    QVector<QPointF> points;
    QVector<int> hull;

    QVector<int> buildHull() const;
    double crossProduct(const QPointF &o, const QPointF &a, const QPointF &b) const;
};

#endif