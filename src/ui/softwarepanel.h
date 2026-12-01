#pragma once
#include "categorypanel.h"

class SoftwarePanel : public CategoryPanel {
    Q_OBJECT
public:
    explicit SoftwarePanel(const ConfigReader &reader, QWidget *parent = nullptr);
};
