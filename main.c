#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Departman
{
    int departmanID;
    char departmanAdi[30];
    int personelSayisi;

} departman;

typedef struct Iletisim
{
    char sehir[20];
    char ilce[20];
    char adres[40];
    char telefon[15];
    char eposta[30];

} iletisim;

typedef struct KisiselBilgiler
{
    char dogumTarihi[20];
    char dogumYeri[30];
    char cinsiyet;
    char medeniDurum;

} kisiselBilgiler;

typedef struct Personel
{
    char personelTC[12];
    int departmanID;
    char adSoyad[30];
    char baslamaTarihi[20];
    float maas;

    kisiselBilgiler kisiselBilgiler; // yapı içinde yapı tanımlama
    iletisim iletisim;

} personel;

int departmanMenu()
{
    int secim;
    printf("\n\n\t1- Departman Ekle\n");
    printf("\t2- Departman Duzenle\n");
    printf("\t3- Departman Sil\n");
    printf("\t4- Departman Listele\n");
    printf("\t0 - Cikis\n");

    printf("Seciminiz : ");
    scanf("%d", &secim);
    return secim;
}

void departmanEkle()
{
    system("cls");
    printf("Departman Ekleme Islemi...\n\n");
    departman yeniDepartman;
    int numara = 0;

    FILE *numPtr = fopen("departmanNumaralari.dat", "a+b");
    while (fread(&numara, sizeof(int), 1, numPtr) == 1)
    {
    }
    numara += 1;
    fwrite(&numara, sizeof(int), 1, numPtr);
    fclose(numPtr);

    yeniDepartman.departmanID = numara;
    printf("Departman Adi : ");
    scanf(" %[^\n]", yeniDepartman.departmanAdi);
    yeniDepartman.personelSayisi = 0;

    FILE *ptr = fopen("departmanlar.dat", "a+b");
    fwrite(&yeniDepartman, sizeof(departman), 1, ptr);
    fclose(ptr);

    printf("%d numarali departman kaydi tamamlandi\n", numara);
}

void departmanListele();

void departmanDuzenle()
{
    system("cls");
    printf("Departman Duzenleme Islemi...\n\n");
    departman duzenlenecekDepartman;
    int duzenlenecekDepartmanID;
    int sayac = 0;
    int sonuc = 0;

    departmanListele();
    printf("Duzenlemek istediginiz departmanin ID : ");
    scanf("%d", &duzenlenecekDepartmanID);

    FILE *ptr = fopen("departmanlar.dat", "r+b");

    while (fread(&duzenlenecekDepartman, sizeof(departman), 1, ptr) == 1)
    {
        if (duzenlenecekDepartmanID == duzenlenecekDepartman.departmanID)
        {
            printf("%-20s %-30s %-20s\n", "DEPARTMAN ID", "DEPARTMAN ADI", "PERSONEL SAYISI");
            printf("%-20d %-30s %-20d\n", duzenlenecekDepartman.departmanID, duzenlenecekDepartman.departmanAdi, duzenlenecekDepartman.personelSayisi);
            sonuc = 1;
            break;
        }
        sayac++;
    }
    if (sonuc == 0)
    {
        printf("%d numarali departman ID bulunamadi ! \n", duzenlenecekDepartmanID);
    }
    else
    {
        rewind(ptr);
        printf("Yeni Departman Adi : ");
        scanf(" %[^\n]", duzenlenecekDepartman.departmanAdi);
        fseek(ptr, (sayac) * sizeof(departman), 0);
        fwrite(&duzenlenecekDepartman, sizeof(departman), 1, ptr);
        printf("Departman adi degistirildi ! \n");
    }

    fclose(ptr);
}

