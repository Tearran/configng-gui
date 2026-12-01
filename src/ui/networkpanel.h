#pragma once
#include "categorypanel.h"

class NetworkPanel : public CategoryPanel {
    Q_OBJECT
public:
    explicit NetworkPanel(const ConfigReader &reader, QWidget *parent = nullptr);
};
