#include <stdio.h>
#define MAX_LENGTH 64

/*Ogrenci yapısının (8A.txt ve 8B.txt dosyalarındaki şablon kullanılarak) tanımlanması */

struct Ogrenci {
    char ad[MAX_LENGTH];
    char soyad[MAX_LENGTH];
    double puan;
};

/* Dosyayı okuyan, içindeki öğrencilerin notlarını toplama (toplam) ekleyen
   ve öğrenci sayısını (adet) kaydeden fonksiyon prototipi */

 int dosya_oku_topla(const char *dosya_adi, double *toplam, int *adet);


/* dosya_adi dosyasındaki her öğrencinin notunu genel ortalama ile
   karşılaştıran ve ortalamadan yüksek olanların bilgilerini bir dosyaya
   yazdıran fonksiyon prototipi */

 int iyileri_yaz(const char *dosya_adi, FILE *yaz, double ortalama);

int main(void) {
    double ortalama = 0.0;
    double toplam = 0.0;
    int adet = 0;

    /* Bize not toplamını ve öğrenci sayısını veren fonksiyonu çağırıyoruz*/
    if (!dosya_oku_topla("8A.txt", &toplam, &adet)){
        return 1;
    }
    if (!dosya_oku_topla("8B.txt", &toplam, &adet)) {
        return 1;
    }


    /* Sıfıra bölünmeyi önlemek için öğrenci olup olmadığını kontrol ediyoruz */
    if (adet == 0) {
        printf("Ogrenci bulunamadi.\n");
        return 1;
    }


    // Her iki sınıfın birlikte genel ortalamasını buluyoruz
    ortalama = toplam / adet;


    /* Verileri (ortalama, ortalamadan yüksek nota alan öğrenciler)
       kaydedeceğimiz dosyayı açıyoruz */

    FILE *yaz = fopen("iyiler.txt", "w"); /* "w" çünkü dosyayı oluşturup içine yazacağız */

    if (yaz == NULL) {
        perror("iyiler.txt");
        return 1;
    }

    fprintf(yaz, "Ortalama: %.2f\n\n", ortalama); /* Ortalamayı dosyaya yazdırıyoruz */


    /* Oluşturulan dosyaya ortalamanın üzerinde notu olan öğrencilerin bilgilerini
       kaydedecek fonksiyonu çağırıyoruz */

    if (!iyileri_yaz("8A.txt", yaz, ortalama)){
        fclose(yaz);
        return 1;
    }
     if (!iyileri_yaz("8B.txt", yaz, ortalama)) {
        fclose(yaz);
        return 1;
    }

    fclose(yaz);  // Dosyayı kapatıyoruz

    return 0;
}

/* Dosyaları okuyan ve not toplamı ile öğrenci sayısını kaydeden fonksiyonun tanımı */

int dosya_oku_topla(const char *dosya_adi, double *toplam, int *adet) {
    FILE *fp = fopen(dosya_adi, "r");
    if (fp == NULL) {
        perror(dosya_adi);
        return 0;
    }

    struct Ogrenci o;
    struct Ogrenci *ptr = &o;  /* Yapının farklı alanlarının adreslerine (->) operatörü ile erişmek ve
                                  onları değiştirmek için bir işaretçi (ptr) kullanıyoruz */

    while (fscanf(fp, "%63s %63s %lf", ptr->ad, ptr->soyad, &ptr->puan) == 3) {
        *toplam += ptr->puan;
        (*adet)++;
    }

    if (ferror(fp)) {
        perror("Okuma sirasinda hata");
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

/* Dosyaları okuyan ve ortalamadan yüksek notu olan öğrencileri dosyaya (iyiler.txt) yazdırmak
   için notları ortalama ile karşılaştıran fonksiyonun tanımı */

int iyileri_yaz(const char *dosya_adi, FILE *yaz, double ortalama) {

    FILE *fp = fopen(dosya_adi, "r");
    if (fp == NULL) {
        perror(dosya_adi);
        return 0;
    }

    struct Ogrenci o;
    struct Ogrenci *ptr = &o;

    while (fscanf(fp, "%63s %63s %lf", ptr->ad, ptr->soyad, &ptr->puan) == 3) {
        if (ptr->puan > ortalama) {
            fprintf(yaz, "%s %s %.2f\n", ptr->ad, ptr->soyad, ptr->puan);
        }
    }

    if (ferror(fp)) {
        perror("Okuma sirasinda hata");
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}
