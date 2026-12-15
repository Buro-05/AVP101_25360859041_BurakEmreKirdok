#include <stdio.h>
#include <stdlib.h>
#include <limits.h> // Veri türlerinin alabileceği minimum ve maksimum değerleri öğrenmemizi sağlayan standart kütüphaneyi programa dâhil etmek amacıyla eklenmiştir.

#define MALZEME_SAYISI 8
#define SATIR_BOYUTU 256
#define GIRDI_SINIRI 1e12

//-------------------Malzeme Dizileri-------------------

const double ozgul_isi[MALZEME_SAYISI] = {900, 385, 450, 235, 129, 128, 523, 840};

const double ozkutle[MALZEME_SAYISI] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};

const double boyca_uzama_katsayisi[MALZEME_SAYISI] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};

const double isi_iletkenligi[MALZEME_SAYISI] = {237, 401, 80, 429, 318, 35, 22, 1.0};

const char *malzemeler[MALZEME_SAYISI] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};

const double oz_isi_su = 4186;

int deney_sayisi = 0;


//-------------------Fonksiyon Prototipleri-------------------

double negatif_kontrol(double deger);
void girdi_bitti(void);
int satir_oku(char *tampon, int boyut);
double sayi_oku(const char *istem);
double pozitif_oku(const char *istem);
long secim_oku(void);

int kucuk_deger_var(const double *sonuclar, int n);
int hepsi_ayni_mi(const double *sonuclar, int max_indis, int min_indis);

double *isi_miktari_hesaplama(
    const double *oz_isi,
    const double *mass,
    const double *delta_T
);

double *sicaklik_degisimi_hesaplama(
    const double *oz_isi,
    const double *mass,
    const double *isi_miktari
);

double *kutle_olcumu_hesaplama(
    const double *hacim,
    const double *oz_kutle
);

double *isi_sigasi_hesaplama(
    const double *hacim,
    const double *oz_kutle,
    const double *oz_isi
);

double *boyca_uzama_hesaplama(
    const double *uzama_katsayisi,
    const double *ilk_uzunluk,
    const double *delta_T
);

double *hacimce_genlesme_hesaplama(
    const double *uzama_katsayisi,
    const double *hacim,
    const double *delta_T
);

double *isi_iletimi_hesaplama(
    const double *iletkenlik,
    const double *kesit_alani,
    const double *sicaklik_farki,
    const double *kalinlik
);

double *isitici_suresi_hesaplama(
    const double *mass,
    const double *oz_isi,
    const double *power,
    const double *delta_T
);

double *isil_denge_hesaplama(
    const double *ozgul_isi,
    const double *mass_cisim,
    const double *cisim_T,
    const double *mass_su,
    const double *su_T
);

void en_buyuk_en_kucuk(
    const double *sonuclar,
    int *max_indis,
    int *min_indis,
    int n
);

void sure_yazdir(double sure_saniye);
void uzama_yazdir(double uzama_mm);


//-------------------Yardimci Fonksiyonlar-------------------

double negatif_kontrol(double deger)
{
    return (deger < 0) ? -deger : deger + 0.0;
}


void girdi_bitti(void)
{
    printf("\nGirdi akisi kapandi, program sonlandiriliyor.\n");
    printf("Yapilan deney sayisi : %d\n", deney_sayisi);
    exit(0);
}


