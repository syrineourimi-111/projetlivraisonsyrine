#include "mainwindow.h"
#include "windowtwo.h"
#include "ui_mainwindow.h"
#include "client.h"
#include "livreur.h"
#include "clientservice.h"
#include "livreurservice.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>
#include <QInputDialog>
#include <QPdfWriter>
#include <QPainter>
#include <QString>
#include <QModelIndex>
#include <QMessageBox>
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
    QMainWindow {
        background-color: #f0f4f9; /* gris très clair */
    }
    QTableView {
        background-color: white;
        color: #002244; /* Bleu foncé pour le texte */
        gridline-color: #cccccc;
        selection-background-color: #0078d7;
        selection-color: white;
    }
    QHeaderView::section {
        background-color: #003366;
        color: white;
        padding: 5px;
        border: none;
    }
    QPushButton {
        background-color: #0055aa;
        color: white;
        border-radius: 8px;
        padding: 6px 12px;
        font-weight: bold;
    }
    QPushButton:hover {
        background-color: #0078d7;
    }
    QLabel {
        font-size: 16px;
        font-weight: bold;
        color: #003366;
    }
)");



    // modele pour clients
    model_clients = new QSqlTableModel(this);
    model_clients->setTable("CLIENTS");
    model_clients->select();
    ui->tableView_clients->setModel(model_clients);

    // modele pour livreurs
    model_livreurs = new QSqlTableModel(this);
    model_livreurs->setTable("LIVREURS");
    model_livreurs->select();
    ui->tableView_livreurs->setModel(model_livreurs);
}


void MainWindow::loadClients() {
    model_clients->select(); // recharge les données si elles ont été modifiées
}



void MainWindow::loadLivreurs() {
    model_livreurs->select(); // recharge les données si elles ont été modifiées
}
MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_pushButton_ajouter_client_clicked()
{
    bool ok;

    QString nom = QInputDialog::getText(this, "Saisie Nom", "Nom du client :", QLineEdit::Normal, "", &ok);
    if (!ok || nom.isEmpty()) return;

    QString prenom = QInputDialog::getText(this, "Saisie Prénom", "Prénom du client :", QLineEdit::Normal, "", &ok);
    if (!ok || prenom.isEmpty()) return;

    QString telephone = QInputDialog::getText(this, "Saisie Téléphone", "Téléphone du client :", QLineEdit::Normal, "", &ok);
    if (!ok || telephone.isEmpty()) return;

    QString email = QInputDialog::getText(this, "Saisie Email", "Email du client :", QLineEdit::Normal, "", &ok);
    if (!ok || email.isEmpty()) return;

    QString adresse = QInputDialog::getText(this, "Saisie Adresse", "Adresse du client :", QLineEdit::Normal, "", &ok);
    if (!ok || adresse.isEmpty()) return;


    ClientService cs;
    if (cs.ajouterClient(nom, prenom, telephone, email, adresse)) {
        qDebug() << "Client ajouté avec succès.";
        loadClients(); // Recharge le tableau
    } else {
        qDebug() << "Erreur lors de l'ajout du client.";
    }
}


void MainWindow::on_pushButton_ajouter_livreur_clicked()
{
    bool ok;

    QString nom = QInputDialog::getText(this, "Saisie Nom", "Nom du livreur :", QLineEdit::Normal, "", &ok);
    if (!ok || nom.isEmpty()) return;

    QString telephone = QInputDialog::getText(this, "Saisie Téléphone", "Téléphone du livreur :", QLineEdit::Normal, "", &ok);
    if (!ok || telephone.isEmpty()) return;

    QString zone = QInputDialog::getText(this, "Saisie Zone", "Zone du livreur :", QLineEdit::Normal, "", &ok);
    if (!ok || zone.isEmpty()) return;

    QString vehicule = QInputDialog::getText(this, "Saisie Vehicule", "Vehicule:", QLineEdit::Normal, "", &ok);
    if (!ok || vehicule.isEmpty()) return;


    livreurservice ls;
    if (ls.ajouterLivreur(nom, telephone, zone, vehicule)) {
        qDebug() << "Livreur ajouté avec succès.";
        loadLivreurs(); // Recharge le tableau des livreurs
    } else {
        qDebug() << "Erreur lors de l'ajout du livreur.";
    }
}


