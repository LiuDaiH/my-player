#include "MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);//Qt 程序都靠它来驱动。app.exec() 进入一个死循环等待用户事件（鼠标点击、键盘输入等），然后分发给对应的控件处理。
    MainWindow w;
    w.show();
    return a.exec();//进入事件循环
}
