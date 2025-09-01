#include "livreur.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QDebug>

livreur::livreur() : id(0) {}

livreur::livreur(int id, const QString& nom, const QString& telephone,
                 const QString& zone, const QString& vehicule)
    : id(id), nom(nom), telephone(telephone), zone(zone), vehicule(vehicule) {}

int livreur::getId() const { return id; }
QString livreur::getNom() const { return nom; }
QString livreur::getTelephone() const { return telephone; }
QString livreur::getZone() const { return zone; }
QString livreur::getVehicule() const { return vehicule; }

void livreur::setId(int id) { this->id = id; }
void livreur::setNom(const QString& nom) { this->nom = nom; }
void livreur::setTelephone(const QString& telephone) { this->telephone = telephone; }
void livreur::setZone(const QString& zone) { this->zone = zone; }
void livreur::setVehicule(const QString& vehicule) { this->vehicule = vehicule; }


