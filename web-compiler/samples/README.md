# Sample playground

Satu sample = satu folder dengan dua file:

```
<nama>/main.rs    // kode std-only, deterministic, tanpa stdin/file eksternal
<nama>/meta.json  // metadata: id, title, group, groupLabel, topic?, guide, notes
```

Dua root yang dibaca server:

| Root | Jumlah | Group di sidebar |
| :--- | ---: | :--- |
| `core/` (di folder ini) | 18 | `Sample` |
| `09-advanced/samples/` (di luar folder ini) | 12 | `Modul 09` |

Server membaca kedua root dan menyajikan `/api/samples`:

```json
{ "id": "core/01-hello-world", "title": "Hello World", "group": "core", "groupLabel": "Sample", "topic": "", "code": "...", "notes": ["..."], "guide": { "title": "...", "steps": ["..."] } }
```

`web-compiler/index.html` tidak menyimpan data sample; ia hanya fetch
`/api/samples` sekali, lalu membangun sidebar dan mengganti isi editor.

## Field `meta.json`

- `id` — unik, misal `core/01-hello-world`.
- `title` — teks yang muncul di sidebar.
- `group` — `core` atau `modul-09`.
- `groupLabel` — `Sample` atau `Modul 09`.
- `topic` — opsional, judul topik (khusus modul 09).
- `guide` — `{ "title": "...", "steps": ["...", "..."] }` untuk kartu di sidebar kanan.
- `notes` — array bullet penjelasan.

Urutan: alfabetis berdasarkan nama folder. Pakai prefix dua digit (`01-`, `02-`, …)
supaya urutan stabil.

## Menambah sample

1. Buat folder, isi `main.rs` (std-only, deterministic, tanpa `stdin`/file
   eksternal, selesai < 5 detik, komentar header singkat).
2. Tambah `meta.json` sesuai skema di atas.
3. Refresh halaman. Server membaca ulang `/api/samples` di setiap request, jadi
   sample langsung muncul tanpa restart.
4. Jalankan semua sample untuk memastikan compile/run lolos.

Jangan menambahkan crate ke sample playground; konsep yang butuh crate
(framework, database, dependency, package/library utuh) dipraktikkan di
`10-final-app` atau project Cargo terpisah.