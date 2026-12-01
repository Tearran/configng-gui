#include "mainwindow.h"
#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("configng-gui");

    QCommandLineParser parser;
    parser.addHelpOption();
    QCommandLineOption cfg({"c", "config"}, "Path to config.jobs.json.", "file");
    parser.addOption(cfg);
    parser.process(app);

    QStringList candidates;
    if (parser.isSet(cfg))
        candidates << parser.value(cfg);
    candidates << QDir::homePath() + "/.config/armbian-configng-gui/config.jobs.json"
               << "/usr/share/armbian-configng-gui/config.jobs.json"
               << "./resources/config.jobs.json";

    ConfigReader reader;
    QStringList errors;
    bool loaded = false;
    for (const QString &c : candidates) {
        QString error;
        if (reader.load(c, &error)) {
            loaded = true;
            break;
        }
        errors << error;
    }
    if (!loaded) {
        QMessageBox dialog(QMessageBox::Critical, "configng-gui", QString(), QMessageBox::Ok);
        dialog.setTextFormat(Qt::PlainText);
        dialog.setText("Could not load config.jobs.json:\n" + errors.join('\n'));
        dialog.exec();
        return 1;
    }

    MainWindow w(reader);
    w.show();
    return app.exec();
}