void departmanSil()
{
    system("cls");
    printf("Departman Silme Islemi...\n\n");
    departman silinecekDepartman;
    int silinecekDepartmanID;
    int sonuc = 0;

    departmanListele();

    FILE *ptr = fopen("departmanlar.dat", "r+b");
    printf("Silmek istediginiz departmanin ID : ");
    scanf("%d", &silinecekDepartmanID);

    while (fread(&silinecekDepartman, sizeof(departman), 1, ptr) == 1)
    {
        if (silinecekDepartmanID == silinecekDepartman.departmanID)
        {
            sonuc = 1;
            break;
        }
    }
    if (sonuc == 0)
    {
        fclose(ptr);
        printf("%d numarali departman ID bulunamadi ! \n", silinecekDepartmanID);
    }
    else if (silinecekDepartman.personelSayisi != 0)
    {
        fclose(ptr);
        printf("%d numarali departman silinemez, bu departmanda kayitli personel var ! \n", silinecekDepartmanID);
    }
    else
    {
        rewind(ptr);
        FILE *yedekPtr = fopen("silinenler.dat", "w+b");
        while (fread(&silinecekDepartman, sizeof(departman), 1, ptr) == 1)
        {
            if (silinecekDepartmanID != silinecekDepartman.departmanID)
            {
                fwrite(&silinecekDepartman, sizeof(departman), 1, yedekPtr);
            }
        }

        fclose(ptr);
        fclose(yedekPtr);

        remove("departmanlar.dat");
        rename("silinenler.dat", "departmanlar.dat");
        printf("%d numarali departman silindi ! \n", silinecekDepartmanID);
    }
}

void departmanListele()
{
    system("cls");
    printf("Departman Listeleme Islemi...\n\n");
    departman listelenecekDepartman;
    printf("%-20s %-30s %-20s\n", "DEPARTMAN ID", "DEPARTMAN ADI", "PERSONEL SAYISI");

    FILE *ptr = fopen("departmanlar.dat", "rb");
    while (fread(&listelenecekDepartman, sizeof(departman), 1, ptr) == 1)
    {
        printf("%-20d %-30s %-20d\n", listelenecekDepartman.departmanID, listelenecekDepartman.departmanAdi, listelenecekDepartman.personelSayisi);
    }
    fclose(ptr);
}

void departmanIslemleri()
{
    int secim = departmanMenu();
    system("cls");

    while (secim != 0)
    {
        switch (secim)
        {
        case 1:
            departmanEkle();
            break;
        case 2:
            departmanDuzenle();
            break;
        case 3:
            departmanSil();
            break;
        case 4:
            departmanListele();
            break;
        default:
            printf("Hatali secim yaptiniz ! \n");
        }
        secim = departmanMenu();
    }
    printf("Departman Islemlerinden Ciktiniz... \n");
}

int personelMenu()
{
    int secim;
    printf("\n\n\t1- Personel Ekle\n");
    printf("\t2- Personel Ara\n");
    printf("\t3- Personel Sil\n");
    printf("\t4- Personel Listele\n");
    printf("\t5- Personel Maas Guncelle\n");
    printf("\t6- Personel Departmanini Degistir\n");
    printf("\t0 - Cikis\n");

    printf("Seciminiz : ");
    scanf("%d", &secim);
    return secim;
}

void departmanGuncelle(int departmanID, int deger)
{
    FILE *ptr = fopen("departmanlar.dat", "r+b");
    departman guncellenecekDepartman;
    int sayac = 0;
    while (fread(&guncellenecekDepartman, sizeof(departman), 1, ptr) == 1)
    {
        if (guncellenecekDepartman.departmanID == departmanID)
        {
            break;
        }
        sayac++;
    }
    rewind(ptr);
    fseek(ptr, (sayac) * sizeof(departman), 0);
    guncellenecekDepartman.personelSayisi += deger;
    fwrite(&guncellenecekDepartman, sizeof(departman), 1, ptr);
    fclose(ptr);
}

