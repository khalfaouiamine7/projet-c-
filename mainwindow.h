#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QSqlTableModel>
#include <QListWidget>
#include <QMainWindow>
/*#include <Qt3DCore/QEntity>
#include <Qt3DCore/QComponent>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DCore/QTransform>*/

#include <QAction>  // Inclure QAction pour les actions de la barre d'outils

#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

#include "commande.h"
#include <QComboBox>
#include<QTableView>
#include<QStackedWidget>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void sortcommandes();

    void resetTable();

private slots:
   void on_btnAjouter_clicked();
   void on_btnSupprimer_clicked();
   void on_btnModifier_clicked();
   void on_tableView_clicked(const QModelIndex &index);
     void on_btnRechercher_clicked();
     void on_pushButtonStatistiques_2_clicked();
     void on_export_pdf_2_clicked();
    void on_btnSort_clicked();
private:


    Ui::MainWindow *ui;
    commande Etmp;
    QSqlTableModel *commandeModel;  // Pour récupérer les données des employés
    QStringList previousQuestions;  // Stocker les questions précédentes pour "l'apprentissage"
    QMap<QString, QString> knowledgeBase;

    QSqlQueryModel *model;



    QString respondToQuestion(const QString &question);



    // Fonction pour répondre aux questions
    void addcommandeInfoToChat();    // Ajouter les informations des employés au chat
    void saveKnowledgeBase();
    void loadKnowledgeBase();
    void afficherTousLesEmployes();
    void trierNomsEmployes();
    //void updatecommande();

    // Membre pour la barre d'outils
    // Pointeur pour la barre d'outils
    QList<QMap<QString, QVariant>> deletedEntries;
};

#endif // MAINWINDOW_H
