#include "tratament.h"

#include <iomanip>

namespace {

constexpr double PRET_MINIM = 0.0;
constexpr int ZILE_MINIME = 1;

} // namespace

Tratament::Tratament()
    : denumire(),
      pret(PRET_MINIM),
      numarZile(ZILE_MINIME),
      necesitaReteta(false) {}

Tratament::Tratament(const std::string& denumire,
                     double pret,
                     int numarZile,
                     bool necesitaReteta)
    : denumire(denumire),
      pret(pret >= PRET_MINIM ? pret : PRET_MINIM),
      numarZile(numarZile >= ZILE_MINIME ? numarZile : ZILE_MINIME),
      necesitaReteta(necesitaReteta) {}

const std::string& Tratament::getDenumire() const {
    return denumire;
}

double Tratament::getPret() const {
    return pret;
}

int Tratament::getNumarZile() const {
    return numarZile;
}

bool Tratament::esteNecesaraReteta() const {
    return necesitaReteta;
}

double Tratament::calculeazaDiscountCantitate() const {
    if (numarZile >= 7) {
        return 0.15;
    }
    if (numarZile >= 3) {
        return 0.05;
    }
    return 0.0;
}

void Tratament::aplicaReducereProcentuala(double procent) {
    if (procent <= 0.0 || procent >= 100.0) {
        return;
    }
    const double pretNou = pret * (1.0 - procent / 100.0);
    pret = (pretNou >= PRET_MINIM) ? pretNou : PRET_MINIM;
}

void Tratament::prelungesteDurata(int zileSuplimentare) {
    if (zileSuplimentare > 0) {
        numarZile += zileSuplimentare;
    }
}

double Tratament::calculeazaCostTotal() const {
    const double subtotal = pret * static_cast<double>(numarZile);
    const double reducere = subtotal * calculeazaDiscountCantitate();
    return subtotal - reducere;
}

std::ostream& operator<<(std::ostream& iesire, const Tratament& tratament) {
    iesire << tratament.denumire
           << " (" << tratament.numarZile << " zile, "
           << std::fixed << std::setprecision(2) << tratament.calculeazaCostTotal() << " RON"
           << (tratament.necesitaReteta ? ", cu reteta" : "")
           << ")";
    return iesire;
}

std::istream& operator>>(std::istream& intrare, Tratament& tratament) {
    int retetaInt = 0;
    if (!(intrare >> tratament.denumire
                  >> tratament.pret
                  >> tratament.numarZile
                  >> retetaInt)) {
        return intrare;
    }
    if (tratament.pret < PRET_MINIM) {
        tratament.pret = PRET_MINIM;
    }
    if (tratament.numarZile < ZILE_MINIME) {
        tratament.numarZile = ZILE_MINIME;
    }
    tratament.necesitaReteta = (retetaInt != 0);
    return intrare;
}
