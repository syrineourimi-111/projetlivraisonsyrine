#include "windowtwo.h"
#include "ui_windowtwo.h"
#include "livreur.h"
#include "livreurservice.h"
#include <QSqlQuery>
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QMessageBox>
#include <QDebug>
#include <QPageSize>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>


#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

QT_USE_NAMESPACE

WindowTwo::WindowTwo(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::WindowTwo)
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



    updateLabels();
    updateChart();
}


WindowTwo::~WindowTwo()
{
    delete ui;
}


void WindowTwo::afficherStats()
{

    QSqlQuery queryClients("SELECT COUNT(*) FROM CLIENTS");
    if(queryClients.next())
        ui->label_total_clients->setText(QString("Nombre Clients: %1").arg(queryClients.value(0).toInt()));


    QSqlQuery queryLivreurs("SELECT COUNT(*) FROM LIVREURS");
    if(queryLivreurs.next())
        ui->label_total_livreurs->setText(QString("Nombre Livreurs: %1").arg(queryLivreurs.value(0).toInt()));
}


void WindowTwo::on_btn_refresh_stats_clicked()
{
    updateLabels();
    updateChart();
}

void WindowTwo::on_pushButton_export_pdf_clicked()
{
    QString chemin = QFileDialog::getSaveFileName(this, "Exporter PDF", "", "*.pdf");
    if (!chemin.isEmpty()) {
        exporterPDF(chemin);
    }
}








void WindowTwo::exporterPDF(const QString &chemin)
{
    if (chemin.isEmpty()) return;

    QPdfWriter writer(chemin);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setPageMargins(QMargins(40, 40, 40, 40));

    QPainter painter(&writer);
    painter.setRenderHint(QPainter::Antialiasing);

    int pageWidth = writer.width();
    int pageHeight = writer.height();
    int margin = 50;
    int spacing = 20; // espacement général
    int y = margin;

    // --- TITRE ---
    QFont titreFont("Arial", 28, QFont::Bold);
    painter.setFont(titreFont);
    QFontMetrics fmTitre(titreFont);
    QString titreText = "Statistiques Clients et Livreurs";
    painter.drawText(margin, y + fmTitre.ascent(), titreText); // baseline
    y += fmTitre.lineSpacing() + 40; // espace après titre

    // --- GRAPHIQUE ---
    QChartView *chartView = ui->chartView_stats;
    if (chartView && chartView->chart()) {
        QPixmap chartPix = chartView->grab();
        int maxWidth = (pageWidth - 2*margin) * 0.9; // graphique plus large
        int newHeight = chartPix.height() * maxWidth / chartPix.width();
        int xChart = (pageWidth - maxWidth) / 2; // centré horizontalement

        // Nouvelle page si dépassement
        if (y + newHeight > pageHeight - margin - 100) {
            writer.newPage();
            y = margin;
        }

        painter.drawPixmap(xChart, y, maxWidth, newHeight, chartPix);

        // --- ajustement pour totaux ---
        int yGraphBottom = y + newHeight; // fin du graphique
        y = yGraphBottom + spacing; // commencer totaux un peu plus bas
    }

    // --- TOTAUX ---
    int totalClients = 0, totalLivreurs = 0;
    QSqlQuery qClients("SELECT COUNT(*) FROM clients");
    if (qClients.next()) totalClients = qClients.value(0).toInt();
    QSqlQuery qLivreurs("SELECT COUNT(*) FROM livreurs");
    if (qLivreurs.next()) totalLivreurs = qLivreurs.value(0).toInt();

    QFont infoFont("Arial", 18);
    painter.setFont(infoFont);
    QFontMetrics fmInfo(infoFont);

    QString clientText = QString("Nombre de clients : %1").arg(totalClients);
    QString livreurText = QString("Nombre de livreurs : %1").arg(totalLivreurs);

    int yClients = y + 60; // clients 60px sous le graphique
    painter.drawText(margin, yClients + fmInfo.ascent(), clientText);

    int yLivreurs = yClients + fmInfo.lineSpacing() + 40; // 40px sous clients
    painter.drawText(margin, yLivreurs + fmInfo.ascent(), livreurText);

    // --- FOOTER ---
    QFont footerFont("Arial", 14, QFont::StyleItalic);
    painter.setFont(footerFont);
    QFontMetrics fmFooter(footerFont);
    int footerY = pageHeight - margin - fmFooter.descent(); // placer dans la page
    QString footerText = QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm")
                         + " - Rapport généré automatiquement";
    painter.drawText(margin, footerY, footerText);

    painter.end();
    qDebug() << "PDF exporté avec succès vers :" << chemin;
}












void WindowTwo::on_WindowTwo_iconSizeChanged(const QSize &iconSize)
{

}


void WindowTwo::updateChart()
{

    int totalClients = 0;
    QSqlQuery queryClients;
    if(queryClients.exec("SELECT COUNT(*) FROM clients")) {
        if(queryClients.next())
            totalClients = queryClients.value(0).toInt();
    } else {
        qDebug() << "Erreur SQL Clients:" << queryClients.lastError().text();
    }


    int totalLivreurs = 0;
    QSqlQuery queryLivreurs;
    if(queryLivreurs.exec("SELECT COUNT(*) FROM livreurs")) {
        if(queryLivreurs.next())
            totalLivreurs = queryLivreurs.value(0).toInt();
    } else {
        qDebug() << "Erreur SQL Livreurs:" << queryLivreurs.lastError().text();
    }


    QBarSet *setClients  = new QBarSet("Clients");
    QBarSet *setLivreurs = new QBarSet("Livreurs");

    *setClients  << totalClients;
    *setLivreurs << totalLivreurs;


    QBarSeries *series = new QBarSeries();
    series->append(setClients);
    series->append(setLivreurs);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Nombre total de Clients et Livreurs");
    chart->setAnimationOptions(QChart::SeriesAnimations);


    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(QStringList() << "Total");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);


    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Nombre");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);


    ui->chartView_stats->setChart(chart);
    ui->chartView_stats->setRenderHint(QPainter::Antialiasing);
}




void WindowTwo::updateLabels()
{

    QSqlQuery queryClients;
    int totalClients = 0;
    if(queryClients.exec("SELECT COUNT(*) FROM clients") && queryClients.next())
        totalClients = queryClients.value(0).toInt();
    ui->label_total_clients->setText("Nombre Clients : " + QString::number(totalClients));

    QSqlQuery queryLivreurs;
    int totalLivreurs = 0;
    if(queryLivreurs.exec("SELECT COUNT(*) FROM livreurs") && queryLivreurs.next())
        totalLivreurs = queryLivreurs.value(0).toInt();
    ui->label_total_livreurs->setText("Nombre Livreurs : " + QString::number(totalLivreurs));

    qDebug() << "Nombre Clients:" << totalClients << "| Nombre Livreurs:" << totalLivreurs;
}


