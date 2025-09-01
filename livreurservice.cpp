#include "livreurservice.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QSqlError>
#include <QDebug>

livreurservice::livreurservice() {}

bool livreurservice::ajouterLivreur(const QString& nom, const QString& telephone,
                                    const QString& zone, const QString& vehicule)
{
    QSqlQuery query;
    query.prepare("INSERT INTO LIVREURS (ID_LIVREUR, NOM, TELEPHONE, ZONE, VEHICULE_AFFECTE) "
                  "VALUES (SEQ_LIVREUR.NEXTVAL, :nom, :telephone, :zone, :vehicule)");
    query.bindValue(":nom", nom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":zone", zone);
    query.bindValue(":vehicule", vehicule);
    return query.exec();
}


bool livreurservice::modifierLivreur(int id, const QString& nom, const QString& telephone,
                                     const QString& zone, const QString& vehicule)
{
    QSqlQuery query;
    query.prepare("UPDATE LIVREURS SET NOM = :nom, TELEPHONE = :telephone, ZONE = :zone, "
                  "VEHICULE_AFFECTE = :vehicule WHERE ID_LIVREUR = :id");
    query.bindValue(":nom", nom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":zone", zone);
    query.bindValue(":vehicule", vehicule);
    query.bindValue(":id", id);
    return query.exec();
}
bool livreurservice::supprimerLivreur(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM LIVREURS WHERE ID_LIVREUR = :id");  // ✅ clé correcte
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Erreur suppression livreur:" << query.lastError().text();
        return false;
    }
    return true;
}


QSqlQuery livreurservice::afficherLivreur(int id)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM LIVREURS WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id);
    query.exec();
    return query;
}

QSqlQueryModel* livreurservice::afficherTousLivreurs()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM LIVREURS");
    return model;
}

QSqlQueryModel* livreurservice::rechercherLivreurs(const QString& nom, const QString& tel, const QString& zone, const QString& vehicule)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;

    QString sql = "SELECT * FROM LIVREURS WHERE 1=1";

    if (!nom.isEmpty())
        sql += " AND NOM LIKE '%" + nom + "%'";
    if (!tel.isEmpty())
        sql += " AND TELEPHONE LIKE '%" + tel + "%'";
    if (!zone.isEmpty())
        sql += " AND ZONE LIKE '%" + zone + "%'";
    if (!vehicule.isEmpty())
        sql += " AND VEHICULE LIKE '%" + vehicule + "%'";

    query.exec(sql);
    model->setQuery(query);

    return model;
}




QSqlQueryModel* livreurservice::trierLivreurs(const QString& critere, const QString& ordre) {
    QSqlQueryModel* model = new QSqlQueryModel();

    // Colonnes disponibles dans la table LIVREURS
    QString sql = "SELECT ID_LIVREUR, NOM, TELEPHONE, ZONE, VEHICULE_AFFECTE FROM LIVREURS";

    // Liste des critères valides pour éviter l’injection SQL
    QStringList validCriteria = {"ID_LIVREUR", "NOM", "TELEPHONE", "ZONE", "VEHICULE_AFFECTE"};
    QString upperCritere = critere.toUpper();

    if (!critere.isEmpty() && (ordre == "ASC" || ordre == "DESC") && validCriteria.contains(upperCritere)) {
        sql += " ORDER BY " + upperCritere + " " + ordre;
    }

    model->setQuery(sql);

    if (model->lastError().isValid()) {
        qDebug() << "Erreur lors du tri des livreurs:" << model->lastError().text();
        delete model;
        return nullptr;
    }

    return model;
}





int livreurservice::nombreLivreursZone(const QString& zone)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM LIVREURS WHERE ZONE = :zone");
    query.bindValue(":zone", zone);
    query.exec();
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

QSqlQueryModel* livreurservice::livreursParVéhicule(const QString& vehicule)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;
    query.prepare("SELECT * FROM LIVREURS WHERE VEHICULE_AFFECTE LIKE :vehicule");
    query.bindValue(":vehicule", "%" + vehicule + "%");
    query.exec();
    model->setQuery(query);
    return model;
}


// Statistique : nombre de livreurs par zone
QMap<QString, int> livreurservice::statistiquesLivreursParZone()
{
    QMap<QString, int> stats;
    QSqlQuery query("SELECT zone, COUNT(*) AS nb FROM LIVREURS GROUP BY zone");

    while (query.next()) {
        QString zone = query.value("zone").toString();
        int nb = query.value("nb").toInt();
        stats[zone] = nb;
    }

    return stats;
}

// Export PDF : liste des livreurs
bool livreurservice::exporterLivreursEnPDF(const QString &cheminFichier)
{
    QPdfWriter pdf(cheminFichier);

    // Qt6 : définir la taille de la page avec QPageSize
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setPageMargins(QMarginsF(30, 30, 30, 30)); // marges en points

    QPainter painter(&pdf);

    int y = 0;
    painter.drawText(0, y+=20, "Liste des livreurs");

    QSqlQuery query("SELECT nom, telephone, zone, vehicule FROM LIVREURS");

    while(query.next()) {
        QString ligne = query.value("nom").toString() + " | " +
                        query.value("telephone").toString() + " | " +
                        query.value("zone").toString() + " | " +
                        query.value("vehicule").toString();
        painter.drawText(0, y+=20, ligne);
    }

    painter.end();
    return true;
}


// 🚀 Métier 1 : Livreurs aléatoires du jour
QSqlQueryModel* livreurservice::livreursAleatoires() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(
        "SELECT ID_LIVREUR, NOM, TELEPHONE, ZONE, VEHICULE_AFFECTE "
        "FROM (SELECT * FROM LIVREURS ORDER BY DBMS_RANDOM.VALUE) "
        "WHERE ROWNUM <= 3"
        );

    // 🔹 Forcer les en-têtes
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID_LIVREUR"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOM"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("TELEPHONE"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("ZONE"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("VEHICULE_AFFECTE"));

    return model;
}


// 🚀 Métier 2 : Livreurs classés par longueur de zone
QSqlQueryModel* livreurservice::livreursParLongueurZone() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT ID_LIVREUR, NOM, TELEPHONE, ZONE, VEHICULE_AFFECTE, LENGTH(ZONE) AS LONGUEUR_ZONE "
                    "FROM LIVREURS ORDER BY LONGUEUR_ZONE DESC");
    return model;
}
