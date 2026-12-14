#ifndef TRATAMENT_H
#define TRATAMENT_H

#include <iostream>
#include <string>

class Tratament {
private:
    std::string denumire;
    double pret;
    int numarZile;
    bool necesitaReteta;

    double calculeazaDiscountCantitate() const;

public:
    Tratament();
    Tratament(const std::string& denumire,
              double pret,
              int numarZile,
              bool necesitaReteta);

    const std::string& getDenumire() const;
    double getPret() const;
    int getNumarZile() const;
    bool esteNecesaraReteta() const;

    void aplicaReducereProcentuala(double procent);
    void prelungesteDurata(int zileSuplimentare);
    double calculeazaCostTotal() const;

    friend std::ostream& operator<<(std::ostream& iesire, const Tratament& tratament);
    friend std::istream& operator>>(std::istream& intrare, Tratament& tratament);
};

#endif
