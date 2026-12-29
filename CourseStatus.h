// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Dersin durumunu tutan CourseStatus enum yapisi.
// Bir dersin 3 halinden biridir: Open (kayıt ve düzenlemeye açık),
// Grading (not girişi yapılıyor), Finalized (notlar kesinleşti,
// değiştirilemez).

#ifndef COURSESTATUS_H
#define COURSESTATUS_H

#include <string>
using namespace std;

// Ders durumu yalnizca ileri gider: Open -> Grading -> Finalized
enum CourseStatus { Open, Grading, Finalized };

// Durumu ekranda gostermek icin yaziya cevirir
inline string statusToString(CourseStatus status) {
  if (status == Open) {
    return "Acik";
  }
  if (status == Grading) {
    return "Not Girisi";
  }
  if (status == Finalized) {
    return "Kesinlesti";
  }
  return "Bilinmiyor";
}

#endif
