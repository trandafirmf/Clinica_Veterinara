#ifndef FISA_CONSULTATIE_H
#define FISA_CONSULTATIE_H

#include "medic.h"
#include "pacient.h"
#include "tratament.h"

#include <iostream>
#include <string>
#include <vector>

class FisaConsultatie {
private:
    int id;
    Pacient* pacient;
    const Medic* medic;
    std::string dataConsultatie;
    int nivelUrgenta;
    int durataMinute;
    std::string diagnostic;
    bool inchisa;
    std::vector<Tratament> tratamente;

    double calculeazaCostTratamente() const;

public:
    FisaConsultatie();
    FisaConsultatie(int id,
                    Pacient* pacient,
                    const Medic* medic,
                    const std::string& dataConsultatie,
                    int nivelUrgenta,
                    int durataMinute,
                    const std::vector<Tratament>& tratamente);
    FisaConsultatie(const FisaConsultatie& alta);
    FisaConsultatie& operator=(const FisaConsultatie& alta);
    ~FisaConsultatie();

    int getId() const;
    int getNivelUrgenta() const;
    int getDurataMinute() const;
    bool esteInchisa() const;
    const std::string& getDiagnostic() const;

    void adaugaTratament(const Tratament& tratament);
    void inchideFisa(const std::string& diagnosticFinal);
    double calculeazaCostTotal() const;

    friend std::ostream& operator<<(std::ostream& iesire, const FisaConsultatie& fisa);
};

#endif
