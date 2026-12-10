# Sample playground

Satu sample = satu folder. Playground Rust biasa memakai `main.rs`; sample
perbandingan Rust/C++/Go boleh memakai lebih dari satu file bahasa:

```
<nama>/main.rs    // Rust (bila ada padanan)
<nama>/main.cpp   // C++ (bila ada padanan)
<nama>/main.go    // Go (bila ada padanan)
<nama>/meta.json  // metadata: id, title, group, groupLabel, topic?, guide, notes, na
```

Server membaca file bahasa yang ada. File yang tidak ada berarti tab bahasa itu
tidak dipasang; isi `meta.json.na` untuk memberi alasan N/A.

Tiga root yang dibaca server:

| Root | Jumlah | Group di sidebar |
| :--- | ---: | :--- |
| `core/` (di folder ini) | 18 | `Sample` |
| `09-advanced/samples/` (di luar folder ini) | 12 | `Modul Lanjutan` (UI; API `groupLabel` tetap `Modul 09`) |
| `compare/` (di folder ini) | 24 | `Sample` (digabung di UI) |

API `/api/samples` masih memetakan compare ke `group: "compare"`, tetapi sidebar
memadatkannya ke grup Sample; tidak ada menu Comparison terpisah.
Sidebar juga menyembunyikan 18 sample core (semua inti) karena topiknya sudah ada di compare
(Hello World, Loop & Vec, Ownership, Struct & impl, Traits, Trait Objects, Enum Data,
Pattern Matching, Generics, Iterators, Smart Pointers, Match, Result, Closures, Custom Error,
Operator Overloading, Concurrency, Lifetimes); API tetap 54, tampilan 36
(24 Sample + 12 Modul Lanjutan).

Server membaca ketiga root dan menyajikan `/api/samples`:

```json
{
  "id": "compare/01-hello-world",
  "title": "01 Hello, World",
  "group": "compare",
  "groupLabel": "Comparison",
  "topic": "Output dasar",
  "level": 1,
  "languages": {
    "rust": { "code": "...", "notes": ["..."] },
    "cpp":  { "code": "...", "notes": ["..."] },
    "go":   { "code": "...", "notes": ["..."] }
  },
  "na": {},
  "guide": { "title": "...", "steps": ["..."] },
  "code": "...", "notes": ["..."]
}
```

Bidang `code`/`notes` di akhir adalah kompatibilitas (Rust atau bahasa pertama).
Klien memakai `languages` + `na`.

`web-compiler/index.html` tidak menyimpan data sample; ia hanya fetch
`/api/samples` sekali, lalu membangun sidebar dan mengganti isi editor.

## Field `meta.json`

- `id` — unik, misal `compare/01-hello-world`.
- `title` — teks yang muncul di sidebar.
- `group` — `core`, `modul-09`, atau `compare`.
- `groupLabel` — `Sample`, `Modul 09`, atau `Comparison`. UI menampilkannya sebagai `Sample` atau `Modul Lanjutan`.
- `topic` — opsional, judul topik.
- `level` — opsional, 1–4 (1 dasar, 4 ahli); default 1. UI mengurutkan per grup
  dari level terendah; UI mengelompokkan ke submenu Base/Core to Advance/Advance tanpa nomor/jumlah.
- `guide` — `{ "title": "...", "steps": ["...", "..."] }` untuk kartu di sidebar kanan.
- `notes` — array bullet untuk sample Rust-only. Bila sample punya lebih dari satu
  bahasa (modul 09 multi-language atau perbandingan), gunakan object per bahasa,
  misalnya `{"rust": [...], "cpp": [...], "go": [...]}`.
- `na` — opsional, object per bahasa untuk alasan N/A, misalnya
  `{"rust": "Rust tidak mendukung garbage collector..."}`. Bahasa yang tidak punya
  file kode dan tidak punya `na` akan tampil sebagai N/A dengan pesan
  "Bahasa <nama> tidak mendukung sample ini."

Submenu level: Base, Core to Advance, Advance; tanpa nomor/jumlah di label. Dalam submenu, urut level lalu judul. Pakai prefix dua digit
(`01-`, `02-`, …) untuk kestabilan nama folder; urutan tampilan tetap level.

## Menambah sample

1. Buat folder, isi file bahasa yang relevan (`main.rs`, `main.cpp`, `main.go`).
   Kode harus std-only / tanpa dependency eksternal, deterministic, tanpa stdin
   atau file eksternal, selesai < 5 detik, dengan komentar header singkat.
2. Tambah `meta.json` sesuai skema di atas, termasuk `level` (1–4) bila perlu.
   Untuk perbandingan, `notes` adalah object per bahasa; isi `na` bila bahasa
   tidak punya pendekatan setara.
3. Refresh halaman. Server membaca ulang `/api/samples` di setiap request, jadi
   sample langsung muncul tanpa restart (kecuali menambah/menghapus folder yang
   membuat `loadSamples` gagal).
4. Jalankan semua tab yang tersedia; pastikan output sama. Untuk C++ butuh
   `g++`/`clang++` atau MSVC `cl.exe`; untuk Go butuh `go`; Rust butuh `rustc`.

Jangan menambahkan crate ke sample playground; konsep yang butuh crate
(framework, database, dependency, package/library utuh) dipraktikkan di
`10-final-app` atau project Cargo terpisah.

## Compiler

Server mendeteksi `rustc`, `g++`/`clang++` atau MSVC `cl.exe`, dan `go` saat start. Bila ada yang
tidak terdeteksi, tab tetap dapat dibaca; tombol Run menampilkan pesan
"Compiler tidak ditemukan." Jalankan server dengan variabel `RUSTC`, `CXX`,
atau `GO` kalau compiler ada di lokasi non-standard. `/version` menampilkan
compiler mana saja yang aktif.