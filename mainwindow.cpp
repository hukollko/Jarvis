#include "mainwindow.h"
#include "jarviswidget.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QString::fromUtf8("Выпуклая оболочка (Джарвис)"));
    resize(800, 600);
    widget = new JarvisWidget(this);
    setCentralWidget(widget);
}