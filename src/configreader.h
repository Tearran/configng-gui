#pragma once
#include <QJsonObject>
#include <QString>
#include <QStringList>
#include <QVector>

struct MenuItem {
    QString id;
    QString description;
    QString command;
    QString status;
    QVector<MenuItem> sub;
    bool isValid() const { return !id.isEmpty(); }
};

class ConfigReader {
public:
    bool load(const QString &path, QString *error = nullptr);
    bool loadFromJson(const QByteArray &json, QString *error = nullptr);
    QVector<MenuItem> getMenu() const { return m_menu; }
    MenuItem findById(const QString &id) const;
    QStringList getMenuCategories() const;

private:
    static MenuItem parseItem(const QJsonObject &obj);
    static MenuItem find(const QVector<MenuItem> &items, const QString &id);
    QVector<MenuItem> m_menu;
};
