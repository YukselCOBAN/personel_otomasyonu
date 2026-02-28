# Personel Organizasyon Otomasyonu

## Açıklama
Bu proje, bir organizasyondaki departman ve personel yönetimini sağlayan basit bir C programıdır.  
Dosya tabanlı veri yönetimi kullanır ve kullanıcı dostu menü sistemi ile işlemleri kolaylaştırır.

---

## Özellikler

### Departman İşlemleri
- Departman ekleme
- Departman düzenleme
- Departman silme (personel yoksa)
- Departman listeleme

### Personel İşlemleri
- Personel ekleme
- Personel arama (TC numarasına göre)
- Personel silme
- Personel listeleme (departmana göre)
- Personel maaş güncelleme
- Personel departman değiştirme

### Genel Özellikler
- Dosya tabanlı veri yönetimi (.dat dosyaları)
- Yapı (struct) kullanımı ile veri organizasyonu
- Departmandaki personel sayısını otomatik güncelleme
- Basit ve kullanıcı dostu menü sistemi

---

## Kullanılan Yapılar (Struct'lar)

### 1. Departman Yapısı
```c
typedef struct Departman
{
    int departmanID;         // Departman numarası (ID)
    char departmanAdi[30];   // Departman adı
    int personelSayisi;      // Departmandaki personel sayısı
} departman;

typedef struct Iletisim
{
    char sehir[20];      // Şehir
    char ilce[20];       // İlçe
    char adres[40];      // Adres
    char telefon[15];    // Telefon numarası
    char eposta[30];     // E-posta adresi
} iletisim;

typedef struct KisiselBilgiler
{
    char dogumTarihi[20]; // Doğum tarihi
    char dogumYeri[30];   // Doğum yeri
    char cinsiyet;        // Cinsiyet (E/K)
    char medeniDurum;     // Medeni durum (E/B)
} kisiselBilgiler;

typedef struct Personel
{
    char personelTC[12];           // TC kimlik numarası (primary key)
    int departmanID;               // Departman ID
    char adSoyad[30];              // Ad Soyad
    char baslamaTarihi[20];        // İşe başlama tarihi
    float maas;                    // Maaş

    kisiselBilgiler kisiselBilgiler;  // Kişisel bilgiler
    iletisim iletisim;                 // İletişim bilgileri
} personel;

---

## Dosya Yapısı

| Dosya Adı                  | Açıklama                                      |
|-----------------------------|-----------------------------------------------|
| `departmanlar.dat`          | Departman kayıtları                           |
| `personeller.dat`           | Personel kayıtları                            |
| `departmanNumaralari.dat`   | Departman ID numaralarını tutar               |
| `yedek.dat`                 | Personel silme işleminde geçici yedek        |
| `silinenler.dat`            | Departman silme işleminde geçici yedek       |

---

## Geliştirme Notları
- Program **struct içi struct** kullanımı ile veri bütünlüğü sağlar.  
- Dosya işlemleri **binary modda** yapılmaktadır (`rb`, `wb`, `ab`, vb.).  
- **Departman silme** işlemi yalnızca departmanda personel yoksa yapılabilir.  
- Personel **departman değiştirdiğinde** eski departmandaki personel sayısı 1 azalır, yeni departmandaki sayısı 1 artar.  
- Program, **Windows** için `system("cls")` ile ekran temizler; Linux/Mac kullanıcıları için `system("clear")` olarak değiştirilmelidir.  