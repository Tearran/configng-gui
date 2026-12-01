#pragma once
#include "configreader.h"
#include <QWidget>

// Generic panel: renders every sub-item of a category as a button.
class CategoryPanel : public QWidget {
    Q_OBJECT
public:
    CategoryPanel(const ConfigReader &reader, const QString &categoryId, QWidget *parent = nullptr);

signals:
    void commandRequested(const QString &function, const QStringList &args);

private:
    void populate(class QVBoxLayout *layout, const MenuItem &item);
};
