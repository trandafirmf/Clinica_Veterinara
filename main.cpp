#include "clinica.h"

#include <iostream>
#include <string>

namespace {

constexpr const char* CALE_FISIER_DATE = "data/date_clinica.txt";
constexpr int PRAG_TRIAJ = 3;

} // namespace

int main() {
    Clinica clinica;
    if (!clinica.incarcaDateDinFisier(CALE_FISIER_DATE)) {
        std::cerr << "Eroare la deschiderea fisierului: " << CALE_FISIER_DATE << '\n';
        return 1;
    }

    std::cout << clinica << '\n';
    clinica.afiseazaPacientiSortatiDupaRisc(std::cout);
    clinica.afiseazaRaport(std::cout, PRAG_TRIAJ);

    return 0;
}
