#include "apihandler.h"
#include "configreader.h"
#include <QSignalSpy>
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
