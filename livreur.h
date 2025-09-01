#ifndef LIVREUR_H
#define LIVREUR_H


#include <QString>

class livreur
{
public:
    livreur();
    livreur(int id, const QString& nom, const QString& telephone,
            const QString& zone, const QString& vehicule);

    int getId() const;
    QString getNom() const;
    QString getTelephone() const;
    QString getZone() const;
    QString getVehicule() const;

    void setId(int id);
    void setNom(const QString& nom);
    void setTelephone(const QString& telephone);
    void setZone(const QString& zone);
    void setVehicule(const QString& vehicule);
    void loadLivreurs();
    /*bool ajouterLivreur(const QString& nom, const QString& telephone,
                        const QString& zone, const QString& vehicule);
    bool modifierLivreur(int id, const QString& nom, const QString& telephone,
                         const QString& zone, const QString& vehicule);
    bool supprimerLivreur();*/

private:
    int id;
    QString nom;
    QString telephone;
    QString zone;
    QString vehicule;
};

#endif // LIVREUR_H
