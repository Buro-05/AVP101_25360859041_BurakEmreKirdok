# Isı Deneyleri Simülasyonu

Algoritmalar ve Programlama dersi için C diliyle hazırlanmış, konsol tabanlı ısıl deney simülasyonu.

## Öğrenci

- **Ad Soyad:** Burak Emre Kırdök
- **Öğrenci No:** 25360859041
- **Çalışma:** Bireysel

## İçerik

- `AvP_Odevi_Isi_Deneyleri.c` — kaynak kod
- `Isı_Deneyleri_Proje_Raporu.pdf` — rapor ve deney ekran görüntüleri
- `Isı_Deneyleri_Proje_Raporu.docx` — düzenlenebilir rapor
- `ekran_goruntuleri/` — program çalıştırma çıktıları

## Deneyler

1. Isı miktarı
2. Sıcaklık değişimi
3. Kütle ölçümü
4. Isı sığası
5. Boyca uzama
6. Hacimce genleşme
7. Isı iletimi
8. Isıtıcı süresi
9. Isıl denge (kalorimetre)

Program her deneyde sekiz malzemenin sonuçlarını hesaplar ve en yüksek/en düşük sonucu veren malzemeyi raporlar.

## Derleme ve çalıştırma

GCC bulunan bir ortamda:

```sh
gcc -std=c11 -Wall -Wextra AvP_Odevi_Isi_Deneyleri.c -o isi_deneyleri
./isi_deneyleri
```

Windows'ta GCC ile:

```sh
gcc -std=c11 -Wall -Wextra AvP_Odevi_Isi_Deneyleri.c -o isi_deneyleri.exe
isi_deneyleri.exe
```

## Notlar

- Ondalık girişlerde nokta veya virgül kullanılabilir.
- Negatif girilen kütle, boyut, alan, hacim ve güç değerleri mutlak değere çevrilir.
- Sıfıra bölme oluşturacak değerler yeniden istenir.
- Menüde `0` seçilerek programdan çıkılır.
- **GitHub deposu:** https://github.com/Buro-05/AVP101_25360859041_BurakEmreKirdok

