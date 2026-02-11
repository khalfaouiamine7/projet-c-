#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "commande.h"
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>


#include <QPrinter>
#include <QTextDocument>
#include <QFileDialog>
#include <QMessageBox>


using namespace QtCharts;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);



    // Créer le modèle unique
        model = new QSqlQueryModel(this);

        // Charger les données initiales avec Badge calculé
        QString queryStr = QString(
            "SELECT ID, Nom, Prenom, Mail, Adresse, Telephone, Ville, Argent, ModeDePaiment, "
            "CASE WHEN Argent < 500 THEN 'Standard' "
            "WHEN Argent <= 1000 THEN 'Fidèle' "
            "ELSE 'VIP' END AS Badge "
            "FROM TABLE4"
        );
        model->setQuery(queryStr);

        if (model->lastError().isValid())
            qDebug() << "Erreur SQL initial:" << model->lastError().text();

        ui->tableView->setModel(model);

        // Connects
        connect(ui->tableView, &QTableView::clicked, this, &MainWindow::on_tableView_clicked);
        connect(ui->buttonRechercher, &QPushButton::clicked, this, &MainWindow::on_btnRechercher_clicked);

        ui->comboBox_25->addItem("Nom");
        ui->comboBox_25->addItem("Prenom");
        ui->comboBox_25->addItem("Adresse");
        //connect(ui->comboBox_25, SIGNAL(currentIndexChanged(int)), this, SLOT(sortcommandes()));
        connect(ui->btnSort, &QPushButton::clicked, this, &MainWindow::on_btnSort_clicked);



}

// Add button clicked
void MainWindow::on_btnAjouter_clicked()
{
    int id = ui->lineEditID->text().toInt();
    QString nom = ui->lineEditNom->text();
    QString prenom = ui->lineEditPrenom->text();
    QString mail = ui->lineEditMail->text();
    QString adresse = ui->lineEditAdresse->text();
    QString telephone = ui->lineEditTelephone->text();
    QString ville = ui->lineEditVille->text();
    QString argent = ui->lineEditArgent->text();
    QString modedepaiement = ui->lineEditModePaiement->text();

    commande e(id, nom, prenom, mail, adresse, telephone, ville, argent, modedepaiement);

    if (e.ajouter()) {
        QMessageBox::information(this, "Ajout", "commande added successfully!");
        ui->tableView->setModel(e.afficher());
    } else {
        QMessageBox::critical(this, "Erreur", "Failed to add commande");
    }
}

// Delete button clicked
void MainWindow::on_btnSupprimer_clicked()
{
    int id = ui->lineEditID->text().toInt();
    commande e;
    if (e.supprimer(id)) {
        QMessageBox::information(this, "Suppression", "commande deleted successfully!");
        ui->tableView->setModel(e.afficher());
    } else {
        QMessageBox::critical(this, "Erreur", "Failed to delete commande");
    }
}

// Update button clicked
#include <QDebug>  // Make sure this is included at the top of your cpp file

void MainWindow::on_btnModifier_clicked()
{
    qDebug() << "Modifier button clicked";

    int id = ui->lineEditID->text().toInt();
    QString nom = ui->lineEditNom->text();
    QString prenom = ui->lineEditPrenom->text();
    QString mail = ui->lineEditMail->text();
    QString adresse = ui->lineEditAdresse->text();
    QString telephone = ui->lineEditTelephone->text();
    QString ville = ui->lineEditVille->text();
    QString argent = ui->lineEditArgent->text();
    QString modedepaiement = ui->lineEditModePaiement->text();

    qDebug() << "Collected input values:";
    qDebug() << "ID:" << id;
    qDebug() << "Nom:" << nom;
    qDebug() << "Prenom:" << prenom;
    qDebug() << "Mail:" << mail;
    qDebug() << "Adresse:" << adresse;
    qDebug() << "Telephone:" << telephone;
    qDebug() << "Ville:" << ville;
    qDebug() << "Argent:" << argent;
    qDebug() << "ModeDePaiement:" << modedepaiement;

    commande e(id, nom, prenom, mail, adresse, telephone, ville, argent, modedepaiement);

    bool success = e.modifier();
    qDebug() << "Modifier() returned:" << success;

    if (success) {
        QMessageBox::information(this, "Modification", "commande updated successfully!");
        ui->tableView->setModel(e.afficher());
        qDebug() << "Table view updated successfully.";
    } else {
        QMessageBox::critical(this, "Erreur", "Failed to update commande");
        qDebug() << "Failed to update commande!";
    }
}

// Destructor implementation
MainWindow::~MainWindow()
{
    delete ui; // Important! Delete the UI pointer to avoid memory leaks
}


void MainWindow::on_tableView_clicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    int row = index.row();
    QAbstractItemModel *model = ui->tableView->model();

    // Fill lineEdits with data from the selected row
    ui->lineEditID->setText(model->index(row, 0).data().toString());
    ui->lineEditNom->setText(model->index(row, 1).data().toString());
    ui->lineEditPrenom->setText(model->index(row, 2).data().toString());
    ui->lineEditMail->setText(model->index(row, 3).data().toString());
    ui->lineEditAdresse->setText(model->index(row, 4).data().toString());
    ui->lineEditTelephone->setText(model->index(row, 5).data().toString());
    ui->lineEditVille->setText(model->index(row, 6).data().toString());
    ui->lineEditArgent->setText(model->index(row, 7).data().toString());
    ui->lineEditModePaiement->setText(model->index(row, 8).data().toString());

    qDebug() << "Selected row:" << row;
}


