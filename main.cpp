#include "src/MainWindow.hpp"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("MusicPlayer");
    // 防止 Qt6 下中文路径乱码
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    MainWindow w;
    w.show();
    return a.exec();
}