int satir_oku(char *tampon, int boyut)
{
    char *p;
    int ch;

    if (fgets(tampon, boyut, stdin) == NULL) {
        return 0;
    }

    for (p = tampon; *p != '\0' && *p != '\n'; p++) {
    }

    if (*p == '\n') {
        *p = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    return 1;
}


double sayi_oku(const char *istem)
{
    char satir[SATIR_BOYUTU];
    char *p, *son;
    double deger;

    while (1) {

        printf("%s", istem);

        if (!satir_oku(satir, SATIR_BOYUTU)) {
            girdi_bitti();
        }

        for (p = satir; *p != '\0'; p++) {
            if (*p == ',') {
                *p = '.';
            }
        }

        deger = strtod(satir, &son);

        while (*son == ' ' || *son == '\t') {
            son++;
        }

        if (son != satir && *son == '\0' &&
            deger >= -GIRDI_SINIRI && deger <= GIRDI_SINIRI) {
            return deger;
        }

        printf("Gecerli bir sayi giriniz!\n");
    }
}


double pozitif_oku(const char *istem)
{
    double deger = sayi_oku(istem);

    if (deger < 0) {
        printf("Negatif deger girildi, mutlak degeri kullanilacak.\n");
    }

    return negatif_kontrol(deger);
}


long secim_oku(void)
{
    char satir[SATIR_BOYUTU];
    char *son;
    long secim;

    printf("Deney Numarasini Seciniz (0-9): ");

    if (!satir_oku(satir, SATIR_BOYUTU)) {
        girdi_bitti();
    }

    secim = strtol(satir, &son, 10);

    while (*son == ' ' || *son == '\t') {
        son++;
    }

    if (son == satir || *son != '\0') {
        return -1;
    }

    return secim;
}


int kucuk_deger_var(const double *sonuclar, int n)
{
    for (int i = 0; i < n; i++) {

        double mutlak = (*(sonuclar + i) < 0)
                        ? -*(sonuclar + i)
                        : *(sonuclar + i);

        if (mutlak > 0 && mutlak < 0.005) {
            return 1;
        }
    }

    return 0;
}


int hepsi_ayni_mi(const double *sonuclar, int max_indis, int min_indis)
{
    return *(sonuclar + max_indis) == *(sonuclar + min_indis);
}


//-------------------Isi Miktari Deneyi-------------------

double *isi_miktari_hesaplama(
    const double *oz_isi,
    const double *mass,
    const double *delta_T
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek Ayirimi Basarisiz Olmustur!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*mass) * (*(oz_isi + i)) * (*delta_T);
    }

    return sonuclar;
}


//-------------------Sicaklik Degisimi Deneyi-------------------

double *sicaklik_degisimi_hesaplama(
    const double *oz_isi,
    const double *mass,
    const double *isi_miktari
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek Ayirimi Basarisiz Olmustur!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*isi_miktari) / ((*mass) * (*(oz_isi + i)));
    }

    return sonuclar;
}


//-------------------Kutle Olcumu Deneyi-------------------

double *kutle_olcumu_hesaplama(
    const double *hacim,
    const double *oz_kutle
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek Ayirimi Basarisiz Olmustur!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(oz_kutle + i)) * (*hacim);
    }

    return sonuclar;
}

//-------------------Isı Sığası Deneyi-------------------

double *isi_sigasi_hesaplama(
    const double *ozkutle,
    const double *ozgul_isi,
    const double *hacim
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) = (*(ozkutle + i)) * (*hacim) * (*(ozgul_isi + i));
    }

    return sonuclar;
}

//-------------------Boyca Uzama Deneyi-------------------

double *boyca_uzama_hesaplama(
        const double *boyca_uzama_katsayisi,
        const double *ilk_uzunluk,
        const double *sicaklik_degisim
        )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) = (*(boyca_uzama_katsayisi + i)) * (*ilk_uzunluk) * (*sicaklik_degisim) * 1000.0;
    }

    return sonuclar;
}

//-------------------Hacimce Genleşme Deneyi-------------------

double *hacimce_genlesme_hesaplama(
        const double *boyca_uzama_katsayisi,
        const double *ilk_hacim,
        const double *sicaklik_degisim)
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) = 3.0 *
                          (*(boyca_uzama_katsayisi + i)) *
                          (*ilk_hacim) *
                          (*sicaklik_degisim) * 1000000.0;
    }

    return sonuclar;
}

//-------------------Isı İletimi Deneyi-------------------

double *isi_iletimi_hesaplama(
    const double *isi_iletkenligi,
    const double *kesit_alani,
    const double *sicaklik_farki,
    const double *kalinlik
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL){
        printf("Bellek ayrilamadi!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++){
        *(sonuclar + i) = (*(isi_iletkenligi + i)) * (*kesit_alani) * (*sicaklik_farki) / (*kalinlik);
    }

    return sonuclar;
}

//-------------------Isıtıcı Süresi Deneyi-------------------

