#pragma once
#include <QByteArray>
#include <QObject>
#include <QProcess>
#include <QStringList>

class APIHandler : public QObject {
    Q_OBJECT
public:
    explicit APIHandler(QObject *parent = nullptr);

    // Whether polkit (pkexec + authority on the system bus) is usable.
    static bool polkitAvailable();

    void setProgram(const QString &program) { m_program = program; }
    void setPrivileged(bool privileged) { m_privileged = privileged; }
    bool isRunning() const { return m_process && m_process->state() != QProcess::NotRunning; }

    // Builds the full command line (program + arguments) that would be run.
    QStringList buildCommand(const QString &function, const QStringList &args) const;

    // callbackReceiver (optional) gets onCommandFinished(int,QString) invoked if it defines it.
    bool executeCommand(const QString &function, const QStringList &args = {},
                        QObject *callbackReceiver = nullptr);

signals:
    void commandStarted(const QString &cmd);
    void commandOutput(const QString &line);
    void commandFinished(int exitCode, const QString &result);
    void commandError(const QString &error);

private:
    void readOutput(bool isErr);
    QProcess *m_process = nullptr;
    QString m_program = "armbian-config";
    bool m_privileged = true;
    QString m_result;
    QByteArray m_buf[2];
};
