#include "fisa_consultatie.h"

#include <iomanip>

namespace {

constexpr int URGENTA_MINIMA = 1;
constexpr int URGENTA_MAXIMA = 5;
constexpr int DURATA_MINIMA_MINUTE = 1;

int normalizeazaUrgenta(int nivel) {
    if (nivel < URGENTA_MINIMA) {
        return URGENTA_MINIMA;
    }
    if (nivel > URGENTA_MAXIMA) {
        return URGENTA_MAXIMA;
    }
    return nivel;
}

int normalizeazaDurata(int minute) {
    return (minute >= DURATA_MINIMA_MINUTE) ? minute : DURATA_MINIMA_MINUTE;
}

} // namespace

FisaConsultatie::FisaConsultatie()
    : id(0),
      pacient(nullptr),
      medic(nullptr),
      dataConsultatie(),
      nivelUrgenta(URGENTA_MINIMA),
      durataMinute(DURATA_MINIMA_MINUTE),
      diagnostic(),
      inchisa(false),
      tratamente() {}

FisaConsultatie::FisaConsultatie(int id,
                               Pacient* pacient,
                               const Medic* medic,
                               const std::string& dataConsultatie,
                               int nivelUrgenta,
                               int durataMinute,
                               const std::vector<Tratament>& tratamente)
    : id(id),
      pacient(pacient),
      medic(medic),
      dataConsultatie(dataConsultatie),
      nivelUrgenta(normalizeazaUrgenta(nivelUrgenta)),
      durataMinute(normalizeazaDurata(durataMinute)),
      diagnostic(),
      inchisa(false),
      tratamente(tratamente) {}

FisaConsultatie::FisaConsultatie(const FisaConsultatie& alta)
    : id(alta.id),
      pacient(alta.pacient),
      medic(alta.medic),
      dataConsultatie(alta.dataConsultatie),
      nivelUrgenta(alta.nivelUrgenta),
      durataMinute(alta.durataMinute),
      diagnostic(alta.diagnostic),
      inchisa(alta.inchisa),
      tratamente(alta.tratamente) {}

FisaConsultatie& FisaConsultatie::operator=(const FisaConsultatie& alta) {
    if (this != &alta) {
        id = alta.id;
        pacient = alta.pacient;
        medic = alta.medic;
        dataConsultatie = alta.dataConsultatie;
        nivelUrgenta = alta.nivelUrgenta;
        durataMinute = alta.durataMinute;
        diagnostic = alta.diagnostic;
        inchisa = alta.inchisa;
        tratamente = alta.tratamente;
    }
    return *this;
}

FisaConsultatie::~FisaConsultatie() = default;

int FisaConsultatie::getId() const {
    return id;
}

int FisaConsultatie::getNivelUrgenta() const {
    return nivelUrgenta;
}

int FisaConsultatie::getDurataMinute() const {
    return durataMinute;
}

bool FisaConsultatie::esteInchisa() const {
    return inchisa;
}

const std::string& FisaConsultatie::getDiagnostic() const {
    return diagnostic;
}

void FisaConsultatie::adaugaTratament(const Tratament& tratament) {
    if (!inchisa) {
        tratamente.push_back(tratament);
    }
}

void FisaConsultatie::inchideFisa(const std::string& diagnosticFinal) {
    if (!diagnosticFinal.empty()) {
        diagnostic = diagnosticFinal;
    }
    inchisa = true;
}

double FisaConsultatie::calculeazaCostTratamente() const {
    double total = 0.0;
    for (const Tratament& tratament : tratamente) {
        total += tratament.calculeazaCostTotal();
    }
    return total;
}

double FisaConsultatie::calculeazaCostTotal() const {
    double costConsultatie = 0.0;
    if (medic != nullptr) {
        costConsultatie = medic->calculeazaCostEstimat(nivelUrgenta, durataMinute);
    }
    return costConsultatie + calculeazaCostTratamente();
}

std::ostream& operator<<(std::ostream& iesire, const FisaConsultatie& fisa) {
    iesire << "[Fisa #" << fisa.id << "] Data: " << fisa.dataConsultatie
           << " | Urgenta: " << fisa.nivelUrgenta << "/5"
           << " | Durata: " << fisa.durataMinute << " min"
           << " | Status: " << (fisa.inchisa ? "INCHISA" : "DESCHISA");

    if (fisa.pacient != nullptr) {
        iesire << " | Pacient: " << fisa.pacient->getNume();
    }
    if (fisa.medic != nullptr) {
        iesire << " | Medic: " << fisa.medic->getNume();
    }

    if (!fisa.diagnostic.empty()) {
        iesire << " | Diagnostic: " << fisa.diagnostic;
    }

    iesire << " | Cost total: " << std::fixed << std::setprecision(2)
           << fisa.calculeazaCostTotal() << " RON";

    if (!fisa.tratamente.empty()) {
        iesire << " | Tratamente: ";
        for (std::size_t i = 0; i < fisa.tratamente.size(); ++i) {
            if (i > 0) {
                iesire << "; ";
            }
            iesire << fisa.tratamente[i];
        }
    }
    return iesire;
}
