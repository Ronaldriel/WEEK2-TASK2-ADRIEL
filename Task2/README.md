# Blackjack Challenge — Task 2

## Cara Compile dan Jalankan

```bash
g++ main.cpp Deck.cpp ScoringSystem.cpp ShopSystem.cpp ModifierList.cpp GameSession.cpp -o game
./game
```

## Contoh Output

```
=== RUN START ===

Round 1
[DECK] Cards dealt to hand (placeholder)
[DEAL] Hand ready
[ACTION] Player chose to play hand (placeholder)
[SCORE] Calculating score (placeholder)
[CHECK] Win/lose condition evaluated for round 1 (placeholder)
[SHOP] Round 1 shop opened (placeholder)
[SHOP] No purchase made
[ADVANCE] Moving to round 2
...
=== RUN END ===
```

## Struktur File

| File | Fungsi |
|------|--------|
| `Card.h` | Struct data kartu |
| `IModifier.h` | Interface untuk semua modifier |
| `ModifierList.h/.cpp` | AddPlayTime, AutoBlackJack, DoubleBlackJack (placeholder) |
| `Deck.h/.cpp` | Bagikan dan buang kartu |
| `ScoringSystem.h/.cpp` | Hitung nilai kartu |
| `ShopSystem.h/.cpp` | Tampilkan shop, terima modifier |
| `GameSession.h/.cpp` | Game loop utama (sutradara) |
| `main.cpp` | Entry point |

---

## Core Loop

1. Kartu dibagikan ke tangan player
2. Player memilih antara Play (mainkan kartu) atau Discard (buang & ganti kartu)
3. Sistem menghitung score — cek apakah Blackjack (21) atau Bust (>21)
4. Cek win/lose condition: apakah target blackjack ronde tercapai?
5. Shop phase: player bisa beli modifier untuk ronde berikutnya
6. Lanjut ke ronde berikutnya, ulangi dari fase 1

---

## Invariant Structure

Langkah yang **tidak boleh berubah urutannya** adalah seluruh enam fase di atas, yang dijaga di dalam `GameSession::run()`. Komponen yang wajib selalu ada:

- `Deck` — tanpa kartu, game tidak bisa dimulai
- `ScoringSystem` — tanpa ini, hasil play tidak bisa dievaluasi
- `GameSession` — tanpa ini, tidak ada yang mengatur urutan fase

Jika urutan berubah, misalnya shop dilakukan sebelum cek win/lose, maka player bisa membeli modifier untuk ronde yang sudah selesai. Jika `dealCards` dipindah setelah `playerAction`, player tidak punya kartu untuk dimainkan.

---

## Mutable Elements

| Elemen | Kenapa Mutable |
|--------|----------------|
| Jumlah maksimal play per ronde | Diubah oleh `AddPlayTimeModifier` tanpa menyentuh `GameSession` |
| Apakah play pertama otomatis Blackjack | Dikendalikan `AutoBlackJackModifier`, hanya flag |
| Multiplier per Blackjack | Dikendalikan `DoubleBlackJackModifier`, hanya angka pengali |
| Target blackjack per ronde | Bisa diubah bebas tanpa mengubah loop |
| Logika scoring | `ScoringSystem` bisa diganti tanpa ubah `GameSession` |

---

## Refleksi

### 1. Apa struktur invariant dari game ini?

Struktur invariant adalah urutan enam fase di dalam `GameSession::run()`: deal kartu → aksi player → cek win/lose → shop phase → lanjut ronde. Urutan ini tidak boleh berubah karena tiap fase bergantung pada hasil fase sebelumnya. `GameSession` berperan sebagai sutradara yang hanya tahu urutan, bukan detail cara kerja tiap bagian.

### 2. Bagian mana yang mutable?

Semua implementasi konkret di luar `GameSession` bersifat mutable. Logika scoring ada di `ScoringSystem` dan bisa diganti tanpa menyentuh game loop. Modifier-modifier (`AddPlayTime`, `AutoBlackJack`, `DoubleBlackJack`) mengubah parameter ronde lewat interface `IModifier` tanpa masuk ke `GameSession`. Target blackjack per ronde, jumlah play, dan jumlah discard semuanya bisa diubah hanya dengan mengganti nilai variabel.

### 3. Kalau mau tambah fitur baru, class mana yang berubah?

Tergantung jenis fiturnya. Kalau mau tambah modifier baru, cukup buat class baru yang implement `IModifier` dan tambahkan ke menu `ShopSystem` — `GameSession` tidak perlu disentuh sama sekali. Kalau mau ubah cara hitung score, cukup ubah `ScoringSystem`. Kalau mau tambah tipe aksi baru selain play/discard, cukup ubah `GameSession::playerAction()`, tapi urutan fase di `run()` tetap tidak berubah.

### 4. Kalau urutan loop diubah, apa yang rusak?

Jika `dealCards()` dipindah ke setelah `playerAction()`, player tidak punya kartu untuk dimainkan dan game tidak bisa berjalan. Jika `shopPhase()` dipindah ke sebelum `checkWinLose()`, player bisa beli modifier meski rondenya belum dievaluasi, membuat logika modifier tidak konsisten. Jika `checkWinLose()` dihapus, game tidak punya kondisi berhenti yang benar dan loop akan terus berjalan tanpa akhir. Inilah mengapa urutan fase adalah invariant yang harus dijaga.
