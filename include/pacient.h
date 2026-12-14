#ifndef PACIENT_H
#define PACIENT_H

#include <iostream>
#include <string>
#include <vector>

class Pacient {
private:
    int id;
    std::string nume;
    std::string specie;
    int varsta;
    double greutate;
    bool vaccinat;
    std::vector<std::string> alergii;

    double calculeazaFactorVarsta() const;
    double calculeazaFactorAlergii() const;

public:
    Pacient();
    Pacient(int id,
            const std::string& nume,
            const std::string& specie,
            int varsta,
            double greutate,
            bool vaccinat,
            const std::vector<std::string>& alergii = {});

    int getId() const;
    void setId(int nouId);

    const std::string& getNume() const;
    const std::string& getSpecie() const;
    int getVarsta() const;
    double getGreutate() const;
    bool esteVaccinat() const;
    const std::vector<std::string>& getAlergii() const;

    void modificaGreutate(double diferentaKg);
    void adaugaAlergie(const std::string& alergieNoua);
    void marcheazaVaccinat();
    double calculeazaScorRisc() const;

    friend std::ostream& operator<<(std::ostream& iesire, const Pacient& pacient);
    friend std::istream& operator>>(std::istream& intrare, Pacient& pacient);
};

#endif