void MainWindow::on_pushButton_modifier_client_clicked() {
    // Vérifier qu'une ligne est sélectionnée
    QModelIndex index = ui->tableView_clients->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Modification", "Veuillez sélectionner un client à modifier.");
        return;
    }

    // Récupérer l'ID ou la clé du client (ici on suppose qu'il y a une colonne 'id_client')
    int row = index.row();
    int id = model_clients->data(model_clients->index(row, 0)).toInt(); // Colonne 0 = ID

    QString nom       = model_clients->data(model_clients->index(row, 1)).toString();
    QString prenom    = model_clients->data(model_clients->index(row, 2)).toString();
    QString telephone = model_clients->data(model_clients->index(row, 3)).toString();
    QString email     = model_clients->data(model_clients->index(row, 4)).toString();
    QString adresse   = model_clients->data(model_clients->index(row, 5)).toString();

    bool ok;
    nom = QInputDialog::getText(this, "Modifier Nom", "Nom :", QLineEdit::Normal, nom, &ok);
    if (!ok) return;

    prenom = QInputDialog::getText(this, "Modifier Prénom", "Prénom :", QLineEdit::Normal, prenom, &ok);
    if (!ok) return;

    telephone = QInputDialog::getText(this, "Modifier Téléphone", "Téléphone :", QLineEdit::Normal, telephone, &ok);
    if (!ok) return;

    email = QInputDialog::getText(this, "Modifier Email", "Email :", QLineEdit::Normal, email, &ok);
    if (!ok) return;

    adresse = QInputDialog::getText(this, "Modifier Adresse", "Adresse :", QLineEdit::Normal, adresse, &ok);
    if (!ok) return;


    ClientService cs;
    if (cs.modifierClient(id, nom, prenom, telephone, email, adresse)) {
        QMessageBox::information(this, "Succès", "Client modifié avec succès.");
        loadClients(); // Recharge la table
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la modification du client.");
    }
}

void MainWindow::on_pushButton_modifier_livreur_clicked()
{

    QModelIndex index = ui->tableView_livreurs->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Modification", "Veuillez sélectionner un livreur à modifier.");
        return;
    }


    int id = model_livreurs->data(model_livreurs->index(index.row(), 0)).toInt();


    bool ok;
    QString nom = QInputDialog::getText(this, "Modifier Nom", "Nom :",
                                        QLineEdit::Normal,
                                        model_livreurs->data(model_livreurs->index(index.row(), 1)).toString(),
                                        &ok);
    if (!ok || nom.isEmpty()) return;

    QString telephone = QInputDialog::getText(this, "Modifier Téléphone", "Téléphone :",
                                              QLineEdit::Normal,
                                              model_livreurs->data(model_livreurs->index(index.row(), 2)).toString(),
                                              &ok);
    if (!ok || telephone.isEmpty()) return;

    QString zone = QInputDialog::getText(this, "Modifier Zone", "Zone :",
                                         QLineEdit::Normal,
                                         model_livreurs->data(model_livreurs->index(index.row(), 3)).toString(),
                                         &ok);
    if (!ok || zone.isEmpty()) return;

    QString vehicule = QInputDialog::getText(this, "Modifier Véhicule", "Véhicule :",
                                             QLineEdit::Normal,
                                             model_livreurs->data(model_livreurs->index(index.row(), 4)).toString(),
                                             &ok);
    if (!ok || vehicule.isEmpty()) return;


    livreurservice ls;
    if (ls.modifierLivreur(id, nom, telephone, zone, vehicule)) {
        QMessageBox::information(this, "Modification", "Livreur modifié avec succès.");
        loadLivreurs(); // recharge la table
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la modification du livreur.");
    }
}




