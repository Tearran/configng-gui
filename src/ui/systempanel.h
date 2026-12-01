#pragma once
#include "categorypanel.h"

class SystemPanel : public CategoryPanel {
    Q_OBJECT
public:
    explicit SystemPanel(const ConfigReader &reader, QWidget *parent = nullptr);
};
