#include "database.h"
#include "mainwindow.h"
#include <QApplication>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QDebug>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Database db;   // ✅ Créer un objet Database
    if (!db.createConnection()) {   // ✅ Appeler via l’objet, PAS la classe
        return -1; // stop si pas de connexion
    }

    MainWindow w;
    w.show();
    return a.exec();
}