void MainWindow::on_pushButton_supprimer_client_clicked()
{
    QModelIndexList selectedRows = ui->tableView_clients->selectionModel()->selectedRows();

    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Suppression client", "Veuillez sélectionner un client à supprimer.");
        return;
    }

    int idClient = selectedRows.first().data().toInt();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmer suppression",
                                                              "Voulez-vous vraiment supprimer ce client ?",
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        ClientService cs;
        bool success = cs.supprimerClient(idClient);
        if (success) {
            QMessageBox::information(this, "Succès", "Client supprimé avec succès.");
            model_clients->select();
        } else {
            QMessageBox::critical(this, "Erreur", "La suppression a échoué.");
        }
    }
}


void MainWindow::on_pushButton_supprimer_livreur_clicked()
{
    QModelIndexList selectedRows = ui->tableView_livreurs->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Suppression livreur", "Veuillez sélectionner un livreur à supprimer.");
        return;
    }

    int row = selectedRows.first().row();


    int idLivreur = model_livreurs->data(
                                      model_livreurs->index(row, model_livreurs->fieldIndex("ID_LIVREUR"))
                                      ).toInt();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Confirmer suppression",
        QString("Voulez-vous vraiment supprimer le livreur ID %1 ?").arg(idLivreur),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        livreurservice ls;
        if (ls.supprimerLivreur(idLivreur)) {
            QMessageBox::information(this, "Succès", "Livreur supprimé avec succès.");
            model_livreurs->select(); // refresh
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la suppression. Vérifiez les logs.");
        }
    }
}

void MainWindow::on_pushButton_rechercher_client_clicked()
{
    QString nom = ui->lineEdit_nom_recherche->text();
    QString tel = ui->lineEdit_tel_recherche->text();
    QString email = ui->lineEdit_email_recherche->text();

    ClientService service;
    QSqlQueryModel* model = service.rechercherClients(nom, tel, email);

    ui->tableView_clients->setModel(model);
}



void MainWindow::on_pushButton_rechercher_livreur_clicked()
{
    QString nom = ui->lineEdit_nom_recherche_livreur->text();
    QString tel = ui->lineEdit_tel_recherche_livreur->text();
    QString zone = ui->lineEdit_zone_recherche_livreur->text();
    QString vehicule = ui->lineEdit_vehicule_recherche_livreur->text();

    livreurservice service;
    QSqlQueryModel* model = service.rechercherLivreurs(nom, tel, zone, vehicule);

    ui->tableView_livreurs->setModel(model);
}





void MainWindow::on_pushButton_retour_clients_clicked()
{
    QSqlQueryModel* model = new QSqlQueryModel(this);
    model->setQuery("SELECT * FROM CLIENTS");
    model->setHeaderData(0, Qt::Horizontal, tr("ID_CLIENTS"));
    model->setHeaderData(1, Qt::Horizontal, tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, tr("Téléphone"));
    model->setHeaderData(4, Qt::Horizontal, tr("Email"));
    model->setHeaderData(5, Qt::Horizontal, tr("Adresse"));

    ui->tableView_clients->setModel(model);
}


void MainWindow::on_pushButton_retour_livreurs_clicked()
{
    QSqlQueryModel* model = new QSqlQueryModel(this);
    model->setQuery("SELECT * FROM LIVREURS");
    model->setHeaderData(0, Qt::Horizontal, tr("ID_LIVREUR"));
    model->setHeaderData(1, Qt::Horizontal, tr("NOM"));
    model->setHeaderData(2, Qt::Horizontal, tr("TELEPHONE"));
    model->setHeaderData(3, Qt::Horizontal, tr("ZONE"));
    model->setHeaderData(4, Qt::Horizontal, tr("VEHICULE_AFFECTE"));

    ui->tableView_livreurs->setModel(model);
}

void MainWindow::on_pushButton_trier_client_clicked()
{
    QString critere = ui->comboBox_tri_critere->currentText();
    QString ordre = ui->comboBox_tri_ordre->currentText();      // asc wala desc

    ClientService service;
    QSqlQueryModel* model = service.trierClients(critere, ordre);

    if (model != nullptr)
        ui->tableView_clients->setModel(model);
    else
        qDebug() << "Erreur lors du tri des clients";
}


