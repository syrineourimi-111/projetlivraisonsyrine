#include "client.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QDebug>
#include <QSqlError>




Client::Client() : ID_CLIENTS(0) {}

Client::Client(int ID_CLIENTS, const QString& nom, const QString& prenom, const QString& telephone,
               const QString& email, const QString& adresse)
    : ID_CLIENTS(ID_CLIENTS), nom(nom), prenom(prenom), telephone(telephone), email(email), adresse(adresse) {}

int Client::getID_CLIENTS() const { return ID_CLIENTS; }
QString Client::getNom() const { return nom; }
QString Client::getPrenom() const { return prenom; }
QString Client::getTelephone() const { return telephone; }
QString Client::getEmail() const { return email; }
QString Client::getAdresse() const { return adresse; }

void Client::setID_CLIENTS(int ID_CLIENTS) { this->ID_CLIENTS = ID_CLIENTS; }
void Client::setNom(const QString& nom) { this->nom = nom; }
void Client::setPrenom(const QString& prenom) { this->prenom = prenom; }
void Client::setTelephone(const QString& telephone) { this->telephone = telephone; }
void Client::setEmail(const QString& email) { this->email = email; }
void Client::setAdresse(const QString& adresse) { this->adresse = adresse; }



/*bool Client::ajouterClient(const QString& nom, const QString& prenom,
                           const QString& telephone, const QString& email, const QString& adresse) {
    QSqlQuery query;
    query.prepare("INSERT INTO CLIENTS (NOM, PRENOM, TELEPHONE, EMAIL, ADRESSE) "
                  "VALUES (:nom, :prenom, :telephone, :email, :adresse)");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":email", email);
    query.bindValue(":adresse", adresse);

    if (!query.exec()) {
        qDebug() << "Erreur ajout client:" << query.lastError().text();
        return false;
    }
    return true;
}


bool Client::modifierClient(int id, const QString& nom, const QString& prenom,
                            const QString& telephone, const QString& email, const QString& adresse) {
    QSqlQuery query;
    query.prepare("UPDATE CLIENTS SET NOM = :nom, PRENOM = :prenom, TELEPHONE = :telephone, "
                  "EMAIL = :email, ADRESSE = :adresse WHERE ID_CLIENTS = :id");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":email", email);
    query.bindValue(":adresse", adresse);

    if (!query.exec()) {
        qDebug() << "Erreur modification client:" << query.lastError().text();
        return false;
    }
    return true;
}


bool Client::supprimerClient() {
    QSqlQuery query;
    query.prepare("DELETE FROM CLIENTS WHERE ID_CLIENTS = :id");
    query.bindValue(":id", this->id);

    if (!query.exec()) {
        qDebug() << "Erreur suppression client:" << query.lastError().text();
        return false;
    }
    return true;
}

*/

