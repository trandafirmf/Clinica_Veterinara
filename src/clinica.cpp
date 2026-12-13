#include "clinica.h"

#include <algorithm>
#include <fstream>
#include <limits>
#include <sstream>

namespace {

std::string curataSpatii(const std::string& text) {
    const std::size_t inceput = text.find_first_not_of(" \t\r\n");
    if (inceput == std::string::npos) {
        return "";
    }
    const std::size_t sfarsit = text.find_last_not_of(" \t\r\n");
    return text.substr(inceput, sfarsit - inceput + 1);
}

std::vector<std::string> desparteLinie(const std::string& linie, char separator) {
    std::vector<std::string> parti;
    std::stringstream ss(linie);
    std::string camp;
    while (std::getline(ss, camp, separator)) {
        parti.push_back(curataSpatii(camp));
    }
    return parti;
}

bool convertesteInt(const std::string& text, int& rezultat) {
    const std::string curat = curataSpatii(text);
    if (curat.empty()) {
        return false;
    }
    std::stringstream ss(curat);
    int valoare = 0;
    char rest = '\0';
    if (!(ss >> valoare) || (ss >> rest)) {
        return false;
    }
    rezultat = valoare;
    return true;
}

bool convertesteDouble(const std::string& text, double& rezultat) {
    const std::string curat = curataSpatii(text);
    if (curat.empty()) {
        return false;
    }
    std::stringstream ss(curat);
    double valoare = 0.0;
    char rest = '\0';
    if (!(ss >> valoare) || (ss >> rest)) {
        return false;
    }
    rezultat = valoare;
    return true;
}

} // namespace

Clinica::Clinica(const std::string& numeClinica)
    : numeClinica(numeClinica),
      urmatorIdPacient(1),
      urmatorIdMedic(1),
      urmatorIdFisa(1) {}

Pacient* Clinica::gasestePacient(int idPacient) {
    for (Pacient& pacient : listaPacienti) {
        if (pacient.getId() == idPacient) {
            return &pacient;
        }
    }
    return nullptr;
}

const Medic* Clinica::alegeMedicPotrivit(const std::string& specie, bool esteUrgenta) const {
    const Medic* rezervaDisponibila = nullptr;
    const Medic* primaOptiune = nullptr;

    for (const Medic& medic : listaMedici) {
        if (primaOptiune == nullptr) {
            primaOptiune = &medic;
        }
        const bool potrivireSpecializare =
            (medic.getSpecializare().find(specie) != std::string::npos) ||
            (medic.getSpecializare() == "General");

        if (potrivireSpecializare) {
            if (!esteUrgenta || medic.esteDisponibilUrgente()) {
                return &medic;
            }
            if (rezervaDisponibila == nullptr) {
                rezervaDisponibila = &medic;
            }
        }
    }

    if (rezervaDisponibila != nullptr) {
        return rezervaDisponibila;
    }
    return primaOptiune;
}

void Clinica::proceseazaLinieConfig(const std::string& linie) {
    const std::string curata = curataSpatii(linie);
    if (curata.empty() || curata[0] == '#') {
        return;
    }

    const std::vector<std::string> campuri = desparteLinie(curata, '|');
    if (campuri.empty()) {
        return;
    }

    const std::string tip = campuri[0];

    if (tip == "PACIENT" && campuri.size() >= 6) {
        int varsta = 0;
        double greutate = 0.0;
        if (!convertesteInt(campuri[3], varsta) || !convertesteDouble(campuri[4], greutate)) {
            return;
        }
        const bool esteVaccinat = (campuri[5] == "1" || campuri[5] == "true" || campuri[5] == "DA");
        Pacient p(urmatorIdPacient, campuri[1], campuri[2], varsta, greutate, esteVaccinat);
        for (std::size_t i = 6; i < campuri.size(); ++i) {
            if (!campuri[i].empty()) {
                p.adaugaAlergie(campuri[i]);
            }
        }
        adaugaPacient(p);
    } else if (tip == "MEDIC" && campuri.size() >= 4) {
        int aniExperienta = 0;
        if (!convertesteInt(campuri[3], aniExperienta)) {
            return;
        }
        const bool urgenta =
            (campuri.size() >= 5) &&
            (campuri[4] == "1" || campuri[4] == "true" || campuri[4] == "DA");
        Medic m(urmatorIdMedic, campuri[1], campuri[2], aniExperienta, urgenta);
        adaugaMedic(m);
    } else if (tip == "FISA" && campuri.size() >= 4) {
        int idPacient = 0;
        int nivelUrgenta = 1;
        if (!convertesteInt(campuri[1], idPacient) || !convertesteInt(campuri[3], nivelUrgenta)) {
            return;
        }
        std::vector<Tratament> tratamente;
        for (std::size_t i = 4; i < campuri.size(); ++i) {
            if (!campuri[i].empty()) {
                tratamente.push_back(Tratament(campuri[i], 0.0));
            }
        }
        programeazaConsultatie(idPacient, campuri[2], nivelUrgenta, tratamente);
    }
}

