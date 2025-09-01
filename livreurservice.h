#ifndef LIVREURSERVICE_H
#define LIVREURSERVICE_H


#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>

class livreurservice
{
public:
    livreurservice();
    QSqlQuery afficherLivreur(int id);
    QSqlQueryModel* afficherTousLivreurs();
    int nombreLivreursZone(const QString& zone);
    QMap<QString, int> statistiquesLivreursParZone();
    QSqlQueryModel* livreursParVéhicule(const QString& vehicule);
    QSqlQueryModel* rechercherLivreurs(const QString& nom, const QString& tel, const QString& zone, const QString& vehicule);
    QSqlQueryModel* trierLivreurs(const QString& critere, const QString& ordre);
    bool exporterLivreursEnPDF(const QString& cheminFichier);

    bool ajouterLivreur(const QString& nom, const QString& telephone,
                        const QString& zone, const QString& vehicule);
    bool modifierLivreur(int id, const QString& nom, const QString& telephone,
                         const QString& zone, const QString& vehicule);
    bool supprimerLivreur(int id);

    // 🚀 Nouveaux métiers
    QSqlQueryModel* livreursAleatoires();
    QSqlQueryModel* livreursParLongueurZone();


};

#endif // LIVREURSERVICE_H
