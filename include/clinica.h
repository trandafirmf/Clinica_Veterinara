#ifndef CLINICA_H
#define CLINICA_H

#include "fisa_consultatie.h"
#include "medic.h"
#include "pacient.h"
#include "tratament.h"

#include <deque>
#include <iostream>
#include <string>
#include <vector>

// Gestioneaza pacientii, medicii si fisele de consultatie ale clinicii.
class Clinica {
private:
    std::string numeClinica;
    // Folosim std::deque ca adaugarea de elemente noi sa nu invalideze pointerii din fise.
    std::deque<Pacient> listaPacienti;
    std::deque<Medic> listaMedici;
    std::vector<FisaConsultatie> listaFise;
    int urmatorIdPacient;
    int urmatorIdMedic;
    int urmatorIdFisa;

    Pacient* gasestePacient(int idPacient);
    const Medic* alegeMedicPotrivit(const std::string& specie, bool esteUrgenta) const;
    void proceseazaLinieConfig(const std::string& linie);

public:
    explicit Clinica(const std::string& numeClinica);
    Clinica(const Clinica&) = delete;
    Clinica& operator=(const Clinica&) = delete;

    bool incarcaDateDinFisier(const std::string& caleFisier);

    Pacient* adaugaPacient(const Pacient& pacient);
    Medic* adaugaMedic(const Medic& medic);

    bool programeazaConsultatie(int idPacient,
                               const std::string& dataConsultatie,
                               int nivelUrgenta,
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

#endif // CLINICA_H
