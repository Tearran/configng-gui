#pragma once
#include "apihandler.h"
#include "configreader.h"
#include <QMainWindow>

class QPlainTextEdit;
class QProgressBar;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(const ConfigReader &reader, QWidget *parent = nullptr);
    APIHandler *api() { return &m_api; }

public slots:
    void runCommand(const QString &function, const QStringList &args);

private:
    ConfigReader m_reader;
    APIHandler m_api;
    QPlainTextEdit *m_log;
    QProgressBar *m_busy;
    QLabel *m_status;
};
