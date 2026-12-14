#include "clinica.h"

#include <algorithm>
#include <fstream>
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

bool parseazaBool(const std::string& text) {
    return text == "1" || text == "true" || text == "DA" || text == "da";
}

bool parseazaTratament(const std::string& specificatie, Tratament& rezultat) {
    const std::vector<std::string> parti = desparteLinie(specificatie, ':');
    if (parti.size() < 4 || parti[0].empty()) {
        return false;
    }
    double pret = 0.0;
    int zile = 0;
    int retetaInt = 0;
    if (!convertesteDouble(parti[1], pret) ||
        !convertesteInt(parti[2], zile) ||
        !convertesteInt(parti[3], retetaInt)) {
        return false;
    }
    rezultat = Tratament(parti[0], pret, zile, retetaInt != 0);
    return true;
}

} // namespace

Clinica::Clinica()
    : numeClinica(),
      listaPacienti(),
      listaMedici(),
      listaFise(),
      urmatorIdPacient(1),
      urmatorIdMedic(1),
      urmatorIdFisa(1) {}

Clinica::Clinica(const std::string& numeClinica)
    : numeClinica(numeClinica),
      listaPacienti(),
      listaMedici(),
      listaFise(),
      urmatorIdPacient(1),
      urmatorIdMedic(1),
      urmatorIdFisa(1) {}

const std::string& Clinica::getNume() const {
    return numeClinica;
}

void Clinica::setNume(const std::string& numeNou) {
    if (!numeNou.empty()) {
        numeClinica = numeNou;
    }
}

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

    if (tip == "CLINICA" && campuri.size() >= 2 && !campuri[1].empty()) {
        numeClinica = campuri[1];
    } else if (tip == "PACIENT" && campuri.size() >= 6) {
        int varsta = 0;
        double greutate = 0.0;
        if (!convertesteInt(campuri[3], varsta) || !convertesteDouble(campuri[4], greutate)) {
            return;
        }
        const bool esteVaccinat = parseazaBool(campuri[5]);
        Pacient p(urmatorIdPacient, campuri[1], campuri[2], varsta, greutate, esteVaccinat);
        for (std::size_t i = 6; i < campuri.size(); ++i) {
            if (!campuri[i].empty()) {
                p.adaugaAlergie(campuri[i]);
            }
        }
        adaugaPacient(p);
    } else if (tip == "MEDIC" && campuri.size() >= 6) {
        int aniExperienta = 0;
        double tarif = 0.0;
        if (!convertesteInt(campuri[3], aniExperienta) || !convertesteDouble(campuri[4], tarif)) {
            return;
        }
        const bool urgenta = parseazaBool(campuri[5]);
        Medic m(urmatorIdMedic, campuri[1], campuri[2], aniExperienta, tarif, urgenta);
        adaugaMedic(m);
    } else if (tip == "FISA" && campuri.size() >= 5) {
        int idPacient = 0;
        int nivelUrgenta = 0;
        int durataMinute = 0;
        if (!convertesteInt(campuri[1], idPacient) ||
            !convertesteInt(campuri[3], nivelUrgenta) ||
            !convertesteInt(campuri[4], durataMinute)) {
            return;
        }
        std::vector<Tratament> tratamente;
        for (std::size_t i = 5; i < campuri.size(); ++i) {
            if (!campuri[i].empty()) {
                Tratament t;
                if (parseazaTratament(campuri[i], t)) {
                    tratamente.push_back(t);
                }
            }
        }
        programeazaConsultatie(idPacient, campuri[2], nivelUrgenta, durataMinute, tratamente);
    } else if (tip == "INCHIDE_FISA" && campuri.size() >= 3) {
        int idFisa = 0;
        if (convertesteInt(campuri[1], idFisa) && !campuri[2].empty()) {
            finalizeazaFisa(idFisa, campuri[2]);
        }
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
                                    int durataMinute,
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
                         durataMinute,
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
