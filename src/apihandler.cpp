#include "apihandler.h"
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QStandardPaths>
#include <unistd.h>

APIHandler::APIHandler(QObject *parent) : QObject(parent) {}

bool APIHandler::polkitAvailable()
{
    if (QStandardPaths::findExecutable("pkexec").isEmpty())
        return false;
    QDBusConnectionInterface *bus = QDBusConnection::systemBus().interface();
    if (!bus || !bus->isServiceRegistered("org.freedesktop.PolicyKit1"))
        return false;
    QDBusInterface authority("org.freedesktop.PolicyKit1", "/org/freedesktop/PolicyKit1/Authority",
                             "org.freedesktop.PolicyKit1.Authority", QDBusConnection::systemBus());
    return authority.isValid();
}

QStringList APIHandler::buildCommand(const QString &function, const QStringList &args) const
{
    QStringList cmd;
    if (m_privileged && geteuid() != 0) {
        if (polkitAvailable())
            cmd << "pkexec";
        else
            cmd << "sudo" << "-A";
    }
    cmd << m_program << "--api" << function << args;
    return cmd;
}

bool APIHandler::executeCommand(const QString &function, const QStringList &args,
                                QObject *callbackReceiver)
{
    if (isRunning()) {
        emit commandError("Another command is already running");
        return false;
    }
    if (m_process)
        m_process->deleteLater();
    m_process = new QProcess(this);
    m_result.clear();
    m_buf[0].clear();
    m_buf[1].clear();

    QStringList cmd = buildCommand(function, args);
    const QString program = cmd.takeFirst();

    connect(m_process, &QProcess::readyReadStandardOutput, this, [this] { readOutput(false); });
    connect(m_process, &QProcess::readyReadStandardError, this, [this] { readOutput(true); });
    connect(m_process, &QProcess::errorOccurred, this, [this, program](QProcess::ProcessError e) {
        if (e == QProcess::FailedToStart)
            emit commandError(QString("Failed to start %1").arg(program));
    });
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, callbackReceiver](int code, QProcess::ExitStatus st) {
                for (bool e : {false, true}) {
                    readOutput(e);
                    if (!m_buf[e].isEmpty()) {
                        const QString line = QString::fromUtf8(m_buf[e]);
                        m_buf[e].clear();
                        m_result += line + '\n';
                        emit commandOutput(line);
                    }
                }
                if (st == QProcess::CrashExit) {
                    emit commandError("Process crashed");
                    code = -1;
                }
                emit commandFinished(code, m_result);
                if (callbackReceiver)
                    QMetaObject::invokeMethod(callbackReceiver, "onCommandFinished",
                                              Qt::DirectConnection, Q_ARG(int, code),
                                              Q_ARG(QString, m_result));
            });

    emit commandStarted((QStringList{program} + cmd).join(' '));
    m_process->start(program, cmd);
    return true;
}

void APIHandler::readOutput(bool isErr)
{
    QByteArray &buffer = m_buf[isErr];
    buffer += isErr ? m_process->readAllStandardError() : m_process->readAllStandardOutput();
    int nl;
    while ((nl = buffer.indexOf('\n')) >= 0) {
        const QString line = QString::fromUtf8(buffer.constData(), nl);
        buffer.remove(0, nl + 1);
        m_result += line + '\n';
        emit commandOutput(line);
    }
}
