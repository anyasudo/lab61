#include "shield.hpp"
#include <QJsonDocument>
#include <QFile>
#include <QIODevice>

Shield::Shield() : defenseFactor(0.0) {}

Shield::Shield(const QString& name, const QString& description,
               double defenseFactor, const QString& defenseType)
    : name(name), description(description),
    defenseFactor(defenseFactor), defenseType(defenseType) {}

QJsonObject Shield::toJson() const
{
    QJsonObject obj;
    obj["name"] = name;
    obj["description"] = description;
    obj["defenseFactor"] = defenseFactor;
    obj["defenseType"] = defenseType;
    return obj;
}

Shield Shield::fromJson(const QJsonObject& json)
{
    Shield s;
    s.name = json["name"].toString();
    s.description = json["description"].toString();
    s.defenseFactor = json["defenseFactor"].toDouble();
    s.defenseType = json["defenseType"].toString();
    return s;
}

void Shield::saveToFile(const QString& filename) const
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return;

    QJsonDocument doc(toJson());
    file.write(doc.toJson());
    file.close();
}

Shield Shield::loadFromFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return Shield();

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    return fromJson(doc.object());
}