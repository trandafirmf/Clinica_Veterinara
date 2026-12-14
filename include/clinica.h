#ifndef CLINICA_H
#define CLINICA_H

#include "fisa_consultatie.h"
#include "medic.h"
#include "pacient.h"
#include "tratament.h"

#include <iostream>
#include <string>
#include <vector>

class Clinica {
private:
    std::string numeClinica;
    std::vector<Pacient> listaPacienti;
    std::vector<Medic> listaMedici;
    std::vector<FisaConsultatie> listaFise;
    int urmatorIdPacient;
    int urmatorIdMedic;
    int urmatorIdFisa;

    Pacient* gasestePacient(int idPacient);
    const Medic* alegeMedicPotrivit(const std::string& specie, bool esteUrgenta) const;
    void proceseazaLinieConfig(const std::string& linie);

public:
    Clinica();
    explicit Clinica(const std::string& numeClinica);

    const std::string& getNume() const;
    void setNume(const std::string& numeNou);

    bool incarcaDateDinFisier(const std::string& caleFisier);
    Pacient* adaugaPacient(const Pacient& pacient);
    Medic* adaugaMedic(const Medic& medic);

    bool programeazaConsultatie(int idPacient,
                               const std::string& dataConsultatie,
                               int nivelUrgenta,
                               int durataMinute,
                               const std::vector<Tratament>& tratamente);
    bool finalizeazaFisa(int idFisa, const std::string& diagnosticFinal);

    bool modificaGreutatePacient(int idPacient, double diferentaGreutate);
    bool adaugaAlergiePacient(int idPacient, const std::string& alergieNoua);
    bool marcheazaPacientVaccinat(int idPacient);

    void afiseazaPacienti(std::ostream& iesire) const;
    void afiseazaMedici(std::ostream& iesire) const;
    void afiseazaFise(std::ostream& iesire) const;
    void afiseazaPacientiSortatiDupaRisc(std::ostream& iesire) const;
    void afiseazaRaport(std::ostream& iesire, int pragTriaj) const;

    friend std::ostream& operator<<(std::ostream& iesire, const Clinica& clinica);
};

#endif
