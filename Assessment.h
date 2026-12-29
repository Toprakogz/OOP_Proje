// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Ders degerlendirmeleri icin abstract base class.

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
using namespace std;

class Assessment {
private:
    string name;
    double weight; // Ortalamadaki yuzde (0'dan buyuk olmalidir)

public:
    Assessment(const string& name, double weight);
    virtual ~Assessment() {}

    string getName() const;
    double getWeight() const;

    // Gecerli en yuksek notu dondurur
    virtual double getMaxScore() const = 0;

    // Not 0 ile getMaxScore() arasinda degilse Error firlatir
    virtual void validateScore(double score) const;

    // Notun ortalamaya kattigi puani hesaplar
    virtual double contribution(double score) const = 0;

    // Asgari gecme kosulu (varsayilan true)
    virtual bool isPassing(double score) const;

    // Course kopyalanirken yeni nesne olusturmak icin
    virtual Assessment* clone() const = 0;
};

#endif
