#include "zmainwidget.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QDebug>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "ArcDetection_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    ZMainWidget w;
    if(!w.ZDoInit())
    {
        qDebug()<<"Initial Failed.";
        return -1;
    }
    w.show();
    return QCoreApplication::exec();
}
