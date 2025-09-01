#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QInputDialog>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    //QSqlTableModel *model;
    QSqlTableModel *model_clients;
    QSqlTableModel *model_livreurs;

    void loadClients();
    void loadLivreurs();


    void afficherStatistiquesClients();
    void afficherStatistiquesLivreurs();

    void genererPDFClients();
    void genererPDFLivreurs();

private slots:
    void on_pushButton_ajouter_client_clicked();
    void on_pushButton_ajouter_livreur_clicked();
    void on_pushButton_modifier_client_clicked();
    void on_pushButton_modifier_livreur_clicked();
    void on_pushButton_supprimer_client_clicked();
    void on_pushButton_supprimer_livreur_clicked();
    void on_pushButton_rechercher_client_clicked();
    void on_pushButton_retour_clients_clicked();
    void on_pushButton_retour_livreurs_clicked();
    void on_pushButton_trier_client_clicked();
    void on_pushButton_rechercher_livreur_clicked();
    void on_pushButton_trier_livreur_clicked();
    void on_pushButton_windowTwo_clicked();

    void on_pushButton_clients_recents_clicked();
    void on_pushButton_clients_par_domaine_clicked();

    /*
    void on_pushButton_livreursEngages_clicked();
    void on_pushButton_livreursPolyvalents_clicked();*/

    void on_pushButton_livreursAleatoires_clicked();
    void on_pushButton_livreursParLongueurZone_clicked();

};
#endif // MAINWINDOW_H
