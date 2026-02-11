#include "commande.h"
#include <QtCore/Qt>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <qDebug>
#include <QSqlError>


// Constructor
/*commande::commande(int id, QString nom, QString prenom, QString mail,
                   QString adresse, QString telephone, QString ville,
                   QString argent, QString modedepaiement)
{
    this->id = id;
    this->nom = nom;
    this->prenom = prenom;
    this->mail = mail;
    this->adresse = adresse;
    this->telephone = telephone;
    this->ville = ville;
    this->argent = argent;
    this->modedepaiement = modedepaiement;
}
*/
// Add commande
bool commande::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO TABLE4 (ID, NOM, PRENOM, MAIL, ADRESSE, TELEPHONE, VILLE, ARGENT, MODEDEPAIMENT) "
                  "VALUES (:ID, :NOM, :PRENOM, :MAIL, :ADRESSE, :TELEPHONE, :VILLE, :ARGENT, :MODEDEPAIMENT)");
    query.bindValue(":ID", id);
    query.bindValue(":NOM", nom);
    query.bindValue(":PRENOM", prenom);
    query.bindValue(":MAIL", mail);
    query.bindValue(":ADRESSE", adresse);
    query.bindValue(":TELEPHONE", telephone);
    query.bindValue(":VILLE", ville);
    query.bindValue(":ARGENT", argent);
    query.bindValue(":MODEDEPAIMENT", modedepaiement);

    return query.exec();
}

// Delete commande by ID
bool commande::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM TABLE4 WHERE ID = :ID");
    query.bindValue(":ID", id);
    return query.exec();
}

// Update commande
bool commande::modifier()
{
    QSqlQuery query;
    query.prepare("UPDATE TABLE4 SET NOM = :NOM, PRENOM = :PRENOM, MAIL = :MAIL, ADRESSE = :ADRESSE, "
                  "TELEPHONE = :TELEPHONE, VILLE = :VILLE, ARGENT = :ARGENT, MODEDEPAIMENT = :MODEDEPAIMENT "
                  "WHERE ID = :ID");
    query.bindValue(":ID", id);
    query.bindValue(":NOM", nom);
    query.bindValue(":PRENOM", prenom);
    query.bindValue(":MAIL", mail);
    query.bindValue(":ADRESSE", adresse);
    query.bindValue(":TELEPHONE", telephone);
    query.bindValue(":VILLE", ville);
    query.bindValue(":ARGENT", argent);
    query.bindValue(":MODEDEPAIMENT", modedepaiement);

    return query.exec();
}

// Display all commandes
QSqlQueryModel* commande::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();

    // Requête SQL avec colonne Badge calculée
    model->setQuery(
        "SELECT id, nom, prenom, mail, adresse, telephone, ville, argent, MODEDEPAIMENT, "
        "CASE "
        "  WHEN argent < 500 THEN 'Standard' "
        "  WHEN argent BETWEEN 500 AND 1000 THEN 'Fidèle' "
        "  ELSE 'VIP' "
        "END AS Badge "
        "FROM TABLE4"
    );



    // Vérifier si la requête a échoué
    if (model->lastError().isValid()) {
        qDebug() << "Erreur SQL:" << model->lastError().text();
    }

    // Définir les headers
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Prenom");
    model->setHeaderData(3, Qt::Horizontal, "Mail");
    model->setHeaderData(4, Qt::Horizontal, "Adresse");
    model->setHeaderData(5, Qt::Horizontal, "Telephone");
    model->setHeaderData(6, Qt::Horizontal, "Ville");
    model->setHeaderData(7, Qt::Horizontal, "Argent");
    model->setHeaderData(8, Qt::Horizontal, "ModeDePaiement");
    model->setHeaderData(9, Qt::Horizontal, "Badge"); // colonne badge

    return model;
}