void MainWindow::on_btnRechercher_clicked()
{
    QString searchText = ui->line_recherche->text();

    QString queryStr = QString(
        "SELECT ID, Nom, Prenom, Mail, Adresse, Telephone, Ville, Argent, ModeDePaiment, "
        "CASE WHEN Argent < 500 THEN 'Standard' "
        "WHEN Argent <= 1000 THEN 'Fidèle' "
        "ELSE 'VIP' END AS Badge "
        "FROM TABLE4 WHERE Prenom LIKE '%1%'"
    ).arg(searchText + "%");

    model->setQuery(queryStr);

    if (model->lastError().isValid())
        qDebug() << "Erreur SQL recherche:" << model->lastError().text();

    ui->tableView->setModel(model);
}



void MainWindow::on_pushButtonStatistiques_2_clicked()
{
    int nbStandard = 0;
    int nbFidele = 0;
    int nbVIP = 0;

    QSqlQuery query("SELECT Argent FROM TABLE4"); // Récupère toutes les valeurs
    while (query.next()) {
        int argent = query.value(0).toInt();

        if (argent < 500)
            nbStandard++;
        else if (argent <= 1000)
            nbFidele++;
        else
            nbVIP++;
    }

    qDebug() << "Standard:" << nbStandard << "Fidele:" << nbFidele << "VIP:" << nbVIP;

    // Créer le series du pie chart
    QPieSeries *series = new QPieSeries();
    series->append("Standard", nbStandard);
    series->append("Fidele", nbFidele);
    series->append("VIP", nbVIP);

    // Optionnel: mettre un pourcentage sur les slices
    for (auto slice : series->slices()) {
        slice->setLabel(QString("%1 (%2)").arg(slice->label()).arg(slice->value()));
        slice->setLabelVisible(true);
    }

    // Créer le chart
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des employés selon Argent");
    chart->legend()->setAlignment(Qt::AlignRight);

    // Créer la vue du chart et l’afficher dans une nouvelle fenêtre
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Créer une fenêtre pour afficher le chart
    QWidget *chartWindow = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(chartWindow);
    layout->addWidget(chartView);
    chartWindow->setLayout(layout);
    chartWindow->setWindowTitle("Statistiques Argent");
    chartWindow->resize(500, 400);
    chartWindow->show();
}









void MainWindow::on_export_pdf_2_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter PDF", "", "*.pdf");
    if (fileName.isEmpty()) return;

    if (!fileName.endsWith(".pdf")) fileName += ".pdf";

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QTextDocument doc;

    // Générer le contenu HTML avec couleurs
    QString html = "<h2 style='color:blue;'>Liste des commandes</h2>";
    html += "<table border='1' cellspacing='0' cellpadding='4'>";
    html += "<tr style='background-color:lightgray; color:black;'>"
            "<th>ID</th><th>Nom</th><th>Prenom</th><th>Mail</th>"
            "<th>Adresse</th><th>Telephone</th><th>Ville</th>"
            "<th>Argent</th><th>ModeDePaiement</th><th>Badge</th></tr>";

    QSqlQueryModel *model = Etmp.afficher();  // récupère les données actuelles

    for (int row = 0; row < model->rowCount(); ++row) {
        html += "<tr>";
        for (int col = 0; col < model->columnCount(); ++col) {
            QString color = "";
            if (col == 9) { // Badge
                QString badge = model->index(row, col).data().toString();
                if (badge == "VIP") color = "style='color:red; font-weight:bold;'";
                else if (badge == "Fidèle") color = "style='color:green;'";
                else color = "style='color:gray;'";
            }
            html += "<td " + color + ">" + model->index(row, col).data().toString() + "</td>";
        }
        html += "</tr>";
    }
    html += "</table>";

    doc.setHtml(html);
    doc.print(&printer);

    QMessageBox::information(this, "PDF Exporté", "Le fichier PDF a été généré avec succès !");
}
void MainWindow::on_btnSort_clicked()
{
    QString orderBy;
    QString selectedText = ui->comboBox_25->currentText();

    if (selectedText == "Nom") orderBy = "Nom";
    else if (selectedText == "Prenom") orderBy = "Prenom";
    else if (selectedText == "Adresse") orderBy = "Adresse";  // ⚡ sort by Adresse now
    else orderBy = "ID"; // fallback

    QString queryStr = QString(
        "SELECT ID, Nom, Prenom, Mail, Adresse, Telephone, Ville, Argent, MODEDEPAIMENT, "
        "CASE WHEN TO_NUMBER(Argent) < 500 THEN 'Standard' "
        "WHEN TO_NUMBER(Argent) <= 1000 THEN 'Fidèle' "
        "ELSE 'VIP' END AS Badge "
        "FROM TABLE4 "
        "ORDER BY %1 ASC"
    ).arg(orderBy);

    QSqlQueryModel *model = Etmp.afficher(); // your original model
    model->setQuery(queryStr);

    if (model->lastError().isValid())
        qDebug() << "SQL Sort Error:" << model->lastError().text();

    ui->tableView->setModel(model);

    qDebug() << "Sorting by:" << selectedText << "-> SQL Query:" << queryStr;
}
