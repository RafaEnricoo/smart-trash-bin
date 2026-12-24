<div align="center">

![Smart Trash Bin, Tempat Sampah Pintar Otomatis](docs/banner.png)

# Smart Trash Bin

### Tempat Sampah Pintar Otomatis

**Buang sampah tanpa sentuh. Dekatkan tangan, tutup terbuka. Saat penuh, layar memberi tahu.**

![Arduino Uno](https://img.shields.io/badge/board-Arduino%20Uno-1f6e8c)
![C++](https://img.shields.io/badge/bahasa-C%2B%2B-1577d4)
![Sensor](https://img.shields.io/badge/sensor-2%20ultrasonik-2f9e55)
![Servo](https://img.shields.io/badge/servo-SG90-e07b16)

[Kode program](smart_trash_bin/smart_trash_bin.ino) · [Skema rangkaian](#rangkaian) · [Video demo](media/demo.mp4) · [Laporan (PDF)](docs/laporan-tempat-sampah-pintar.pdf)

| Tangan mendekat, tutup terbuka | Penuh, tutup tidak dibuka |
|:---:|:---:|
| ![Tutup terbuka lalu menutup sendiri](media/demo-buka-tutup.gif) | ![Layar menampilkan sampah telah penuh](media/demo-penuh.gif) |

</div>

> **English summary.** A touch-free trash bin built with an Arduino Uno. An outer ultrasonic sensor opens the lid when a hand comes within 45 cm, an inner sensor detects when the bin is full, and a 16x2 LCD guides the user. It was a group project for the Digital Engineering and Embedded Systems course at Politeknik Negeri Semarang.

## Daftar isi

- [Cara kerja](#cara-kerja)
- [Komponen](#komponen)
- [Rangkaian](#rangkaian)
- [Alur program](#alur-program)
- [Cara memasang](#cara-memasang)
- [Menyesuaikan pengaturan](#menyesuaikan-pengaturan)
- [Foto alat](#foto-alat)
- [Batasan](#batasan)
- [Struktur repo](#struktur-repo)
- [Penyusun](#penyusun)

## Cara kerja

![Diagram blok](docs/diagram/diagram-blok.png)

1. Sensor luar mengukur jarak benda di depan tempat sampah. Dalam jarak 45 cm, servo membuka tutup.
2. Layar menampilkan "Silakan Buang Sampah Anda" selama tangan masih ada.
3. Setelah tangan menjauh, sistem menunggu 3 detik lalu menutup tutup dan menampilkan "Terima Kasih!".
4. Sensor dalam mengukur jarak ke tumpukan sampah. Jika 15 cm atau kurang, layar menampilkan "Sampah telah penuh" dan tutup tidak dibuka.

## Komponen

| Komponen | Jumlah | Fungsi |
|---|:---:|---|
| Arduino Uno | 1 | Pengendali |
| Sensor ultrasonik HY-SRF05 | 1 | Sensor luar, mendeteksi tangan |
| Sensor ultrasonik HC-SR04 | 1 | Sensor dalam, menghadap ke bawah untuk mendeteksi sampah penuh |
| Servo SG90 | 1 | Menggerakkan tutup lewat batang penarik |
| LCD I2C 16x2 | 1 | Menampilkan petunjuk dan peringatan |
| Breadboard mini | 1 | Membagi jalur 5V dan GND |
| Kabel jumper | secukupnya | Male to male dan male to female |
| Tempat sampah bertutup ayun | 1 | Badan alat |

## Rangkaian

![Diagram rangkaian](docs/diagram/wiring.png)

| Modul | Pin modul | Pin Arduino |
|---|---|---|
| Sensor luar | TRIG | D10 |
| Sensor luar | ECHO | D11 |
| Sensor dalam | TRIG | D6 |
| Sensor dalam | ECHO | D7 |
| Servo | Sinyal | D9 |
| LCD I2C | SDA | A4 |
| LCD I2C | SCL | A5 |
| Semua modul | VCC dan GND | 5V dan GND |

Pin OUT pada HY-SRF05 dibiarkan kosong. Warna kabel pada gambar dipilih agar mudah dibaca dan tidak sama dengan kabel pada alat.

## Alur program

Program memakai tiga status. Setiap putaran, kedua sensor dibaca lebih dulu, lalu status menentukan tindakan berikutnya.

![Diagram status](docs/diagram/state.png)

<details>
<summary><b>Diagram alir lengkap</b></summary>

![Diagram alir](docs/diagram/flowchart.png)

</details>

## Cara memasang

1. Rakit rangkaian sesuai [skema](#rangkaian).
2. Di Arduino IDE, pasang library **Servo** dan **LiquidCrystal I2C** (Frank de Brabander) lewat *Library Manager*.
3. Buka [`smart_trash_bin/smart_trash_bin.ino`](smart_trash_bin/smart_trash_bin.ino), lalu pilih board **Arduino Uno** dan port-nya.
4. Unggah program. Layar menampilkan "Tempat Sampah Otomatis Ready" selama 2 detik, lalu alat siap dipakai.

Atau dengan Arduino CLI (ganti `COM3` dengan port milikmu):

```bash
arduino-cli lib install "Servo" "LiquidCrystal I2C"
arduino-cli compile --fqbn arduino:avr:uno smart_trash_bin
arduino-cli upload --fqbn arduino:avr:uno -p COM3 smart_trash_bin
```

Jarak dari kedua sensor bisa dipantau lewat *Serial Monitor* pada 9600 baud.

## Menyesuaikan pengaturan

Semua nilai ada di bagian atas kode.

| Nama | Nilai | Arti |
|---|---|---|
| `JARAK_BUKA` | 45 cm | Jarak tangan yang membuka tutup |
| `JARAK_PENUH` | 15 cm | Jarak sampah ke sensor dalam yang dianggap penuh |
| `delayTutup` | 3000 ms | Jeda sebelum tutup menutup |
| `durasiTerimaKasih` | 2000 ms | Lama tampilan "Terima Kasih!" |
| `durasiPenuh` | 3000 ms | Lama tampilan "Sampah telah Penuh!" setelah tutup menutup |

Sudut buka servo (140°) diatur di fungsi `bukaTutup()`. Jika layar menyala tetapi kosong, alamat I2C-nya mungkin bukan `0x27`; beberapa modul memakai `0x3F`.

## Foto alat

| Tampak samping | Rangkaian di belakang |
|:---:|:---:|
| <img src="media/tampak-samping.jpg" width="380" alt="Tampak samping"> | <img src="media/tampak-belakang.jpg" width="380" alt="Arduino dan breadboard di sisi belakang"> |

| Servo di balik tutup | Sensor dalam |
|:---:|:---:|
| <img src="media/servo.jpg" width="380" alt="Servo dan batang penarik"> | <img src="media/sensor-dalam.jpg" width="380" alt="Sensor di dinding dalam"> |

## Batasan

- Status penuh ditentukan dari satu pembacaan sensor, jadi sampah yang sedang jatuh melewati sensor bisa sesaat terbaca penuh. Rata-rata beberapa pembacaan akan membuatnya lebih stabil.
- Selama "Terima Kasih!" tampil, program berhenti sejenak karena memakai `delay()`, sehingga tangan belum terdeteksi sampai pesan selesai.
- Alat mendapat daya dari kabel USB.

## Struktur repo

```
smart-trash-bin/
├── smart_trash_bin/
│   └── smart_trash_bin.ino    kode program
├── docs/
│   ├── banner.png
│   ├── diagram/               diagram blok, rangkaian, status, dan alir (PNG dan SVG)
│   └── laporan-tempat-sampah-pintar.pdf
└── media/                     foto, GIF, dan video demo
```

## Penyusun

Tugas besar mata kuliah **Teknik Digital dan Sistem Tertanam**, D4 Teknologi Rekayasa Komputer, Politeknik Negeri Semarang, 2024/2025.

- Adila Dimaz Buwana
- Muhammad Rafa Enrico
- Roihan Saputra