void personelEkle()
{
    system("cls");
    printf("Personel Ekleme Islemi...\n\n");
    personel yeniPersonel;

    printf("Ad Soyad  : ");
    scanf(" %[^\n]", yeniPersonel.adSoyad);

    printf("TC : "); // primary key
    scanf(" %[^\n]", yeniPersonel.personelTC);

    departmanListele();

    printf("Departman Numarasi : ");
    scanf("%d", &yeniPersonel.departmanID);

    printf("Ise Baslama Tarihi : ");
    scanf(" %[^\n]", yeniPersonel.baslamaTarihi);

    printf("Maas : ");
    scanf("%f", &yeniPersonel.maas);

    system("cls");
    printf("Kisisel Bilgileri... \n\n");
    printf("Dogum Tarihi  : ");
    scanf(" %[^\n]", yeniPersonel.kisiselBilgiler.dogumTarihi);
    printf("Dogum Yeri  : ");
    scanf(" %[^\n]", yeniPersonel.kisiselBilgiler.dogumYeri);
    printf("Cinsiyet  : ");
    scanf(" %c", &yeniPersonel.kisiselBilgiler.cinsiyet);
    printf("Medeni Durumu  : ");
    scanf(" %c", &yeniPersonel.kisiselBilgiler.medeniDurum);

    system("cls");
    printf("Iletisim Bilgileri... \n\n");
    printf("Sehir : ");
    scanf(" %[^\n]", yeniPersonel.iletisim.sehir);
    printf("Ilce : ");
    scanf(" %[^\n]", yeniPersonel.iletisim.ilce);
    printf("Adres : ");
    scanf(" %[^\n]", yeniPersonel.iletisim.adres);
    printf("Telefon : ");
    scanf(" %[^\n]", yeniPersonel.iletisim.telefon);
    printf("Eposta : ");
    scanf(" %[^\n]", yeniPersonel.iletisim.eposta);

    FILE *ptr = fopen("personeller.dat", "a+b");
    fwrite(&yeniPersonel, sizeof(personel), 1, ptr);
    fclose(ptr);
    printf("Personel kaydi tamamlandi ! \n");
    departmanGuncelle(yeniPersonel.departmanID, 1); // personel eklenince departmandaki personel sayisi 1 artar
}

void personelAra()
{
    system("cls");
    printf("Personel Arama Islemi...\n\n");
    personel arananPersonel;
    int sonuc = 0;

    char TC[12];
    printf("TC : "); // primary key
    scanf(" %[^\n]", TC);

    FILE *ptr = fopen("personeller.dat", "r+b");
    while (fread(&arananPersonel, sizeof(personel), 1, ptr) == 1)
    {
        if (strcmp(TC, arananPersonel.personelTC) == 0)
        {
            sonuc = 1;
            break;
        }
    }
    fclose(ptr);

    if (sonuc == 0)
    {
        printf("%s TC numarali personel bulunamadi ! \n", TC);
    }
    else
    {
        system("cls");
        printf("GENEL PERSONEL BILGILERI... \n");
        printf("%-20s %-20s %-30s %-20s %-20s \n", "TC", "DEPARTMAN ID", "AD SOYAD", "BASLAMA TARIHI", "MAAS (TL)");
        printf("%-20s %-20d %-30s %-20s %.2f \n", arananPersonel.personelTC, arananPersonel.departmanID, arananPersonel.adSoyad, arananPersonel.baslamaTarihi, arananPersonel.maas);

        printf("\nKISISEL BILGILER... \n");
        printf("%-20s %-20s %-20s %-20s \n", "DOGUM TARIHI", "DOGUM YERI", "CINSIYET", "MEDENI DURUM");
        printf("%-20s %-20s %-20c %-20c \n", arananPersonel.kisiselBilgiler.dogumTarihi, arananPersonel.kisiselBilgiler.dogumYeri, arananPersonel.kisiselBilgiler.cinsiyet, arananPersonel.kisiselBilgiler.medeniDurum);

        printf("\nILETISIM BILGILER... \n");
        printf("%-20s %-20s %-40s %-20s %-30s \n", "SEHIR", "ILCE", "ADRES", "TELEFON", "EPOSTA");
        printf("%-20s %-20s %-40s %-20s %-30s \n", arananPersonel.iletisim.sehir, arananPersonel.iletisim.ilce, arananPersonel.iletisim.adres, arananPersonel.iletisim.telefon, arananPersonel.iletisim.eposta);
    }
}

