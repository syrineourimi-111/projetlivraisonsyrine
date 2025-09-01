#ifndef DATABASE_H
#define DATABASE_H

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QDebug>

class Database
{
public:
    Database();  // constructeur
    bool createConnection();  // méthode NON statique

private:
    QSqlDatabase db;
};

#endif // DATABASE_H
