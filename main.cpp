#include "clinica.h"

#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

// Citeste un numar intreg si curata fluxul daca intrarea nu este valida.
bool citesteIntreg(std::istream& intrare, int& valoare) {
    if (intrare >> valoare) {
        return true;
    }
    if (intrare.eof()) {
        return false;
    }
    intrare.clear();
    intrare.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

void afiseazaMeniu() {
    std::cout << "\n--- Cabinet Veterinar ---\n"
              << "1. Afiseaza pacientii\n"
              << "2. Citeste si adauga N pacienti\n"
              << "3. Afiseaza medicii veterinari\n"
              << "4. Adauga medic veterinar\n"
              << "5. Programeaza consultatie\n"
              << "6. Afiseaza fisele de consultatie\n"
              << "7. Finalizeaza fisa de consultatie\n"
              << "8. Actualizeaza pacient (greutate / alergie / vaccinare)\n"
              << "9. Sorteaza pacientii dupa risc\n"
              << "10. Raport clinic si fise cu risc ridicat\n"
              << "0. Iesire\n"
              << "Optiune: ";
}

void citesteNPacienti(Clinica& clinica) {
    std::cout << "Numar de pacienti (N): ";
    int numarPacienti = 0;
    if (!citesteIntreg(std::cin, numarPacienti) || numarPacienti <= 0) {
        std::cout << "Numar invalid.\n";
        return;
    }
    if (numarPacienti > 50) {
        numarPacienti = 50;
    }

    std::vector<Pacient> pacientiCititi;
    pacientiCititi.reserve(static_cast<std::size_t>(numarPacienti));
    for (int i = 0; i < numarPacienti; ++i) {
        std::cout << "\nPacient " << (i + 1)
                  << " (nume, specie, varsta, greutate, vaccinat[0/1], nr_alergii, alergii):\n";
        Pacient pacientNou;
        std::cin >> pacientNou;
        const Pacient* pacientAdaugat = clinica.adaugaPacient(pacientNou);
        if (pacientAdaugat != nullptr) {
            pacientiCititi.push_back(*pacientAdaugat);
        }
    }

    std::cout << "\nPacienti adaugati:\n";
    for (std::size_t i = 0; i < pacientiCititi.size(); ++i) {
        std::cout << "  " << pacientiCititi[i] << "\n";
    }
}

void adaugaMedicNou(Clinica& clinica) {
    std::cout << "Date medic (nume, specializare, ani_exp, tarif, urgente[0/1]):\n";
    Medic medicNou;
    std::cin >> medicNou;
    const Medic* medicAdaugat = clinica.adaugaMedic(medicNou);
    if (medicAdaugat != nullptr) {
        std::cout << "Medic adaugat: " << *medicAdaugat << "\n";
    }
}

void programeazaConsultatieNoua(Clinica& clinica) {
    clinica.afiseazaPacienti(std::cout);
    std::cout << "ID pacient: ";
    int idPacient = 0;
    if (!citesteIntreg(std::cin, idPacient)) {
        std::cout << "ID invalid.\n";
        return;
    }

    std::cout << "Data (ex. 2026-12-14): ";
    std::string dataConsultatie;
    std::cin >> std::ws;
    std::getline(std::cin, dataConsultatie);

    std::cout << "Nivel urgenta (1-5): ";
    int nivelUrgenta = 1;
    if (!citesteIntreg(std::cin, nivelUrgenta)) {
        std::cout << "Nivel invalid.\n";
        return;
    }

    std::cout << "Numar tratamente: ";
    int numarTratamente = 0;
    if (!citesteIntreg(std::cin, numarTratamente) || numarTratamente < 0) {
        numarTratamente = 0;
    }
    if (numarTratamente > 10) {
        numarTratamente = 10;
    }

    std::vector<Tratament> tratamente;
    tratamente.reserve(static_cast<std::size_t>(numarTratamente));
    for (int i = 0; i < numarTratamente; ++i) {
        std::cout << "Tratament " << (i + 1)
                  << " (denumire, cost_baza, durata_min, anestezie[0/1]):\n";
        Tratament tratamentNou;
        std::cin >> tratamentNou;
        tratamente.push_back(tratamentNou);
    }

    if (clinica.programeazaConsultatie(idPacient, dataConsultatie, nivelUrgenta, tratamente)) {
        std::cout << "Consultatie programata cu succes.\n";
    } else {
        std::cout << "Nu s-a putut programa consultatia.\n";
    }
}

void finalizeazaConsultatie(Clinica& clinica) {
    std::cout << "ID fisa: ";
    int idFisa = 0;
    if (!citesteIntreg(std::cin, idFisa)) {
        std::cout << "ID invalid.\n";
        return;
    }

    std::cout << "Diagnostic final: ";
    std::string diagnosticFinal;
    std::cin >> std::ws;
    std::getline(std::cin, diagnosticFinal);

    if (clinica.finalizeazaFisa(idFisa, diagnosticFinal)) {
        std::cout << "Fisa #" << idFisa << " finalizata.\n";
    } else {
        std::cout << "Fisa nu exista sau este deja finalizata.\n";
    }
}

void actualizeazaPacient(Clinica& clinica) {
    std::cout << "ID pacient: ";
    int idPacient = 0;
    if (!citesteIntreg(std::cin, idPacient)) {
        std::cout << "ID invalid.\n";
        return;
    }

    std::cout << "Actiune (1=greutate, 2=alergie, 3=vaccinare): ";
    int suboptiune = 0;
    if (!citesteIntreg(std::cin, suboptiune)) {
        std::cout << "Optiune invalida.\n";
        return;
    }

    if (suboptiune == 1) {
        std::cout << "Variatie greutate (kg): ";
        double diferentaGreutate = 0.0;
        if (std::cin >> diferentaGreutate) {
            if (clinica.modificaGreutatePacient(idPacient, diferentaGreutate)) {
                std::cout << "Greutate actualizata.\n";
            } else {
                std::cout << "Pacient inexistent.\n";
            }
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    } else if (suboptiune == 2) {
        std::cout << "Alergie noua: ";
        std::string alergieNoua;
        std::cin >> std::ws;
        std::getline(std::cin, alergieNoua);
        if (clinica.adaugaAlergiePacient(idPacient, alergieNoua)) {
            std::cout << "Alergie adaugata.\n";
        } else {
            std::cout << "Pacient inexistent.\n";
        }
    } else if (suboptiune == 3) {
        if (clinica.marcheazaPacientVaccinat(idPacient)) {
            std::cout << "Pacient marcat ca vaccinat.\n";
        } else {
            std::cout << "Pacient inexistent.\n";
        }
    } else {
        std::cout << "Optiune necunoscuta.\n";
    }
}

} // namespace

int main() {
    Clinica clinica("Cabinet Veterinar");
    clinica.incarcaDateDinFisier("data/clinica.txt");

    bool ruleaza = true;
    while (ruleaza) {
        afiseazaMeniu();
        int optiune = -1;
        if (!citesteIntreg(std::cin, optiune)) {
            if (std::cin.eof()) {
                break;
            }
            std::cout << "Optiune invalida.\n";
            continue;
        }

        switch (optiune) {
            case 1:
                clinica.afiseazaPacienti(std::cout);
                break;
            case 2:
                citesteNPacienti(clinica);
                break;
            case 3:
                clinica.afiseazaMedici(std::cout);
                break;
            case 4:
                adaugaMedicNou(clinica);
                break;
            case 5:
                programeazaConsultatieNoua(clinica);
                break;
            case 6:
                clinica.afiseazaFise(std::cout);
                break;
            case 7:
                finalizeazaConsultatie(clinica);
                break;
            case 8:
                actualizeazaPacient(clinica);
                break;
            case 9:
                clinica.afiseazaPacientiSortatiDupaRisc(std::cout);
                break;
            case 10: {
                std::cout << "Prag triaj: ";
                int pragTriaj = 50;
                if (!citesteIntreg(std::cin, pragTriaj)) {
                    pragTriaj = 50;
                }
                clinica.afiseazaRaport(std::cout, pragTriaj);
                break;
            }
            case 0:
                std::cout << "Iesire.\n";
                ruleaza = false;
                break;
            default:
                std::cout << "Optiune necunoscuta.\n";
                break;
        }
    }
    return 0;
}
