#pragma once
#include "configreader.h"
#include "ui/categorypanel.h"

class ModuleFactory {
public:
    explicit ModuleFactory(const ConfigReader &reader) : m_reader(reader) {}
    CategoryPanel *createPanel(const QString &categoryId, QWidget *parent = nullptr) const;

private:
    const ConfigReader &m_reader;
};
