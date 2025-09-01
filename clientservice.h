#ifndef CLIENTSERVICE_H
#define CLIENTSERVICE_H

#include "client.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QDebug>

class ClientService : public QObject   // ✅ Héritage QObject
{
    Q_OBJECT   // ✅ Obligatoire pour les signaux/slots

public:
    explicit ClientService(QObject *parent = nullptr);

    bool ajouterClient(const QString& nom, const QString& prenom, const QString& telephone,
                       const QString& email, const QString& adresse);

    bool modifierClient(int id, const QString& nom, const QString& prenom,
                        const QString& telephone, const QString& email, const QString& adresse);

    bool supprimerClient(int id);

    Client afficherClient(int id);

    QSqlQueryModel* afficherTousClients();

    QSqlQueryModel* rechercherClients(const QString& nom, const QString& tel, const QString& email);

    QSqlQueryModel* trierClients(const QString& critere, const QString& ordre);

    QMap<QString, int> statistiquesClients();

    int nombreTotalClients();

    //bool exporterClientsEnPDF(const QString& cheminFichier);

    // ==== Métiers utiles ====
    QSqlQueryModel* clientsRecents();                 // Clients ajoutés récemment
    QSqlQueryModel* clientsParDomaineEmail(const QString& domaine); // Clients filtrés par domaine email



signals:
    void clientsModifies();  // ✅ Signal émis après ajout/modification/suppression
};

#endif // CLIENTSERVICE_H
