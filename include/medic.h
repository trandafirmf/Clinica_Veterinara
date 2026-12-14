#ifndef MEDIC_H
#define MEDIC_H

#include <iostream>
#include <string>

class Medic {
private:
    int id;
    std::string nume;
    std::string specializare;
    int aniExperienta;
    double tarifConsultatie;
    bool acceptaUrgente;

    double calculeazaMultiplicatorExperienta() const;

public:
    Medic();
    Medic(int id,
          const std::string& nume,
          const std::string& specializare,
          int aniExperienta,
          double tarifConsultatie,
          bool acceptaUrgente);

    int getId() const;
    void setId(int nouId);

    const std::string& getNume() const;
    const std::string& getSpecializare() const;
    int getAniExperienta() const;
    double getTarifConsultatie() const;
    bool esteDisponibilUrgente() const;

    void actualizeazaTarif(double procentModificare);
    void promoveazaExperienta(int aniSuplimentari);
    double calculeazaCostEstimat(int nivelUrgenta, int durataMinute) const;

    friend std::ostream& operator<<(std::ostream& iesire, const Medic& medic);
    friend std::istream& operator>>(std::istream& intrare, Medic& medic);
};

#endif
