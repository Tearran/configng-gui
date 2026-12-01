#include "configreader.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

MenuItem ConfigReader::parseItem(const QJsonObject &obj)
{
    MenuItem item;
    item.id = obj.value("id").toString();
    item.description = obj.value("description").toString();
    const QJsonValue cmd = obj.value("command");
    if (cmd.isArray()) {
        QStringList parts;
        for (const QJsonValue &v : cmd.toArray())
            parts << v.toString();
        item.command = parts.join(' ');
    } else {
        item.command = cmd.toString();
    }
    item.status = obj.value("status").toString();
    for (const QJsonValue &v : obj.value("sub").toArray())
        if (v.isObject())
            item.sub.append(parseItem(v.toObject()));
    return item;
}

bool ConfigReader::load(const QString &path, QString *error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error) *error = QString("Cannot open %1: %2").arg(path, f.errorString());
        return false;
    }
    if (loadFromJson(f.readAll(), error))
        return true;
    if (error)
        *error = QString("%1: %2").arg(path, *error);
    return false;
}

bool ConfigReader::loadFromJson(const QByteArray &json, QString *error)
{
    QJsonParseError pe;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &pe);
    if (doc.isNull()) {
        if (error) *error = pe.errorString();
        return false;
    }
    QJsonArray arr;
    if (doc.isArray())
        arr = doc.array();
    else if (doc.object().value("menu").isArray())
        arr = doc.object().value("menu").toArray();
    else {
        if (error) *error = "No menu array found";
        return false;
    }
    m_menu.clear();
    for (const QJsonValue &v : arr)
        if (v.isObject())
            m_menu.append(parseItem(v.toObject()));
    return true;
}

MenuItem ConfigReader::find(const QVector<MenuItem> &items, const QString &id)
{
    for (const MenuItem &i : items) {
        if (i.id == id)
            return i;
        const MenuItem r = find(i.sub, id);
        if (r.isValid())
            return r;
    }
    return MenuItem();
}

MenuItem ConfigReader::findById(const QString &id) const { return find(m_menu, id); }

QStringList ConfigReader::getMenuCategories() const
{
    QStringList out;
    for (const MenuItem &i : m_menu)
        out << i.id;
    return out;
}