bool Clinica::incarcaDateDinFisier(const std::string& caleFisier) {
    std::ifstream fisier(caleFisier);
    if (!fisier.is_open()) {
        return false;
    }

    std::string linie;
    while (std::getline(fisier, linie)) {
        proceseazaLinieConfig(linie);
    }
    return true;
}

Pacient* Clinica::adaugaPacient(const Pacient& pacient) {
    Pacient copie = pacient;
    copie.setId(urmatorIdPacient++);
    listaPacienti.push_back(copie);
    return &listaPacienti.back();
}

Medic* Clinica::adaugaMedic(const Medic& medic) {
    Medic copie = medic;
    copie.setId(urmatorIdMedic++);
    listaMedici.push_back(copie);
    return &listaMedici.back();
}

bool Clinica::programeazaConsultatie(int idPacient,
                                    const std::string& dataConsultatie,
                                    int nivelUrgenta,
                                    const std::vector<Tratament>& tratamente) {
    Pacient* pacient = gasestePacient(idPacient);
    if (pacient == nullptr) {
        return false;
    }

    const Medic* medic = alegeMedicPotrivit(pacient->getSpecie(), nivelUrgenta >= 4);
    FisaConsultatie fisa(urmatorIdFisa++,
                         pacient,
                         medic,
                         dataConsultatie,
                         nivelUrgenta,
                         tratamente);
    listaFise.push_back(fisa);
    return true;
}

bool Clinica::finalizeazaFisa(int idFisa, const std::string& diagnosticFinal) {
    for (FisaConsultatie& fisa : listaFise) {
        if (fisa.getId() == idFisa) {
            fisa.inchideFisa(diagnosticFinal);
            return true;
        }
    }
    return false;
}

bool Clinica::modificaGreutatePacient(int idPacient, double diferentaGreutate) {
    Pacient* pacient = gasestePacient(idPacient);
    if (pacient == nullptr) {
        return false;
    }
    pacient->modificaGreutate(diferentaGreutate);
    return true;
}

bool Clinica::adaugaAlergiePacient(int idPacient, const std::string& alergieNoua) {
    Pacient* pacient = gasestePacient(idPacient);
    if (pacient == nullptr) {
        return false;
    }
    pacient->adaugaAlergie(alergieNoua);
    return true;
}

bool Clinica::marcheazaPacientVaccinat(int idPacient) {
    Pacient* pacient = gasestePacient(idPacient);
    if (pacient == nullptr) {
        return false;
    }
    pacient->marcheazaVaccinat();
    return true;
}

void Clinica::afiseazaPacienti(std::ostream& iesire) const {
    iesire << "\n--- Pacienti (" << listaPacienti.size() << ") ---\n";
    for (const Pacient& pacient : listaPacienti) {
        iesire << pacient << '\n';
    }
}

void Clinica::afiseazaMedici(std::ostream& iesire) const {
    iesire << "\n--- Medici (" << listaMedici.size() << ") ---\n";
    for (const Medic& medic : listaMedici) {
        iesire << medic << '\n';
    }
}

void Clinica::afiseazaFise(std::ostream& iesire) const {
    iesire << "\n--- Fise de consultatie (" << listaFise.size() << ") ---\n";
    for (const FisaConsultatie& fisa : listaFise) {
        iesire << fisa << '\n';
    }
}

void Clinica::afiseazaPacientiSortatiDupaRisc(std::ostream& iesire) const {
    std::vector<const Pacient*> sortati;
    sortati.reserve(listaPacienti.size());
    for (const Pacient& pacient : listaPacienti) {
        sortati.push_back(&pacient);
    }

    std::sort(sortati.begin(), sortati.end(), [](const Pacient* a, const Pacient* b) {
        return a->calculeazaScorRisc() > b->calculeazaScorRisc();
    });

    iesire << "\n--- Pacienti sortati dupa scorul de risc ---\n";
    for (const Pacient* pacient : sortati) {
        iesire << *pacient << " | Risc: " << pacient->calculeazaScorRisc() << '\n';
    }
}

void Clinica::afiseazaRaport(std::ostream& iesire, int pragTriaj) const {
    iesire << "\n=== Raport " << numeClinica << " (prag triaj: " << pragTriaj << ") ===\n";
    afiseazaPacienti(iesire);
    afiseazaMedici(iesire);
    afiseazaFise(iesire);

    int urgentaRidicata = 0;
    for (const FisaConsultatie& fisa : listaFise) {
        if (fisa.getNivelUrgenta() >= pragTriaj) {
            ++urgentaRidicata;
        }
    }
    iesire << "\nFise peste pragul de triaj (" << pragTriaj << "): " << urgentaRidicata << '\n';
}

std::ostream& operator<<(std::ostream& iesire, const Clinica& clinica) {
    iesire << "Clinica: " << clinica.numeClinica
           << " | Pacienti: " << clinica.listaPacienti.size()
           << " | Medici: " << clinica.listaMedici.size()
           << " | Fise: " << clinica.listaFise.size();
    return iesire;
}
