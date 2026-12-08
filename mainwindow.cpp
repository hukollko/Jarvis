#include "mainwindow.h"
#include "jarviswidget.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Jarvis");
    resize(800, 600);
    widget = new JarvisWidget(this);
    setCentralWidget(widget);
}