double *isitici_suresi_hesaplama(
    const double *ozgul_isi,
    const double *kutle,
    const double *sicaklik_degisim,
    const double *guc
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL){
        printf("Bellek ayrilamadi!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++){
        *(sonuclar + i) = (*(ozgul_isi + i)) * (*kutle) * (*sicaklik_degisim) / (*guc);
    }

    return sonuclar;
}

//-------------------Isıl Denge (Kalorimetre) Deneyi-------------------

double *isil_denge_hesaplama(
    const double *ozgul_isi,
    const double *malzeme_kutlesi,
    const double *malzeme_sicakligi,
    const double *su_kutlesi,
    const double *su_sicakligi
    )
{
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL){
        printf("Bellek ayrilamadi!\n");
        return NULL;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++){
        double pay = ((*malzeme_kutlesi) * (*(ozgul_isi + i)) * (*malzeme_sicakligi)) + ((*su_kutlesi) * oz_isi_su * (*su_sicakligi));

        double payda = ((*malzeme_kutlesi) * (*(ozgul_isi + i))) + ((*su_kutlesi) * oz_isi_su);

        if (payda == 0.0){
            *(sonuclar + i) = 0.0;
        }
        else{
            *(sonuclar + i) = pay / payda;
        }
    }

    return sonuclar;
}

//---------------------------------------------------------------------

void en_buyuk_en_kucuk(
    const double *sonuclar,
    int *max_indis,
    int *min_indis,
    int n
    )
{
    *max_indis = 0;
    *min_indis = 0;

    for (int i = 1; i < n; i++){
        if (*(sonuclar + i) > *(sonuclar + *max_indis)){
            *max_indis = i;
        }

        if (*(sonuclar + i) < *(sonuclar + *min_indis)){
            *min_indis = i;
        }
    }
}

void deney_tutanagi_yazdir(
    const double *sonuclar,
    const char *birim,
    int n
    )
{
    int max_indis;
    int min_indis;

    en_buyuk_en_kucuk(sonuclar, &max_indis, &min_indis, n);

    printf("\n%-15s | %20s\n", "Malzeme", "Sonuc");
    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

    for (int i = 0; i < n; i++){
        printf("%-15s | %17.2f %s\n",
               *(malzemeler + i),
               *(sonuclar + i),
               birim);
    }

    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

    if (hepsi_ayni_mi(sonuclar, max_indis, min_indis)){
        printf("Tum malzemelerin sonucu aynidir: %.2f %s\n",
               *(sonuclar + max_indis), birim);
    }
    else{
        printf("En buyuk sonuc : %s (%.2f %s)\n",
               *(malzemeler + max_indis),
               *(sonuclar + max_indis),
               birim);

        printf("En kucuk sonuc : %s (%.2f %s)\n",
               *(malzemeler + min_indis),
               *(sonuclar + min_indis),
               birim);
    }

    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
}

void sure_yazdir(double sure_saniye)
{
    if (sure_saniye > 0.0 && sure_saniye < 0.005) {
        printf("%.2f ms (%.2f s; ", sure_saniye * 1000.0, sure_saniye);
    } else {
        printf("%.2f s (", sure_saniye);
    }

    /* Uc degerlerde tam sayiya donusum tasmasin. */
    if (sure_saniye / 60.0 >= (double)ULLONG_MAX) {
        printf("%.2e dakika)", sure_saniye / 60.0);
        return;
    }

    {
        unsigned long long dakika = (unsigned long long)(sure_saniye / 60.0);
        double kalan_saniye = sure_saniye - ((double)dakika * 60.0);
        printf("%02llu:%05.2f)", dakika, kalan_saniye);
    }
}

void uzama_yazdir(double uzama_mm)
{
    if (uzama_mm != 0.0 && uzama_mm < 0.005 && uzama_mm > -0.005) {
        printf("%.2e mm", uzama_mm);
    } else {
        printf("%.2f mm", uzama_mm);
    }
}

//---------------------------------------------------------------------

