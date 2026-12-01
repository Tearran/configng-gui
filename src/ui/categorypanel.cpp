#include "categorypanel.h"
#include <QGroupBox>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

CategoryPanel::CategoryPanel(const ConfigReader &reader, const QString &categoryId, QWidget *parent)
    : QWidget(parent)
{
    auto *outer = new QVBoxLayout(this);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    auto *inner = new QWidget;
    auto *layout = new QVBoxLayout(inner);
    populate(layout, reader.findById(categoryId));
    layout->addStretch();
    scroll->setWidget(inner);
    outer->addWidget(scroll);
}

void CategoryPanel::populate(QVBoxLayout *layout, const MenuItem &item)
{
    for (const MenuItem &s : item.sub) {
        if (!s.sub.isEmpty()) {
            auto *box = new QGroupBox(s.description);
            auto *l = new QVBoxLayout(box);
            populate(l, s);
            layout->addWidget(box);
        }
        if (!s.command.isEmpty()) {
            auto *btn = new QPushButton(s.description);
            btn->setToolTip(s.command);
            const QString cmd = s.command;
            connect(btn, &QPushButton::clicked, this, [this, cmd] {
                QStringList parts = cmd.split(' ', Qt::SkipEmptyParts);
                if (parts.isEmpty())
                    return;
                const QString fn = parts.takeFirst();
                emit commandRequested(fn, parts);
            });
            layout->addWidget(btn);
        }
    }
}
