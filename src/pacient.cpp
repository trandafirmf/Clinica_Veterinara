#include "pacient.h"

#include <algorithm>
#include <iomanip>

namespace {

constexpr double GREUTATE_MINIMA = 0.1;
constexpr double SCOR_BAZA_NEVACCINAT = 25.0;
constexpr double SCOR_PER_ALERGIE = 12.0;

} // namespace

Pacient::Pacient()
    : id(0),
      nume(""),
      specie(""),
      varsta(0),
      greutate(0.0),
      vaccinat(false),
      alergii() {}

Pacient::Pacient(int id,
                 const std::string& nume,
                 const std::string& specie,
                 int varsta,
                 double greutate,
                 bool vaccinat,
                 const std::vector<std::string>& alergii)
    : id(id),
      nume(nume),
      specie(specie),
      varsta(varsta >= 0 ? varsta : 0),
      greutate(greutate >= GREUTATE_MINIMA ? greutate : GREUTATE_MINIMA),
      vaccinat(vaccinat),
      alergii(alergii) {}

int Pacient::getId() const {
    return id;
}

void Pacient::setId(int nouId) {
    if (nouId >= 0) {
        id = nouId;
    }
}

const std::string& Pacient::getNume() const {
    return nume;
}

const std::string& Pacient::getSpecie() const {
    return specie;
}

int Pacient::getVarsta() const {
    return varsta;
}

double Pacient::getGreutate() const {
    return greutate;
}

bool Pacient::esteVaccinat() const {
    return vaccinat;
}

const std::vector<std::string>& Pacient::getAlergii() const {
    return alergii;
}

double Pacient::calculeazaFactorVarsta() const {
    if (varsta <= 1) {
        return 10.0;
    }
    if (varsta >= 10) {
        return static_cast<double>(varsta - 9) * 5.0 + 15.0;
    }
    return static_cast<double>(varsta) * 1.5;
}

double Pacient::calculeazaFactorAlergii() const {
    return static_cast<double>(alergii.size()) * SCOR_PER_ALERGIE;
}

void Pacient::modificaGreutate(double diferentaKg) {
    const double greutateNoua = greutate + diferentaKg;
    greutate = (greutateNoua >= GREUTATE_MINIMA) ? greutateNoua : GREUTATE_MINIMA;
}

void Pacient::adaugaAlergie(const std::string& alergieNoua) {
    if (alergieNoua.empty()) {
        return;
    }
    const bool existaDeja =
        std::find(alergii.begin(), alergii.end(), alergieNoua) != alergii.end();
    if (!existaDeja) {
        alergii.push_back(alergieNoua);
    }
}

void Pacient::marcheazaVaccinat() {
    vaccinat = true;
}

double Pacient::calculeazaScorRisc() const {
    double scor = calculeazaFactorVarsta() + calculeazaFactorAlergii();
    if (!vaccinat) {
        scor += SCOR_BAZA_NEVACCINAT;
    }
    return scor;
}

std::ostream& operator<<(std::ostream& iesire, const Pacient& pacient) {
    iesire << "[#" << pacient.id << "] "
           << pacient.nume << " (" << pacient.specie << "), "
           << pacient.varsta << " ani, "
           << std::fixed << std::setprecision(1) << pacient.greutate << " kg, "
           << (pacient.vaccinat ? "vaccinat" : "nevaccinat");

    if (!pacient.alergii.empty()) {
        iesire << ", alergii: ";
        for (std::size_t i = 0; i < pacient.alergii.size(); ++i) {
            if (i > 0) {
                iesire << ", ";
            }
            iesire << pacient.alergii[i];
        }
    }
    return iesire;
}

std::istream& operator>>(std::istream& intrare, Pacient& pacient) {
    int vaccinatInt = 0;
    int numarAlergii = 0;

    if (!(intrare >> pacient.nume
                  >> pacient.specie
                  >> pacient.varsta
                  >> pacient.greutate
                  >> vaccinatInt
                  >> numarAlergii)) {
        return intrare;
    }

    if (pacient.varsta < 0) {
        pacient.varsta = 0;
    }
    if (pacient.greutate < GREUTATE_MINIMA) {
        pacient.greutate = GREUTATE_MINIMA;
    }
    pacient.vaccinat = (vaccinatInt != 0);
    pacient.alergii.clear();

    if (numarAlergii > 0) {
        const int limita = (numarAlergii > 20) ? 20 : numarAlergii;
        for (int i = 0; i < limita; ++i) {
            std::string alergie;
            if (intrare >> alergie) {
                pacient.adaugaAlergie(alergie);
            }
        }
    }

    return intrare;
}
