#ifndef commande_H   // ✅ Include guard start
#define commande_H
#include <QString>

#include <QSqlQueryModel>
class commande {
    int id;
    QString nom;
    QString prenom;
    QString mail;
    QString adresse;
    QString telephone;
    QString ville;
    QString argent;
    QString modedepaiement;

public:
    commande() {}
    commande(int id, QString nom, QString prenom, QString mail,
             QString adresse, QString telephone, QString ville,
             QString argent, QString modedepaiement)
        : id(id), nom(nom), prenom(prenom), mail(mail),
          adresse(adresse), telephone(telephone), ville(ville),
          argent(argent), modedepaiement(modedepaiement) {}

    // Getters and setters
    int getId() { return id; }
    QString getNom() { return nom; }
    QString getPrenom() { return prenom; }
    QString getMail() { return mail; }
    QString getAdresse() { return adresse; }
    QString getTelephone() { return telephone; }
    QString getVille() { return ville; }
    QString getArgent() { return argent; }
    QString getModeDePaiement() { return modedepaiement; }

    void setId(int id) { this->id = id; }
    void setNom(QString n) { nom = n; }
    void setPrenom(QString p) { prenom = p; }
    void setMail(QString m) { mail = m; }
    void setAdresse(QString a) { adresse = a; }
    void setTelephone(QString t) { telephone = t; }
    void setVille(QString v) { ville = v; }
    void setArgent(QString a) { argent = a; }
    void setModeDePaiement(QString m) { modedepaiement = m; }

    bool ajouter();
    bool supprimer(int);
    bool modifier();
    int getNextId();
    QSqlQueryModel* afficher();
};
#endif // commande_H
