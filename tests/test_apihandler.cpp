#include "apihandler.h"
#include "configreader.h"
#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

class TestAPIHandler : public QObject {
    Q_OBJECT
private slots:
    void buildCommandUnprivileged()
    {
        APIHandler h;
        h.setPrivileged(false);
        QCOMPARE(h.buildCommand("pkg_list", {"a"}),
                 (QStringList{"armbian-config", "--api", "pkg_list", "a"}));
    }
    void executeCapturesOutput()
    {
        APIHandler h;
        h.setPrivileged(false);
        h.setProgram("echo");
        QSignalSpy out(&h, &APIHandler::commandOutput);
        QSignalSpy fin(&h, &APIHandler::commandFinished);
        QVERIFY(h.executeCommand("pkg_list"));
        QVERIFY(fin.wait(5000));
        QCOMPARE(out.first().first().toString(), QString("--api pkg_list"));
        QCOMPARE(fin.first().first().toInt(), 0);
    }
    void reconstructsSplitUtf8OnBothChannels()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QFile script(dir.filePath("backend"));
        QVERIFY(script.open(QIODevice::WriteOnly));
        const QByteArray body = R"(#!/bin/sh
printf 'stdout ready\n\342'
printf 'stderr ready\n\360\237' >&2
while [ ! -f "$3" ]; do sleep 0.01; done
printf '\202\254\n'
printf '\231\202' >&2
)";
        QCOMPARE(script.write(body), qint64(body.size()));
        script.close();
        QVERIFY(script.setPermissions(QFile::ReadOwner | QFile::ExeOwner));

        APIHandler h;
        h.setPrivileged(false);
        h.setProgram(script.fileName());
        QSignalSpy out(&h, &APIHandler::commandOutput);
        QSignalSpy fin(&h, &APIHandler::commandFinished);
        QFile marker(dir.filePath("continue"));
        QVERIFY(h.executeCommand("test", {marker.fileName()}));
        QTRY_COMPARE(out.size(), 2);
        QVERIFY(marker.open(QIODevice::WriteOnly));
        marker.close();
        QVERIFY(fin.wait(5000));
        QCOMPARE(fin.first().first().toInt(), 0);
        QCOMPARE(out.size(), 4);
        const QString euro = QString::fromUtf8("\342\202\254");
        const QString smile = QString::fromUtf8("\360\237\231\202");
        QCOMPARE(out[2].first().toString(), euro);
        QCOMPARE(out[3].first().toString(), smile);
        QVERIFY(fin.first()[1].toString().endsWith(euro + '\n' + smile + '\n'));
    }
    void missingProgramEmitsError()
    {
        APIHandler h;
        h.setPrivileged(false);
        h.setProgram("/nonexistent/armbian-config");
        QSignalSpy err(&h, &APIHandler::commandError);
        h.executeCommand("x");
        QVERIFY(err.wait(5000));
    }
    void configReader()
    {
        ConfigReader r;
        QVERIFY(r.loadFromJson(
            R"({"menu":[{"id":"System","sub":[{"id":"A","description":"d","command":"c x"}]}]})"));
        QCOMPARE(r.getMenuCategories(), QStringList{"System"});
        QCOMPARE(r.findById("A").command, QString("c x"));
    }
    void installedConfigReader()
    {
        const QString path = qEnvironmentVariable("CONFIG_JOBS_FILE");
        if (path.isEmpty())
            QSKIP("CONFIG_JOBS_FILE is not set");
        ConfigReader r;
        QString error;
        QVERIFY2(r.load(path, &error), qPrintable(error));
        for (const QString &category : {QStringLiteral("System"), QStringLiteral("Network"),
                                        QStringLiteral("Localisation"), QStringLiteral("Software")}) {
            const MenuItem item = r.findById(category);
            QVERIFY2(item.isValid(), qPrintable(category));
            QVERIFY2(!item.sub.isEmpty(), qPrintable(category));
        }
    }
};

QTEST_MAIN(TestAPIHandler)
#include "test_apihandler.moc"