void personelSil()
{
    system("cls");
    printf("Personel Silme Islemi...\n\n");
    personel silinecekPersonel;
    int sonuc = 0;
    char tercih;

    char TC[12];
    printf("TC : "); // primary key
    scanf(" %[^\n]", TC);

    FILE *ptr = fopen("personeller.dat", "r+b");
    while (fread(&silinecekPersonel, sizeof(personel), 1, ptr) == 1)
    {
        if (strcmp(TC, silinecekPersonel.personelTC) == 0)
        {
            sonuc = 1;
            break;
        }
    }
    if (sonuc == 0)
    {
        fclose(ptr);
        printf("%s TC numarali personel bulunamadi ! \n", TC);
    }
    else
    {
        rewind(ptr);

        system("cls");
        printf("GENEL PERSONEL BILGILERI... \n");
        printf("%-20s %-20s %-30s %-20s %-20s \n", "TC", "DEPARTMAN ID", "AD SOYAD", "BASLAMA TARIHI", "MAAS (TL)");
        printf("%-20s %-20d %-30s %-20s %.2f \n", silinecekPersonel.personelTC, silinecekPersonel.departmanID, silinecekPersonel.adSoyad, silinecekPersonel.baslamaTarihi, silinecekPersonel.maas);
        printf("%s TC numarali personeli silmek istediginize emin misiniz ? [E/e - H/h] ");
        scanf(" %c", &tercih);

        FILE *yedekPtr = fopen("yedek.dat", "w+b");

        if (tercih == 'E' || tercih == 'e')
        {
            while (fread(&silinecekPersonel, sizeof(personel), 1, ptr) == 1)
            {
                if (strcmp(TC, silinecekPersonel.personelTC) != 0)
                {
                    fwrite(&silinecekPersonel, sizeof(personel), 1, yedekPtr);
                }
            }

            fclose(ptr);
            fclose(yedekPtr);

            remove("personeller.dat");
            rename("yedek.dat", "personeller.dat");
            printf("Silme islemi tamamlandi \n");
            departmanGuncelle(silinecekPersonel.departmanID, -1); // personel silince departmandaki personel sayisi 1 azalir
        }
        else
        {
            printf("Silme islemi iptal edildi \n");
        }
        fclose(ptr);
    }
}

void personelListele()
{
    system("cls");
    int departmanNo, sayac = 0;
    personel listelenenPersoneller;

    FILE *ptr = fopen("personeller.dat", "r+b");

    if (ptr == NULL)
    {
        printf("Personel kaydi bulunamadi ! \n");
        return;
    }

    departmanListele();

    printf("Departman ID : ");
    scanf("%d", &departmanNo);

    printf("\nPersonel Listeleme Islemi... \n\n");
    printf("%-20s %-20s %-30s %-20s %-20s \n", "TC", "DEPARTMAN ID", "AD SOYAD", "BASLAMA TARIHI", "MAAS (TL)");
    while (fread(&listelenenPersoneller, sizeof(personel), 1, ptr) == 1)
    {
        if (listelenenPersoneller.departmanID == departmanNo)
        {
            printf("%-20s %-20d %-30s %-20s %.2f \n", listelenenPersoneller.personelTC, listelenenPersoneller.departmanID, listelenenPersoneller.adSoyad, listelenenPersoneller.baslamaTarihi, listelenenPersoneller.maas);
            sayac++;
        }
    }

    fclose(ptr);
    printf("\nBu departmandaki toplam personel sayisi : %d \n ", sayac);
}

void personelMaasGuncelle()
{
    system("cls");
    printf("Personel Maas Guncelleme Islemi... \n\n");
    personel personelMaasGuncelleme;
    char TC[12];
    int sonuc = 0;
    int sayac = 0;

    printf("TC : ");
    scanf(" %[^\n]", TC);

    FILE *ptr = fopen("personeller.dat", "r+b");
    if (ptr == NULL)
    {
        printf("Personel kaydi bulunamadi ! \n");
        return;
    }

    while (fread(&personelMaasGuncelleme, sizeof(personel), 1, ptr) == 1)
    {
        if (strcmp(personelMaasGuncelleme.personelTC, TC) == 0)
        {
            sonuc = 1;
            break;
        }
        sayac++;
    }
    if (sonuc == 0)
    {
        printf("%s TC numarali personel bulunamadi ! \n", TC);
    }
    else
    {
        printf("%-20s %-20s %-30s %-20s %-20s \n", "TC", "DEPARTMAN ID", "AD SOYAD", "BASLAMA TARIHI", "MAAS (TL)");
        printf("%-20s %-20d %-30s %-20s %.2f \n", personelMaasGuncelleme.personelTC, personelMaasGuncelleme.departmanID, personelMaasGuncelleme.adSoyad, personelMaasGuncelleme.baslamaTarihi, personelMaasGuncelleme.maas);

        printf("Yeni Maas : ");
        scanf("%f", &personelMaasGuncelleme.maas);

        rewind(ptr);
        fseek(ptr, (sayac) * sizeof(personel), 0); // ptr'nin gösterdiği ilgili koordinata gider
        fwrite(&personelMaasGuncelleme, sizeof(personel), 1, ptr);
        printf("Maas guncellendi ! \n");
    }
    fclose(ptr);
}

