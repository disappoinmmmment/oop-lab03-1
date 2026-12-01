#include "widget.h"
#include <QApplication>

int main(int argc, char *argv[])
{
#ifdef Q_OS_MACOS
    // Сохраняем Ctrl + ЛКМ как левый щелчок в платформенном модуле Qt.
    qputenv("QT_MAC_DONT_OVERRIDE_CTRL_LMB", "1");
#endif
    QApplication app(argc, argv);
    Widget window;
    window.show();
    return app.exec();
}
