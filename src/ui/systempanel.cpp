#include "systempanel.h"

SystemPanel::SystemPanel(const ConfigReader &reader, QWidget *parent)
    : CategoryPanel(reader, "System", parent) {}
