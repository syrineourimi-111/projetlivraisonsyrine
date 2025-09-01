#include "database.h"

Database::Database()
{
    // Par défaut : rien de spécial
}

bool Database::createConnection()
{
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("livraison"); // ton DSN Oracle déjà configuré
    db.setUserName("syrine");    // ton user Oracle
    db.setPassword("123"); // ton mot de passe Oracle

    if (!db.open()) {
        qDebug() << "Erreur connexion DB:" << db.lastError().text();
        return false;
    }

    qDebug() << "Connexion Oracle réussie!";
    return true;
}
