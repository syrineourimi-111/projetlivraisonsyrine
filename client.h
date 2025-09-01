#ifndef CLIENT_H
#define CLIENT_H

#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QDebug>

class Client
{
private:
    int ID_CLIENTS;
    QString nom, prenom, telephone, email, adresse;

public:
    Client();
    Client(int ID_CLIENTS, const QString& nom, const QString& prenom, const QString& telephone,
           const QString& email, const QString& adresse);

    // Getters
    int getID_CLIENTS() const;
    QString getNom() const;
    QString getPrenom() const;
    QString getTelephone() const;
    QString getEmail() const;
    QString getAdresse() const;

    // Setters
    void setID_CLIENTS(int value);
    void setNom(const QString& value);
    void setPrenom(const QString& value);
    void setTelephone(const QString& value);
    void setEmail(const QString& value);
    void setAdresse(const QString& value);

    void loadClients();

    /*
    bool ajouterClient(const QString& nom, const QString& prenom, const QString& telephone,
                       const QString& email, const QString& adresse);
    bool modifierClient(int ID_CLIENTS, const QString& nom, const QString& prenom,
                        const QString& telephone, const QString& email, const QString& adresse);
    bool supprimerClient();
    */
};


#endif
