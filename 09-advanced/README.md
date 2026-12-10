# 09 - Advanced Patterns (Playground)

Modul playground untuk pendekatan lanjutan: library, include, framework, database,
dependency, polymorphism, package, encapsulation, extend, dan inheritance (plus
pola yang dipakai di aplikasi akhir).

Semua sample Rust di `samples/` **std-only**, jadi bisa dijalankan langsung di web compiler
(`/run` dengan `lang: "rust"`) tanpa crate. Sebagian sample juga punya `main.cpp`/`main.go`:
01–07, 11, 12 semuanya; 10 Rust + C++ (Go N/A); 08/09 tidak punya padanan C++/Go (N/A).
Server membaca file bahasa yang ada dan menyajikan `/api/samples` dengan tab bahasa;
12 sample ini muncul sebagai grup `Modul 09`. Tiap sample folder berisi `main.rs` +
`meta.json`, dan sebagian berisi `main.cpp`/`main.go`.

## Peta istilah → Rust

| Istilah | Di Rust | Catatan |
| :--- | :--- | :--- |
| library | crate (`src/lib.rs`) | Package bisa berisi lib + bin. |
| include | `mod` / `use` | Tanpa `#include`; `include!` untuk sumber, `include_str!` untuk data. |
| framework | crate aplikasi (axum, actix) | Rust lebih composable; framework bukan satu-satunya cara. |
| database | rusqlite / sqlx / seaORM | SQLite paling ringan untuk belajar. |
| dependency | `Cargo.toml` | `cargo add`, SemVer, features, `Cargo.lock`, `cargo vendor`. |
| polymorphism | generic (`T: Trait`), `dyn Trait`, enum + match | Tiga jenis dispatch; pilih sesuai kebutuhan. |
| package | Cargo package | Lib crate, bin crate, workspace. |
| encapsulation | privati by default + modul + `pub` | Batas modul, bukan class. |
| extend | extension trait + `From`/`Into` | Tanpa inheritance/extends. |
| inheritance | tidak ada | Composition, supertrait, trait default method, enum. |

## Sample

| File | Topik | Yang dipelajari | Bahasa |
| :--- | :--- | :--- | :--- |
| `01-polymorphism/main.rs` | polymorphism | generic statis vs `dyn` vs enum tertutup | Rust + C++ + Go |
| `02-encapsulation/main.rs` | encapsulation | field privat, modul, sealed trait | Rust + C++ + Go |
| `03-extend/main.rs` | extend | extension trait untuk `str`/`i32`, `From`/`Into` | Rust + C++ + Go |
| `04-inheritance-composition/main.rs` | inheritance | composition + supertrait + enum | Rust + C++ + Go |
| `05-newtype-typestate/main.rs` | newtype/typestate | `TaskId`, state `New`→`Valid` di level tipe | Rust + C++ + Go |
| `06-interior-mutability/main.rs` | interior mutability | `Cell`, `RefCell`, `Rc<RefCell>`, `Arc<Mutex>` | Rust + C++ + Go |
| `07-errors-iterators/main.rs` | error + iterator | error custom, `?`, `let-else`, filter/map/fold | Rust + C++ + Go |
| `08-modules-include/main.rs` | include | modul inline, `pub use`, `use`, private module | Rust (C++/Go N/A) |
| `09-associated-types-const-generics/main.rs` | generics | associated type + const generics | Rust (C++/Go N/A) |
| `10-macros/main.rs` | macros | `macro_rules!`, repetition, `stringify!` | Rust + C++ (Go N/A) |
| `11-smart-pointers-deep/main.rs` | smart pointers | `Arc`, `Cow`, `Deref` | Rust + C++ + Go |
| `12-generics-traits/main.rs` | generics | blanket impl, trait bound, `where` | Rust + C++ + Go |

## Menjalankan

Dari root repo:

```bat
rustc --edition 2021 -O 09-advanced\samples\01-polymorphism\main.rs -o /tmp/01.exe
/tmp/01.exe
```

Atau pilih sample di web compiler (`http://localhost:7878/`) lalu tekan Run.

## Yang belum bisa di playground

Sample single-file tidak bisa memakai crate. Konsep **library/package, dependency,
framework, dan database** dipraktikkan di `10-final-app` (axum + rusqlite + Cargo),
plus `src/lib.rs` (lib crate) dan `src/main.rs` (bin crate) sebagai contoh
package/library/include yang utuh.

## Misi akhir

Gunakan semua pendekatan di modul ini (plus `10-final-app`) untuk membangun aplikasi
kecil: domain dengan tipe baru, repository ber-trait, service generik, state/store
ber-`Arc`/`Mutex`, error domain, dan HTTP. Baca `10-final-app/README.md`.
