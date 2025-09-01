#include "clientservice.h"
#include "client.h"  // Bien inclure pour utiliser Client
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlRecord>
#include <QVariant>
#include <QDebug>

ClientService::ClientService(QObject *parent) : QObject(parent)
{

}


bool ClientService::ajouterClient(const QString& nom, const QString& prenom, const QString& telephone,
                                  const QString& email, const QString& adresse) {
    QSqlQuery query;
    query.prepare("INSERT INTO CLIENTS (NOM, PRENOM, TELEPHONE, EMAIL, ADRESSE) "
                  "VALUES (:nom, :prenom, :telephone, :email, :adresse)");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":email", email);
    query.bindValue(":adresse", adresse);
    bool res = query.exec();
    if(res) emit clientsModifies();   // 🔹 signal émis automatiquement
    return res;
}

bool ClientService::modifierClient(int id, const QString& nom, const QString& prenom,
                                   const QString& telephone, const QString& email, const QString& adresse) {
    QSqlQuery query;
    query.prepare("UPDATE CLIENTS SET NOM = :nom, PRENOM = :prenom, TELEPHONE = :telephone, "
                  "EMAIL = :email, ADRESSE = :adresse WHERE ID_CLIENTS = :id");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":email", email);
    query.bindValue(":adresse", adresse);
    query.bindValue(":id", id);

    bool res = query.exec();
    if(res) emit clientsModifies();   // 🔹 signal émis automatiquement
    return res;

    /*if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur", "Échec de la mise à jour du client : " + query.lastError().text());
        return false;
    }
    return true;*/
}



bool ClientService::supprimerClient(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM CLIENTS WHERE ID_CLIENTS = :id");
    query.bindValue(":id", id);
    bool res = query.exec();
    if(res) emit clientsModifies();   // 🔹 signal émis automatiquement
    return res;
}




Client ClientService::afficherClient(int id) {
    Client c;
    QSqlQuery query;
    query.prepare("SELECT * FROM CLIENTS WHERE ID_CLIENTS = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        c.setID_CLIENTS(query.value("ID_CLIENTS").toInt());
        c.setNom(query.value("NOM").toString());
        c.setPrenom(query.value("PRENOM").toString());
        c.setTelephone(query.value("TELEPHONE").toString());
        c.setEmail(query.value("EMAIL").toString());
        c.setAdresse(query.value("ADRESSE").toString());
    }
    return c;
}



QSqlQueryModel* ClientService::afficherTousClients() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM CLIENTS");
    return model;
}

QSqlQueryModel* ClientService::rechercherClients(const QString& nom, const QString& tel, const QString& email)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;

    QString sql = "SELECT ID_CLIENTS, NOM, PRENOM, TELEPHONE, EMAIL, ADRESSE FROM CLIENTS";

    QStringList conditions;

    if (!nom.isEmpty())
        conditions << "NOM LIKE :nom";
    if (!tel.isEmpty())
        conditions << "TELEPHONE LIKE :tel";
    if (!email.isEmpty())
        conditions << "EMAIL LIKE :email";

    if (!conditions.isEmpty())
        sql += " WHERE " + conditions.join(" AND ");

    query.prepare(sql);

    if (!nom.isEmpty())
        query.bindValue(":nom", "%" + nom + "%");
    if (!tel.isEmpty())
        query.bindValue(":tel", "%" + tel + "%");
    if (!email.isEmpty())
        query.bindValue(":email", "%" + email + "%");

    if (!query.exec()) {
        qDebug() << "Erreur lors de la recherche de clients:" << query.lastError().text();
        delete model;
        return nullptr;
    }

    model->setQuery(query);
    return model;
}



QSqlQueryModel* ClientService::trierClients(const QString& critere, const QString& ordre) {
    QSqlQueryModel* model = new QSqlQueryModel();


    QString sql = "SELECT ID_CLIENTS, NOM, PRENOM, TELEPHONE, EMAIL, ADRESSE FROM CLIENTS";

    // Pour éviter injection SQL, on valide le critere (pas de concat direct non sûr)
    QStringList validCriteria = {"ID_CLIENTS", "NOM", "PRENOM", "TELEPHONE", "EMAIL", "ADRESSE"};
    QString upperCritere = critere.toUpper();

    if (!critere.isEmpty() && (ordre == "ASC" || ordre == "DESC") && validCriteria.contains(upperCritere)) {
        sql += " ORDER BY " + upperCritere + " " + ordre;
    }

    model->setQuery(sql);

    if (model->lastError().isValid()) {
        qDebug() << "Erreur lors du tri des clients:" << model->lastError().text();
        delete model;
        return nullptr;
    }

    return model;
}


QMap<QString,int> ClientService::statistiquesClients()
{
    QMap<QString,int> stats;
    QSqlQuery query;
    if(query.exec("SELECT COUNT(*) AS total FROM CLIENTS")) {
        if(query.next()) {
            stats["Total"] = query.value("total").toInt();
        }
    } else {
        qDebug() << "Erreur SQL:" << query.lastError();
    }
    return stats;
}


/*bool ClientService::exporterClientsEnPDF(const QString &cheminFichier)
{
    QPdfWriter pdf(cheminFichier);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setPageMargins(QMarginsF(30, 30, 30, 30));

    QPainter painter(&pdf);

    QSqlQuery query("SELECT nom, prenom, telephone, ville FROM CLIENTS");

    int y = 0;
    painter.drawText(0, y+=20, "Liste des clients");

    while(query.next()) {
        QString ligne = query.value("nom").toString() + " " +
                        query.value("prenom").toString() + " | " +
                        query.value("telephone").toString() + " | " +
                        query.value("ville").toString();
        painter.drawText(0, y+=20, ligne);
    }

    painter.end();
    return true;
}*/


/*QSqlQueryModel* ClientService::clientsRecents(int n)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;

    // Récupérer les n clients avec ID_CLIENTS les plus élevés
    query.prepare("SELECT * FROM CLIENTS ORDER BY ID_CLIENTS DESC FETCH FIRST :n ROWS ONLY");
    query.bindValue(":n", n);

    if(!query.exec()) {
        qDebug() << "Erreur récupération clients récents:" << query.lastError().text();
        return nullptr;
    }

    model->setQuery(query);
    return model;
}*/


QSqlQueryModel* ClientService::clientsRecents() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(
        "SELECT * FROM (SELECT * FROM CLIENTS ORDER BY ID_CLIENTS DESC) WHERE ROWNUM <= 5"
        );
    return model;
}

QSqlQueryModel* ClientService::clientsParDomaineEmail(const QString& domaine) {
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;
    query.prepare("SELECT * FROM CLIENTS WHERE EMAIL LIKE '%' || :domaine");
    query.bindValue(":domaine", domaine);
    query.exec();
    model->setQuery(query);
    return model;
}
