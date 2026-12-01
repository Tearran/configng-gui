#pragma once
#include "categorypanel.h"

class LocalPanel : public CategoryPanel {
    Q_OBJECT
public:
    explicit LocalPanel(const ConfigReader &reader, QWidget *parent = nullptr);
};
