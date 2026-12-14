#include "medic.h"

#include <iomanip>

namespace {

constexpr double TARIF_MINIM = 50.0;
constexpr int DURATA_REFERINTA_MINUTE = 30;

} // namespace

Medic::Medic()
    : id(0),
      nume(""),
      specializare(""),
      aniExperienta(0),
      tarifConsultatie(TARIF_MINIM),
      acceptaUrgente(false) {}

Medic::Medic(int id,
             const std::string& nume,
             const std::string& specializare,
             int aniExperienta,
             double tarifConsultatie,
             bool acceptaUrgente)
    : id(id),
      nume(nume),
      specializare(specializare),
      aniExperienta(aniExperienta >= 0 ? aniExperienta : 0),
      tarifConsultatie(tarifConsultatie >= TARIF_MINIM ? tarifConsultatie : TARIF_MINIM),
      acceptaUrgente(acceptaUrgente) {}

int Medic::getId() const {
    return id;
}

void Medic::setId(int nouId) {
    if (nouId >= 0) {
        id = nouId;
    }
}

const std::string& Medic::getNume() const {
    return nume;
}

const std::string& Medic::getSpecializare() const {
    return specializare;
}

int Medic::getAniExperienta() const {
    return aniExperienta;
}

double Medic::getTarifConsultatie() const {
    return tarifConsultatie;
}

bool Medic::esteDisponibilUrgente() const {
    return acceptaUrgente;
}

double Medic::calculeazaMultiplicatorExperienta() const {
    if (aniExperienta >= 10) {
        return 1.25;
    }
    if (aniExperienta >= 5) {
        return 1.10;
    }
    return 1.0;
}

void Medic::actualizeazaTarif(double procentModificare) {
    if (procentModificare <= -90.0) {
        return;
    }
    const double tarifNou = tarifConsultatie * (1.0 + procentModificare / 100.0);
    tarifConsultatie = (tarifNou >= TARIF_MINIM) ? tarifNou : TARIF_MINIM;
}

void Medic::promoveazaExperienta(int aniSuplimentari) {
    if (aniSuplimentari > 0) {
        aniExperienta += aniSuplimentari;
    }
}

double Medic::calculeazaCostEstimat(int nivelUrgenta, int durataMinute) const {
    const int durataEfectiva = (durataMinute > 0) ? durataMinute : DURATA_REFERINTA_MINUTE;
    const double factorDurata =
        static_cast<double>(durataEfectiva) / static_cast<double>(DURATA_REFERINTA_MINUTE);

    double factorUrgenta = 1.0;
    if (nivelUrgenta >= 4) {
        factorUrgenta = acceptaUrgente ? 1.35 : 1.50;
    } else if (nivelUrgenta == 3) {
        factorUrgenta = 1.15;
    }

    return tarifConsultatie * factorDurata * factorUrgenta * calculeazaMultiplicatorExperienta();
}

std::ostream& operator<<(std::ostream& iesire, const Medic& medic) {
    iesire << "[Dr. #" << medic.id << "] "
           << medic.nume << " - " << medic.specializare
           << " (" << medic.aniExperienta << " ani exp.), tarif: "
           << std::fixed << std::setprecision(2) << medic.tarifConsultatie << " RON, "
           << (medic.acceptaUrgente ? "urgente DA" : "urgente NU");
    return iesire;
}

std::istream& operator>>(std::istream& intrare, Medic& medic) {
    int urgenteInt = 0;

    if (!(intrare >> medic.nume
                  >> medic.specializare
                  >> medic.aniExperienta
                  >> medic.tarifConsultatie
                  >> urgenteInt)) {
        return intrare;
    }

    if (medic.aniExperienta < 0) {
        medic.aniExperienta = 0;
    }
    if (medic.tarifConsultatie < TARIF_MINIM) {
        medic.tarifConsultatie = TARIF_MINIM;
    }
    medic.acceptaUrgente = (urgenteInt != 0);
    return intrare;
}
