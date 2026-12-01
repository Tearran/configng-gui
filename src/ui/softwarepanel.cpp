#include "softwarepanel.h"

SoftwarePanel::SoftwarePanel(const ConfigReader &reader, QWidget *parent)
    : CategoryPanel(reader, "Software", parent) {}