void MainWindow::on_pushButton_trier_livreur_clicked()
{

    QString critere = ui->comboBox_tri_critere_livreur->currentText();
    QString ordre   = ui->comboBox_tri_ordre_livreur->currentText();   // kif kif asc wala desc

    livreurservice service;
    QSqlQueryModel* model = service.trierLivreurs(critere, ordre);

    if (model != nullptr)
        ui->tableView_livreurs->setModel(model);
    else
        qDebug() << "Erreur lors du tri des livreurs";
}



void MainWindow::on_pushButton_windowTwo_clicked()
{
    WindowTwo* statsWindow = new WindowTwo(this);
    statsWindow->setWindowTitle("Statistiques & PDF");
    statsWindow->resize(700, 500);
    statsWindow->show();
}




void MainWindow::on_pushButton_clients_recents_clicked() {
    ClientService cs;
    QSqlQueryModel* model = cs.clientsRecents();
    ui->tableView_clients->setModel(model);
}


void MainWindow::on_pushButton_clients_par_domaine_clicked() {
    bool ok;
    QString domaine = QInputDialog::getText(this,"Filtrer par domaine","Domaine email (ex: gmail.com) :",QLineEdit::Normal,"",&ok);
    if(ok && !domaine.isEmpty()){
        ClientService cs;
        QSqlQueryModel* model = cs.clientsParDomaineEmail(domaine);
        ui->tableView_clients->setModel(model);
    }
}


/*

// 📌 Livreurs engagés (complétude des informations)
void MainWindow::on_pushButton_livreursEngages_clicked() {
    QSqlQueryModel* model = new QSqlQueryModel(this);

    model->setQuery(R"(
        SELECT ID_LIVREUR, NOM, TELEPHONE, ZONE, VEHICULE,
               (CASE WHEN NOM IS NOT NULL AND NOM<>'' THEN 1 ELSE 0 END +
                CASE WHEN TELEPHONE IS NOT NULL AND TELEPHONE<>'' THEN 1 ELSE 0 END +
                CASE WHEN ZONE IS NOT NULL AND ZONE<>'' THEN 1 ELSE 0 END +
                CASE WHEN VEHICULE IS NOT NULL AND VEHICULE<>'' THEN 1 ELSE 0 END
               ) AS COMPLETUDE
        FROM LIVREURS
        ORDER BY COMPLETUDE ASC
    )");

    model->setHeaderData(0, Qt::Horizontal, "ID_LIVREUR");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Téléphone");
    model->setHeaderData(3, Qt::Horizontal, "Zone");
    model->setHeaderData(4, Qt::Horizontal, "Véhicule");
    model->setHeaderData(5, Qt::Horizontal, "Complétude");

    ui->tableView_livreurs->setModel(model);
}


// 📌 Livreurs polyvalents (diversité / longueur totale des infos)
void MainWindow::on_pushButton_livreursPolyvalents_clicked() {
    QSqlQueryModel* model = new QSqlQueryModel(this);

    model->setQuery(R"(
        SELECT ID_LIVREUR, NOM, TELEPHONE, ZONE, VEHICULE,
               LENGTH(NOM || TELEPHONE || ZONE || VEHICULE) AS POLYVALENCE
        FROM LIVREURS
        ORDER BY POLYVALENCE DESC
    )");

    model->setHeaderData(0, Qt::Horizontal, "ID_LIVREUR");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Téléphone");
    model->setHeaderData(3, Qt::Horizontal, "Zone");
    model->setHeaderData(4, Qt::Horizontal, "Véhicule");
    model->setHeaderData(5, Qt::Horizontal, "Polyvalence");

    ui->tableView_livreurs->setModel(model);
}

*/



void MainWindow::on_pushButton_livreursAleatoires_clicked() {
    livreurservice ls;
    QSqlQueryModel* model = ls.livreursAleatoires();
    ui->tableView_livreurs->setModel(model);
}

void MainWindow::on_pushButton_livreursParLongueurZone_clicked() {
    livreurservice service;
    QSqlQueryModel* model = service.livreursParLongueurZone();
    ui->tableView_livreurs->setModel(model);
}

