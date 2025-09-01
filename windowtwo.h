#ifndef WINDOWTWO_H
#define WINDOWTWO_H

#include <QWidget>
#include <QMainWindow>

#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include "clientservice.h"     // <-- inclure le header de Client
#include "livreurservice.h"

namespace Ui {
class WindowTwo;
}

class WindowTwo : public QMainWindow
{
    Q_OBJECT

public:
    explicit WindowTwo(QWidget *parent = nullptr);
    ~WindowTwo();

private slots:
    void on_btn_refresh_stats_clicked();
    void on_pushButton_export_pdf_clicked();

    void on_WindowTwo_iconSizeChanged(const QSize &iconSize);



private:
    Ui::WindowTwo *ui;  // <-- corrigé ici
    ClientService Clientservice;
    livreurservice Livreurservice;

    QChartView *chartView;

    void afficherStats();
    void exporterPDF(const QString &cheminFichier);

    void updateLabels();
    void updateChart();
    //void on_pushButton_clientsRecents_clicked();
};

#endif // WINDOWTWO_H
