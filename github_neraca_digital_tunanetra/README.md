# Neraca Digital Suara untuk Anak Tunanetra

Neraca digital bersuara ini menyediakan media pembelajaran bagi peserta didik berkebutuhan khusus tunanetra agar dapat digunakan secara mandiri. Alat menampilkan berat pada LCD dan menyebutkan hasilnya melalui speaker.

## Spesifikasi yang dicatat

- Arduino Uno
- Load cell kapasitas 1 kg dengan modul HX711
- LCD I2C 16×2, alamat `0x27`
- DFPlayer Mini, kartu microSD 16 GB, dan speaker kecil
- Adaptor sebagai sumber daya
- Tampilan/ucapan berat otomatis; rekaman angka menggunakan trek yang sudah diberikan
- Rentang rancangan yang dinyatakan: 0–999 gram
- Kalibrasi `611.4`; tare dijalankan saat startup
- Audio disimpan pada microSD. Berkas audio tidak dimasukkan ke repositori ini.
- Sumber daya: adaptor.
- Speaker berukuran kecil.

## Foto alat

Berikut dokumentasi alat yang sudah dirakit.

![Foto neraca digital bersuara yang sudah dirakit](images/alat-sudah-jadi.jpeg)

## Isi repositori

- `NeracaDigitalTunanetra.ino` — sketch Arduino yang dikirim pengguna, dipertahankan apa adanya.
- `sd-card/audio-map.csv` — peta nomor trek dan nama rekaman yang dikirim.

## Cara menggunakan

1. Colokkan alat ke sumber daya menggunakan adaptor; alat menyala saat mendapat daya.
2. Tunggu proses awal dan tare selesai.
3. Letakkan benda pada platform timbangan.
4. Baca berat pada LCD atau dengarkan hasil yang diucapkan melalui speaker.

## Kalibrasi

Sketch menggunakan faktor kalibrasi `611.4` dan menjalankan tare saat startup. Prosedur penentuan faktor kalibrasi tidak dijelaskan di repositori ini.

## Library Arduino

Pasang library berikut pada Arduino IDE sebelum mengompilasi sketch:

- `HX711`
- `LCD-I2C`
- `DFRobotDFPlayerMini`

`Wire` dan `SoftwareSerial` merupakan library bawaan core Arduino Uno.


## Penyiapan rekaman microSD

Sketch memakai `player.play(n)`. Pada DFPlayer Mini, nomor trek mengikuti urutan berkas MP3 saat disalin ke kartu. Siapkan kartu dengan susunan track sesuai [`sd-card/audio-map.csv`](sd-card/audio-map.csv), dan pastikan berkas 1 sampai 32 tersalin dengan urutan trek yang benar. Trek 33 (`100`) ada di luar urutan yang dipanggil sketch saat ini.

Ucapan “alat siap digunakan” belum memiliki rekaman dan tidak diputar oleh sketch saat ini. Audio tersebut tidak dibuat atau diganti dengan rekaman lain.

## Catatan perilaku sketch saat ini

Bagian kode dipertahankan apa adanya. Beberapa perilaku kode belum sama persis dengan rentang rancangan dan sebaiknya ditinjau sebelum digunakan:

- Ucapan hanya dipicu jika `weight > 1.0`, sehingga tepat 1 gram tidak memicu suara.
- Kode tidak membatasi pembacaan maksimum ke 999 gram.
- LCD dan ucapan menampilkan satu angka desimal, mengikuti sketch dan rekaman “koma”.
- Jika DFPlayer gagal diinisialisasi, sketch berhenti di `while (true)`.
- Kode melakukan tare dua kali saat startup.

Catatan tersebut dicantumkan agar perilaku yang ada terlihat jelas; tidak ada perubahan perilaku yang dilakukan pada sketch ini.


