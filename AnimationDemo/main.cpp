#include <QApplication>
#include "mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    // Цикл событий обязателен: без него не работает QUnifiedTimer,
    // а значит, ни одна анимация не продвинется.
    return app.exec();
}