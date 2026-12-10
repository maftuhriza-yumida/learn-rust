# Comparison samples: Rust / C++ / Go

Folder ini berisi 24 contoh perbandingan; setiap contoh membandingkan bahasa yang tersedia (Rust, C++, dan/atau Go). Tujuannya membandingkan sintaks, model memori, dan cara menulis program
yang menghasilkan output identik. 01–09 dasar–menengah; 10–24 lanjutan
(loop/Vec, struct/impl, traits, trait objects/inheritance, enum, pattern matching,
generics/templates, iterator, match, Result, closures, custom error, operator
overloading, concurrency, lifetimes).

Setiap folder adalah satu sample:

```
01-hello-world/
  main.rs
  main.cpp
  main.go
  meta.json
```

File bahasa yang tidak ada berarti tab bahasa itu tidak dipasang. Untuk sample
yang memang tidak punya pendekatan setara, isi `meta.json` `na` dengan alasan;
UI akan menampilkan panel `N/A` dan menonaktifkan tombol Run untuk bahasa itu.

## Daftar contoh

| # | Folder | Topik | Output |
| :--- | :--- | :--- | :--- |
| 01 | `01-hello-world` | Output dasar | `Hello, World!` |
| 02 | `02-variables-types` | Variabel & tipe | `10 3.5 42` |
| 03 | `03-control-flow` | Percabangan & loop | `sum = 30` |
| 04 | `04-functions-structs` | Fungsi, struct, metode | `area = 50` |
| 05 | `05-ownership-move` | Ownership, move, copy | `rust rust` lalu `rust` |
| 06 | `06-pointers-references` | Referensi & pointer | `10` lalu `20` |
| 07 | `07-smart-pointers` | Smart pointer & heap | `15 15` |
| 08 | `08-manual-memory` | malloc/free vs otomatis | `6` |
| 09 | `09-garbage-collection` | GC vs ownership/RAII | `total = 499500` |
| 10 | `10-loop-vec` | Loop + koleksi Vec (lanjutan) | `jumlah = 15` lalu `[0]..[4]` |
| 11 | `11-struct-impl` | Struct, method, associated function (lanjutan) | `area = 50` lalu `area = 9` |
| 12 | `12-traits` | Trait, abstraksi, object safety (lanjutan) | `circle area = 3.14` dst. |
| 13 | `13-trait-objects-inheritance` | Trait objects, inheritance (lanjutan) | `dog: woof` lalu `cat: meow` |
| 14 | `14-enum-data` | Enum dengan data (lanjutan) | `move to (10, 20)` dst. |
| 15 | `15-pattern-matching` | Pattern matching lanjutan (lanjutan) | `1..42` + destructure |
| 16 | `16-generics-templates` | Generics/template (lanjutan) | `peek = Some(30)` dst. |
| 17 | `17-iterators` | Iterator adapters (lanjutan) | `evens_sq = [4, 16, ...]` dst. |
| 18 | `18-match` | Match / pemilihan nilai | `7 adalah ganjil` |
| 19 | `19-result` | Result/error sebagai nilai | `Ok(2.5)` lalu `Err("bagi dengan nol")` |
| 20 | `20-closures` | Closure/capture/iterator | `values = [2, 4, 6], total = 42` dst. |
| 21 | `21-custom-error` | Error kustom/enum | `error: ...` dst. |
| 22 | `22-operator-overloading` | Operator/tipe kustom | `a + b = Vec2 ...` dst. |
| 23 | `23-concurrency` | Thread/channel/counter | `results = [0, 1, 4]` lalu `counter = 5` |
| 24 | `24-lifetimes` | Lifetime referensi | `part = h` lalu `longest = hello rust` |

Sample 09 hanya punya `main.go`. Rust dan C++ ditandai N/A karena keduanya
tidak memiliki garbage collector; mereka memakai kepemilikan/drop atau RAII.

Di sidebar, seluruh sample compare ikut grup **Sample** (tidak ada grup
`Comparison` terpisah); API `/api/samples` tetap memetakan mereka ke
`group: "compare"`. Semua 18 sample core (Hello World, Loop & Vec, Ownership,
Struct & impl, Traits, Trait Objects, Enum Data, Pattern Matching, Generics,
Iterators, Smart Pointers, Match, Result, Closures, Custom Error, Operator
Overloading, Concurrency, Lifetimes) digantikan oleh versi compare 01–24 agar
tidak dobel; API tetap memuat 54 sample, sidebar menampilkan 36 unik
(24 Sample + 12 Modul Lanjutan). Submenu level: Base, Core to Advance, Advance; tanpa nomor/jumlah di label.

## `meta.json`

```json
{
  "id": "compare/01-hello-world",
  "title": "01 Hello, World",
  "group": "compare",
  "groupLabel": "Comparison",
  "topic": "Output dasar",
  "level": 1,
  "guide": {
    "title": "Hello, World: identitas program",
    "steps": [
      "1. Bandingkan baris entrypoint.",
      "2. Perhatikan cara mencetak.",
      "3. Jalankan tiap tab; output harus sama."
    ]
  },
  "notes": {
    "rust": ["..."],
    "cpp": ["..."],
    "go": ["..."]
  },
  "na": {}
}
```

Untuk sample 09, `languages` dibangun dari `main.go` saja, dan `na` berisi
alasan untuk `rust` dan `cpp`.

## Menambah sample perbandingan

1. Buat folder `NN-name/` di sini.
2. Tambahkan `main.rs`, `main.cpp`, `main.go` sesuai bahasa yang punya
   pendekatan. Jangan menaruh kode yang tidak bisa dikompilasi/jalankan.
3. Tambah `meta.json` dengan `notes` object per bahasa. Tambahkan `na` bila
   suatu bahasa memang tidak punya padanan; sebutkan pendekatan alternatifnya.
4. Tambahkan `level` (1–4) di `meta.json`; UI mengurutkan per grup dan menampilkan
   submenu level tanpa nomor/jumlah.
5. Pastikan output semua bahasa yang tersedia identik. Jalankan semua tab dari
   playground (atau lewat `/run` dengan `lang` yang sesuai).
6. Tidak perlu restart server: `/api/samples` membaca ulang folder pada setiap
   request. Muat ulang halaman untuk melihat sample baru.

Menambah sample dengan file bahasa yang tidak lengkap akan membuat server
menolak `/api/samples` dengan pesan `sample tanpa kode` bila tidak ada file
bahasa sama sekali. Pastikan minimal satu file `main.rs`, `main.cpp`, atau
`main.go` ada.

## Menjalankan manual

Server `/run` menerima JSON:

```json
{ "code": "...", "lang": "rust" }
```

`lang` bisa `rust`, `cpp`, atau `go`. Server mendeteksi compiler saat start;
kalau tidak terdeteksi, kirim `RUSTC`, `CXX`, atau `GO` saat menjalankan
`node server.js`. C++ memerlukan `g++`/`clang++` atau MSVC `cl.exe`; Go memerlukan `go`; Rust
memerlukan `rustc`.

Contoh cepat:

```bash
curl -s http://localhost:7878/version
curl -s -X POST http://localhost:7878/run \
  -H 'Content-Type: application/json' \
  -d '{"code":"fn main(){ println!(\"ok\"); }","lang":"rust"}'
```