void tutanak_basligi_yazdir(
    const char *ad,
    const char *soyad,
    const char *sicil_no,
    const char *deney_adi
    )
{
    printf("\n-<>-=-<>-=-<>-< DENEY TUTANAGI >-<>-=-<>-=-<>-\n");

    printf("Muhendis Adi       : %s\n", ad);
    printf("Muhendis Soyadi    : %s\n", soyad);
    printf("Laboratuvar Sicil  : %s\n", sicil_no);

    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
    printf("Deney              : %s\n", deney_adi);
    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
}
//======================================================================================//
int main()
{
    double *sonuclar = NULL;

    char muhendis_adi[101];
    char muhendis_soyadi[101];
    char laboratuvar_no[51];

    double mass, delta_T, isi_miktari, hacim, ilk_uzunluk;
    double kalinlik, kesit_alani, ilk_T, son_T, power;
    double mass_cisim, mass_su, cisim_T, su_T;

    long deney_numarasi;

    printf("Muhendisin Adi: ");
    if (!satir_oku(muhendis_adi, sizeof(muhendis_adi)))
        girdi_bitti();

    printf("Muhendisin Soyadi: ");
    if (!satir_oku(muhendis_soyadi, sizeof(muhendis_soyadi)))
        girdi_bitti();

    printf("Laboratuvar Sicil Numarasi: ");
    if (!satir_oku(laboratuvar_no, sizeof(laboratuvar_no)))
        girdi_bitti();


    while (1){

        printf("\n1- Isi Miktari Deneyi\n");
        printf("2- Sicaklik Degisimi Deneyi\n");
        printf("3- Kutle Olcum Deneyi\n");
        printf("4- Isi Sigasi Deneyi\n");
        printf("5- Boyca Uzama Deneyi\n");
        printf("6- Hacimce Genlesme Deneyi\n");
        printf("7- Isi Iletimi Deneyi\n");
        printf("8- Isitici Suresi Deneyi\n");
        printf("9- Isil Denge (Kalorimetre) Deneyi\n");

        printf("\n0- Cikis\n");

        deney_numarasi = secim_oku();

        if (deney_numarasi == 0)
            break;

        switch(deney_numarasi){

//----------------------------------Isi Miktari Deneyi----------------------------------

            case 1:{

                mass = pozitif_oku("Kutle (kg): ");

                printf("Sicaklik Degisimi (Delta T): ");
                delta_T = sayi_oku("");

                sonuclar = isi_miktari_hesaplama(ozgul_isi, &mass, &delta_T);

                if (sonuclar != NULL) {

                    const char *durum;

                    if (delta_T > 0)
                        durum = "Cisim isi aldi.";
                    else if (delta_T < 0)
                        durum = "Cisim isi verdi.";
                    else
                        durum = "Sicaklik degismedi.";

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Kutle = %.2f kg, Delta T = %.2f C",
                             mass, delta_T);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Isi Miktari"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: %s\n", durum);

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "J",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Sicaklik Degisimi Deneyi----------------------------------

            case 2:{

                while (1){

                    mass = pozitif_oku("Kutle (kg): ");

                    if (mass != 0)
                        break;

                    printf("Kutle sifir olamaz!\n");
                }

                printf("Cisme Verilen Isi (Q Joule): ");
                isi_miktari = sayi_oku("");

                sonuclar = sicaklik_degisimi_hesaplama(
                    ozgul_isi, &mass, &isi_miktari
                );

                if (sonuclar != NULL) {

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Kutle = %.2f kg, Isi Miktari = %.2f J",
                             mass, isi_miktari);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Sicaklik Degisimi"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: Hesaplama tamamlandi.\n");

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "C",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Kutle Olcum Deneyi----------------------------------

            case 3:{

                hacim = pozitif_oku("Hacim (m^3): ");

                sonuclar = kutle_olcumu_hesaplama(&hacim, ozkutle);

                if (sonuclar != NULL) {

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Hacim = %.4f m^3", hacim);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Kutle Olcumu"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: Hesaplama tamamlandi.\n");

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "kg",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Isi Sigasi Deneyi----------------------------------

            case 4:{

                hacim = pozitif_oku("Hacim (m^3): ");

                sonuclar = isi_sigasi_hesaplama(
                    ozkutle, ozgul_isi, &hacim
                );

                if (sonuclar != NULL) {

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Hacim = %.4f m^3", hacim);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Isi Sigasi"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: Hesaplama tamamlandi.\n");

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "J/K",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Boyca Uzama Deneyi----------------------------------

            case 5:{

                ilk_uzunluk = pozitif_oku("Ilk uzunluk (m): ");

                printf("Sicaklik Degisimi (Delta T): ");
                delta_T = sayi_oku("");

                sonuclar = boyca_uzama_hesaplama(
                    boyca_uzama_katsayisi,
                    &ilk_uzunluk,
                    &delta_T
                );

                if (sonuclar != NULL) {

                    int max_indis, min_indis;

                    en_buyuk_en_kucuk(
                        sonuclar,
                        &max_indis,
                        &min_indis,
                        MALZEME_SAYISI
                    );

                    const char *durum;

                    if (delta_T > 0)
                        durum = "Cisim uzadi.";
                    else if (delta_T < 0)
                        durum = "Cisim kisaldi.";
                    else
                        durum = "Uzunluk degismedi.";

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Ilk uzunluk = %.4f m, Delta T = %.2f C",
                             ilk_uzunluk, delta_T);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Boyca Uzama"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: %s\n", durum);

                    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

                    for (int i = 0; i < MALZEME_SAYISI; i++){

                        double son_uzunluk =
                            ilk_uzunluk + (*(sonuclar + i) / 1000.0);

                        printf("%-10s : Uzama = ", *(malzemeler + i));
                        uzama_yazdir(*(sonuclar + i));
                        printf(" | Son Uzunluk = %.6f m\n", son_uzunluk);
                    }

                    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

                    if (hepsi_ayni_mi(sonuclar, max_indis, min_indis)){

                        printf("Tum malzemelerin uzama miktari aynidir: ");
                        uzama_yazdir(*(sonuclar + max_indis));
                        printf("\n");
                    }
                    else{

                        printf("En yuksek uzama : %s (", *(malzemeler + max_indis));
                        uzama_yazdir(*(sonuclar + max_indis));
                        printf(")\n");

                        printf("En dusuk uzama : %s (", *(malzemeler + min_indis));
                        uzama_yazdir(*(sonuclar + min_indis));
                        printf(")\n");
                    }

                    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Hacimce Genlesme Deneyi----------------------------------

            case 6:{

                hacim = pozitif_oku("Hacim (m^3): ");

                printf("Sicaklik Degisimi (Delta T): ");
                delta_T = sayi_oku("");

                sonuclar = hacimce_genlesme_hesaplama(
                    boyca_uzama_katsayisi,
                    &hacim,
                    &delta_T
                );

                if (sonuclar != NULL) {

                    const char *durum;

                    if (delta_T > 0)
                        durum = "Cisim genlesti.";
                    else if (delta_T < 0)
                        durum = "Cisim buzuldu.";
                    else
                        durum = "Hacim degismedi.";

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Ilk hacim = %.4f m^3, Delta T = %.2f C",
                             hacim, delta_T);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Hacimce Genlesme"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: %s\n", durum);

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "cm^3",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Isi Iletimi Deneyi----------------------------------

            case 7:{

                while (1){

                    kalinlik = pozitif_oku("Kalinlik (m): ");

                    if (kalinlik != 0)
                        break;

                    printf("Kalinlik sifir olamaz!\n");
                }

                kesit_alani = pozitif_oku("Kesit Alani (m^2): ");

                printf("Sicak Tarafin Sicakligi (C): ");
                ilk_T = sayi_oku("");

                printf("Soguk Tarafin Sicakligi (C): ");
                son_T = sayi_oku("");

                sonuclar = isi_iletimi_hesaplama(
                    isi_iletkenligi,
                    &kesit_alani,
                    &(double){ilk_T - son_T},
                    &kalinlik
                );

                if (sonuclar != NULL) {

                    char deney_detayi[200];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Kesit alani = %.4f m^2, Kalinlik = %.4f m, Sicak taraf = %.2f C, Soguk taraf = %.2f C",
                             kesit_alani, kalinlik, ilk_T, son_T);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Isi Iletimi"
                    );

                    printf("%s\n", deney_detayi);

                    if (ilk_T > son_T)
                        printf("Durum: Isi sicak taraftan soguk tarafa aktarildi.\n");
                    else if (ilk_T < son_T)
                        printf("Durum: Isi aktarim yonu tersine dondu.\n");
                    else
                        printf("Durum: Sicaklik farki olmadigi icin isi aktarimi yok.\n");

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "W",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Isitici Suresi Deneyi----------------------------------

            case 8:{

                mass = pozitif_oku("Kutle (kg): ");

                while (1){

                    printf("Sicaklik Degisimi (Delta T): ");
                    delta_T = sayi_oku("");

                    if (delta_T >= 0)
                        break;

                    printf("Sicaklik degisimi negatif olamaz!\n");
                }

                while (1){

                    power = pozitif_oku("Guc Degeri (W): ");

                    if (power != 0)
                        break;

                    printf("Guc sifir olamaz!\n");
                }

                sonuclar = isitici_suresi_hesaplama(
                    ozgul_isi,
                    &mass,
                    &delta_T,
                    &power
                );

                if (sonuclar != NULL) {

                    int max_indis, min_indis;

                    en_buyuk_en_kucuk(
                        sonuclar,
                        &max_indis,
                        &min_indis,
                        MALZEME_SAYISI
                    );

                    char deney_detayi[150];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Kutle = %.2f kg, Delta T = %.2f C, Guc = %.2f W",
                             mass, delta_T, power);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Isitici Suresi"
                    );

                    printf("%s\n", deney_detayi);

                    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

                    for (int i = 0; i < MALZEME_SAYISI; i++){

                        double sure = *(sonuclar + i);

                        printf("%-10s : ", *(malzemeler + i));
                        sure_yazdir(sure);
                        printf("\n");
                    }

                    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

                    printf("En buyuk sure : %s : ", *(malzemeler + max_indis));
                    sure_yazdir(*(sonuclar + max_indis));
                    printf("\n");

                    printf("En kucuk sure : %s : ", *(malzemeler + min_indis));
                    sure_yazdir(*(sonuclar + min_indis));
                    printf("\n");

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

//----------------------------------Isil Denge (Kalorimetre) Deneyi----------------------------------

            case 9:{

                mass_cisim = pozitif_oku("Cismin Kutlesi (kg): ");

                printf("Cismin Sicakligi (C): ");
                cisim_T = sayi_oku("");

                mass_su = pozitif_oku("Suyun Kutlesi (kg): ");

                printf("Suyun Sicakligi (C): ");
                su_T = sayi_oku("");

                while (mass_cisim == 0 && mass_su == 0){

                    printf("Iki kutle ayni anda sifir olamaz!\n");

                    mass_cisim = pozitif_oku("Cismin Kutlesi (kg): ");
                    mass_su = pozitif_oku("Suyun Kutlesi (kg): ");
                }

                sonuclar = isil_denge_hesaplama(
                    ozgul_isi,
                    &mass_cisim,
                    &cisim_T,
                    &mass_su,
                    &su_T
                );

                if (sonuclar != NULL) {

                    const char *durum;

                    if (mass_cisim == 0 || mass_su == 0)
                        durum = "Isil etkilesim gerceklesmedi.";
                    else if (cisim_T > su_T)
                        durum = "Malzeme isi verdi, su isi aldi.";
                    else if (cisim_T < su_T)
                        durum = "Malzeme isi aldi, su isi verdi.";
                    else
                        durum = "Isi alisverisi olmadi.";

                    char deney_detayi[200];

                    snprintf(deney_detayi, sizeof(deney_detayi),
                             "Malzeme kutlesi = %.2f kg, Malzeme sicakligi = %.2f C, Su kutlesi = %.2f kg, Su sicakligi = %.2f C",
                             mass_cisim, cisim_T, mass_su, su_T);

                    tutanak_basligi_yazdir(
                        muhendis_adi,
                        muhendis_soyadi,
                        laboratuvar_no,
                        "Isil Denge"
                    );

                    printf("%s\n", deney_detayi);
                    printf("Durum: %s\n", durum);

                    deney_tutanagi_yazdir(
                        sonuclar,
                        "C",
                        MALZEME_SAYISI
                    );

                    deney_sayisi++;

                    free(sonuclar);
                    sonuclar = NULL;
                }

                break;
            }

            default:{

                printf("Deney numarasini 0-9 araligindan seciniz!\n");
                break;
            }
        }
    }

    printf("\nProgram sonlandiriliyor.\n");
    printf("Yapilan deney sayisi: %d\n", deney_sayisi);

    return 0;
}