void personelDepartmanDegistir()
{
    system("cls");
    printf("Personel Departman Degistirme Islemi... \n\n");
    personel personelDepartmanDegistirme;
    char TC[12];
    int sonuc = 0;
    int sayac = 0;

    printf("TC : ");
    scanf(" %[^\n]", TC);

    FILE *ptr = fopen("personeller.dat", "r+b");
    if (ptr == NULL)
    {
        printf("Personel kaydi bulunamadi ! \n");
        return;
    }

    // Personeli bul
    while (fread(&personelDepartmanDegistirme, sizeof(personel), 1, ptr) == 1)
    {
        if (strcmp(personelDepartmanDegistirme.personelTC, TC) == 0)
        {
            sonuc = 1;
            break;
        }
        sayac++;
    }

    if (sonuc == 0)
    {
        printf("%s TC numarali personel bulunamadi ! \n", TC);
    }
    else
    {
        printf("%-20s %-20s %-30s %-20s %-20s \n", "TC", "DEPARTMAN ID", "AD SOYAD", "BASLAMA TARIHI", "MAAS (TL)");
        printf("%-20s %-20d %-30s %-20s %.2f \n", personelDepartmanDegistirme.personelTC, personelDepartmanDegistirme.departmanID, personelDepartmanDegistirme.adSoyad, personelDepartmanDegistirme.baslamaTarihi, personelDepartmanDegistirme.maas);

        int eskiDepartmanID = personelDepartmanDegistirme.departmanID;

        departmanListele();

        printf("Yeni Departman ID: ");
        scanf("%d", &personelDepartmanDegistirme.departmanID);

        // Dosya üzerinde direkt güncelle
        fseek(ptr, (sayac) * sizeof(personel), SEEK_SET);
        fwrite(&personelDepartmanDegistirme, sizeof(personel), 1, ptr);
        printf("%s TC numarali personelin departmani degistirildi ! \n", personelDepartmanDegistirme.personelTC);

        departmanGuncelle(eskiDepartmanID, -1);                        // personel departman değiştirdiğinde eski departmandaki personel sayısı 1 azalır
        departmanGuncelle(personelDepartmanDegistirme.departmanID, 1); // personel departman değiştirdiğinde yeni departmandaki personel sayısı 1 artar
    }

    fclose(ptr);
}

void personelIslemleri()
{
    int secim = personelMenu();
    system("cls");

    while (secim != 0)
    {
        switch (secim)
        {
        case 1:
            personelEkle();
            break;
        case 2:
            personelAra();
            break;
        case 3:
            personelSil();
            break;
        case 4:
            personelListele();
            break;
        case 5:
            personelMaasGuncelle();
            break;
        case 6:
            personelDepartmanDegistir();
            break;
        default:
            printf("Hatali secim yaptiniz ! \n");
        }
        secim = personelMenu();
    }
    printf("Personel Islemlerinden Ciktiniz... \n");
}

int menu()
{
    int secim;
    printf("\n\n\t PERSONEL ORGANIZASYON OTOMASYONU \n");
    printf("\n\t1- DEPARTMAN ISLEMLERI\n");
    printf("\n\t2- PERSONEL ISLEMLERI\n");
    printf("\n\t0- PROGRAMI KAPAT\n");

    printf("Seciminiz : ");
    scanf("%d", &secim);
    return secim;
}

int main()
{
    int secim = menu();
    system("cls");

    while (secim != 0)
    {
        switch (secim)
        {
        case 1:
            departmanIslemleri();
            break;
        case 2:
            personelIslemleri();
            break;
        default:
            printf("Hatali secim yaptiniz ! \n");
        }
        secim = menu();
    }
    printf("Programi Kapattiniz... \n");

    return 0;
}