#include "modulefactory.h"
#include "localpanel.h"
#include "networkpanel.h"
#include "softwarepanel.h"
#include "systempanel.h"

CategoryPanel *ModuleFactory::createPanel(const QString &id, QWidget *parent) const
{
    if (id == "System") return new SystemPanel(m_reader, parent);
    if (id == "Network") return new NetworkPanel(m_reader, parent);
    if (id == "Software") return new SoftwarePanel(m_reader, parent);
    if (id == "Localisation") return new LocalPanel(m_reader, parent);
    return new CategoryPanel(m_reader, id, parent);
}
