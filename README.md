# LearnRust — Dari Pemula sampai Aplikasi

Jalur belajar Rust modular: 10 langkah progresif, dari dasar sampai aplikasi web.
Modul 01–04 dan 09/10 punya `README.md`; 05–08 dijelaskan di `docs/HANDOVER.md`.

## Cara menjalankan

- Linux/macOS: `bash shared/run_exercise.sh <langkah> [nama_file]`
- Windows: `rustc --edition 2021 -o %TEMP%\exer <langkah>\exercises\nama_file.rs && %TEMP%\exer`

Atau buka setiap langkah sebagai crate tersendiri dan jalankan dengan `cargo run`.

## Jalur belajar

1. 01-foundations — instalasi, hello world, variabel, tipe, kontrol
2. 02-ownership-borrowing — ownership, reference, lifetime dasar
3. 03-structs-enums-patterns — struct, enum, match, pattern matching
4. 04-traits-generics — trait, generic, associated types, closures
5. 05-error-handling — Result, Option, ? operator, custom error
6. 06-concurrency — thread, channel, Arc<Mutex>, async intro
7. 07-io-cli-app — file I/O, clap, logging, config
8. 08-final-project — aplikasi CLI kecil (to-do list manager)
9. 09-advanced — playground lanjutan: polymorphism, encapsulation, extend, inheritance (composition/supertrait), newtype/typestate, interior mutability, error/iterator, modul, associated types/const generics, macros, smart pointers, generics. Semua sample std-only dan otomatis muncul di Ferris Learn.
10. 10-final-app — TaskBoard: API HTTP (axum) + SQLite, memakai hampir semua pendekatan dari modul 09.

## Dokumentasi

- [`docs/HANDOVER.md`](docs/HANDOVER.md) — handover lengkap: arsitektur, modul, playground, aplikasi, troubleshooting, checklist.
- [`agents/learn-rust/SKILL.md`](agents/learn-rust/SKILL.md) — AI skill untuk kerja di repo (juga terdaftar sebagai `learn-rust-handover`).

## Ferris Learn (playground Rust)

```bat
cd web-compiler
node server.js
```

Buka `http://localhost:7878/`. Server menjalankan `rustc`, C++ (`g++`/`clang++` atau MSVC `cl.exe`), dan `go`
lokal (127.0.0.1). Ada 54 sample: 18 inti di `web-compiler/samples/core/`,
12 modul 09 di `09-advanced/samples/`, dan 24 contoh perbandingan di
`web-compiler/samples/compare/`. Server membaca ketiganya dan menyajikan
`/api/samples` (satu fetch, tanpa data tertanam di HTML). Playground tidak
memakai crate, jadi semua sample harus std-only. Konsep yang butuh crate
(framework, database, dependency, package/library utuh) dipraktikkan di
`10-final-app`.

Contoh perbandingan (24) ikut grup **Sample**; tidak ada menu Comparison terpisah.
Setiap contoh membandingkan bahasa yang tersedia; bila ada padanan, output identik. Bila bahasa tidak punya pendekatan, UI menampilkan panel **N/A** dengan alasan (misal garbage collection: Go punya GC, Rust/C++ memakai ownership/RAII).
C++ butuh `g++`/`clang++` atau MSVC `cl.exe`, Go butuh `go`, dan Rust butuh `rustc`; `/version`
menunjukkan compiler mana saja yang aktif. Sidebar punya submenu level Base, Core to Advance,
Advance; label tanpa nomor/jumlah. Semua 18 sample core yang topiknya sudah ada di perbandingan (Hello World, Loop & Vec,
Ownership, Struct & impl, Traits, Trait Objects, Enum Data, Pattern Matching, Generics,
Iterators, Smart Pointers, Match, Result, Closures, Custom Error, Operator Overloading,
Concurrency, Lifetimes) tidak muncul di sidebar; API `/api/samples` tetap mengembalikan 54
(36 unik di sidebar: 24 Sample + 12 Modul Lanjutan).

## Menjalankan modul 10 (aplikasi)

`10-final-app` adalah crate standalone (punya `[workspace]` sendiri) karena dependensinya berat (axum + rusqlite):

```bat
cd 10-final-app
cargo run
cargo test
```

Default memakai SQLite `taskboard.db`; `set TASK_DB=memory` untuk mode tanpa file.
Lihat `10-final-app/README.md` untuk endpoint dan contoh curl.

Catatan: `08-final-project/dependencies/` adalah hasil `cargo vendor` (tidak ikut git);
untuk offline vendor ulang dengan `cargo vendor`. `target/` dan file runtime
(`todos.json`, `*.db`) juga di-ignore.
