#include "mainwindow.h"
#include "modulefactory.h"
#include <QLabel>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QSplitter>
#include <QStatusBar>
#include <QTabWidget>

MainWindow::MainWindow(const ConfigReader &reader, QWidget *parent)
    : QMainWindow(parent), m_reader(reader)
{
    setWindowTitle("Armbian Config");
    resize(900, 650);

    auto *tabs = new QTabWidget;
    ModuleFactory factory(m_reader);
    for (const QString &cat : m_reader.getMenuCategories()) {
        CategoryPanel *panel = factory.createPanel(cat, tabs);
        connect(panel, &CategoryPanel::commandRequested, this, &MainWindow::runCommand);
        tabs->addTab(panel, cat);
    }

    m_log = new QPlainTextEdit;
    m_log->setReadOnly(true);

    auto *split = new QSplitter(Qt::Vertical);
    split->addWidget(tabs);
    split->addWidget(m_log);
    split->setStretchFactor(0, 3);
    split->setStretchFactor(1, 2);
    setCentralWidget(split);

    m_status = new QLabel("Idle");
    m_busy = new QProgressBar;
    m_busy->setRange(0, 0);
    m_busy->setMaximumWidth(120);
    m_busy->hide();
    statusBar()->addWidget(m_status, 1);
    statusBar()->addPermanentWidget(m_busy);

    connect(&m_api, &APIHandler::commandStarted, this, [this](const QString &cmd) {
        m_log->appendPlainText("$ " + cmd);
        m_status->setText("Running: " + cmd);
        m_busy->show();
    });
    connect(&m_api, &APIHandler::commandOutput, m_log, &QPlainTextEdit::appendPlainText);
    connect(&m_api, &APIHandler::commandFinished, this, [this](int code, const QString &) {
        m_busy->hide();
        m_status->setText(QString("Idle - last command exited with code %1").arg(code));
    });
    connect(&m_api, &APIHandler::commandError, this, [this](const QString &err) {
        if (!m_api.isRunning()) {
            m_busy->hide();
            m_status->setText("Error: " + err);
        }
        QMessageBox::warning(this, "Command error", err);
    });
}

void MainWindow::runCommand(const QString &function, const QStringList &args)
{
    m_api.executeCommand(function, args);
}
