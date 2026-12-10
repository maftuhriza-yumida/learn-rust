// Ferris Learn: editor browser -> rustc / C++ (g++ atau MSVC cl) / go -> jalankan.
// Jalankan: node server.js  (port 7878, hanya 127.0.0.1)
const http = require("http");
const fs = require("fs");
const path = require("path");
const os = require("os");
const { spawnSync } = require("child_process");

const PORT = process.env.PORT || 7878;
const INDEX = path.join(__dirname, "index.html");

// Sumber sample: inti, modul 09-advanced, dan perbandingan Rust/C++/Go.
// Tiap sample folder berisi main.rs dan/atau main.cpp dan/atau main.go + meta.json.
const SAMPLE_ROOTS = [
  { dir: path.join(__dirname, "samples", "core"), group: "core", groupLabel: "Sample" },
  { dir: path.join(__dirname, "..", "09-advanced", "samples"), group: "modul-09", groupLabel: "Modul 09" },
  { dir: path.join(__dirname, "samples", "compare"), group: "compare", groupLabel: "Comparison" },
];

// Level 1 = Dasar, 2 = Menengah, 3 = Lanjutan, 4 = Ahli.
// Sample compare baru menyimpan level di meta.json; peta ini untuk sample lama.
const LEVELS = {
  "core/1-hello-world": 1,
  "core/2-loop-vec": 2,
  "core/3-ownership": 2,
  "core/4-match": 2,
  "core/5-result": 2,
  "core/6-struct-impl": 2,
  "core/7-traits": 3,
  "core/8-trait-objects": 3,
  "core/9-enum-data": 2,
  "core/10-pattern-matching": 3,
  "core/11-generics": 3,
  "core/12-closures": 3,
  "core/13-iterators": 3,
  "core/14-custom-error": 3,
  "core/15-smart-pointers": 3,
  "core/16-operator-overloading": 3,
  "core/17-concurrency": 4,
  "core/18-lifetimes": 4,
  "compare/01-hello-world": 1,
  "compare/02-variables-types": 1,
  "compare/03-control-flow": 1,
  "compare/04-functions-structs": 2,
  "compare/05-ownership-move": 2,
  "compare/06-pointers-references": 2,
  "compare/07-smart-pointers": 3,
  "compare/08-manual-memory": 2,
  "compare/09-garbage-collection": 2,
  "compare/10-loop-vec": 2,
  "compare/11-struct-impl": 2,
  "compare/12-traits": 3,
  "compare/13-trait-objects-inheritance": 3,
  "compare/14-enum-data": 2,
  "compare/15-pattern-matching": 3,
  "compare/16-generics-templates": 3,
  "compare/17-iterators": 3,
  "modul-09/01-polymorphism": 3,
  "modul-09/02-encapsulation": 2,
  "modul-09/03-extend": 2,
  "modul-09/04-inheritance-composition": 3,
  "modul-09/05-newtype-typestate": 3,
  "modul-09/06-interior-mutability": 3,
  "modul-09/07-errors-iterators": 3,
  "modul-09/08-modules-include": 2,
  "modul-09/09-associated-types-const-generics": 4,
  "modul-09/10-macros": 4,
  "modul-09/11-smart-pointers-deep": 4,
  "modul-09/12-generics-traits": 4,
};

const LANG_EXTS = [
  ["rust", ".rs"],
  ["cpp", ".cpp"],
  ["go", ".go"],
];

function readLanguageCode(dir, ext) {
  const p = path.join(dir, "main" + ext);
  return fs.existsSync(p) ? fs.readFileSync(p, "utf8") : null;
}

function notesFor(meta, lang) {
  const notes = meta.notes;
  if (Array.isArray(notes)) return lang === "rust" ? notes : [];
  if (notes && typeof notes === "object") return Array.isArray(notes[lang]) ? notes[lang] : [];
  return [];
}

function loadSamples() {
  const samples = [];
  for (const root of SAMPLE_ROOTS) {
    if (!fs.existsSync(root.dir)) continue;
    const dirs = fs.readdirSync(root.dir, { withFileTypes: true })
      .filter((e) => e.isDirectory())
      .map((e) => e.name)
      .sort();

    for (const dirName of dirs) {
      const dir = path.join(root.dir, dirName);
      const metaPath = path.join(dir, "meta.json");
      if (!fs.existsSync(metaPath)) {
        throw new Error(`sample tidak lengkap: ${path.relative(process.cwd(), dir)} (butuh meta.json)`);
      }
      const meta = JSON.parse(fs.readFileSync(metaPath, "utf8"));
      if (!meta.title) throw new Error(`meta.json tanpa title: ${path.relative(process.cwd(), metaPath)}`);

      const languages = {};
      for (const [lang, ext] of LANG_EXTS) {
        const code = readLanguageCode(dir, ext);
        if (code === null) continue;
        languages[lang] = { code, notes: notesFor(meta, lang) };
      }
      if (meta.code && !languages.rust) {
        languages.rust = { code: meta.code, notes: Array.isArray(meta.notes) ? meta.notes : [] };
      }
      if (Object.keys(languages).length === 0) {
        throw new Error(`sample tanpa kode: ${path.relative(process.cwd(), dir)}`);
      }

      const rust = languages.rust;
      const sampleId = meta.id || dirName;
      samples.push({
        id: sampleId,
        title: meta.title,
        group: root.group,
        groupLabel: root.groupLabel,
        topic: meta.topic || "",
        level: meta.level || LEVELS[sampleId] || 1,
        languages,
        na: meta.na && typeof meta.na === "object" ? meta.na : {},
        guide: meta.guide || null,
        // bidang lama untuk konektivitas klien yang belum memakai languages
        code: rust ? rust.code : Object.values(languages)[0].code,
        notes: rust ? rust.notes : [],
      });
    }
  }
  return samples;
}

function findCompiler(envVar, names, args, candidates) {
  if (process.env[envVar]) return process.env[envVar];
  for (const name of names) {
    const r = spawnSync(name, args, { encoding: "utf8" });
    if (!r.error) return name;
  }
  for (const c of candidates || []) {
    try { if (fs.existsSync(c)) return c; } catch (e) {}
  }
  return null;
}

function versionOf(cmd, args) {
  if (!cmd) return { found: false, version: "" };
  const r = spawnSync(cmd, args, { encoding: "utf8", timeout: 5000 });
  const text = (r.stdout || r.stderr || "").trim();
  return { found: !r.error, version: text.split("\n")[0] || "" };
}

function runCompile(cmd, args, opts, timeout) {
  const r = spawnSync(cmd, args, { ...opts, encoding: "utf8", timeout, maxBuffer: 8 * 1024 * 1024 });
  if (r.error && r.error.code === "ETIMEDOUT") {
    killTree(r.pid);
    const e = new Error("Program melewati batas " + Math.round(timeout / 1000) + " detik — dihentikan.");
    e.etimedout = true;
    throw e;
  }
  if (r.error) throw r.error;
  return r;
}

function killTree(pid) {
  if (!pid) return;
  try { spawnSync("taskkill", ["/PID", String(pid), "/T", "/F"], { stdio: "ignore" }); } catch (e) {}
}

function findMSVC() {
  const roots = [
    "C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools",
    "C:/Program Files/Microsoft Visual Studio/2022/BuildTools",
    "C:/Program Files (x86)/Microsoft Visual Studio/2022/Community",
    "C:/Program Files/Microsoft Visual Studio/2022/Community",
  ];
  try {
    for (const root of roots) {
      const tools = path.join(root, "VC", "Tools", "MSVC");
      if (!fs.existsSync(tools)) continue;
      const versions = fs.readdirSync(tools)
        .filter((v) => /^\d+\.\d+\.\d+/.test(v))
        .sort()
        .reverse();
      for (const v of versions) {
        const cl = path.join(tools, v, "bin", "HostX64", "x64", "cl.exe");
        const vcvars = path.join(root, "VC", "Auxiliary", "Build", "vcvars64.bat");
        if (fs.existsSync(cl) && fs.existsSync(vcvars)) return { cl, vcvars };
      }
    }
  } catch (e) {}
  return null;
}

const RUSTC = findCompiler("RUSTC", ["rustc"], ["--version"], [
  path.join(process.env.USERPROFILE || "", ".cargo", "bin", "rustc.exe"),
  "C:\\Users\\Engineer\\.cargo\\bin\\rustc.exe",
]);
const CPP = findCompiler("CXX", ["g++", "clang++", "x86_64-w64-mingw32-g++"], ["--version"], []);
const MSVC = findMSVC();
const GO = findCompiler("GO", ["go"], ["version"], [
  path.join(process.env.GetProgramFiles || "C:/Program Files", "Go", "bin", "go.exe"),
  "C:\\Program Files\\Go\\bin\\go.exe",
]);

function runExe(exe, t0) {
  const r = spawnSync(exe, [], {
    cwd: path.dirname(exe), encoding: "utf8", timeout: 5000, maxBuffer: 8 * 1024 * 1024,
  });
  if (r.error) {
    if (r.error.code === "ETIMEDOUT") {
      killTree(r.pid);
      return { ok: true, code: -1, ms: Date.now() - t0, stdout: "", stderr: "Program melewati batas 5 detik — dihentikan.\n" };
    }
    throw r.error;
  }
  return {
    ok: true, code: r.status ?? -1, ms: Date.now() - t0,
    stdout: r.stdout || "", stderr: r.stderr || "",
  };
}

const norm = (s) => String(s || "").replace(/\r\n?/g, "\n");

function compileAndRun(code, lang) {
  const t0 = Date.now();
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), "ferris-"));
  try {
    if (lang === "rust") {
      if (!RUSTC) {
        return { ok: false, code: -1, ms: 0, stdout: "", stderr: "rustc tidak ditemukan. Install Rust (rustup) atau set RUSTC=...\n" };
      }
      fs.writeFileSync(path.join(dir, "main.rs"), code, "utf8");
      const c = runCompile(RUSTC, ["--edition", "2021", "-O", "-o", "main.exe", "main.rs"], { cwd: dir }, 20000);
      if (c.error) throw c.error;
      if (c.status !== 0) {
        return { ok: false, code: c.status ?? -1, ms: Date.now() - t0, stdout: "", stderr: ((c.stderr || c.stdout || "").trim() || "Compilasi gagal") + "\n" };
      }
      return runExe(path.join(dir, "main.exe"), t0);
    }

    if (lang === "cpp") {
      if (!CPP && !MSVC) {
        return { ok: false, code: -1, ms: 0, stdout: "", stderr: "Compiler C++ (g++/clang++/MSVC cl) tidak ditemukan. Install MinGW-w64/MSVC atau set CXX=...\n" };
      }
      fs.writeFileSync(path.join(dir, "main.cpp"), code, "utf8");
      if (CPP) {
        const c = runCompile(CPP, ["-std=c++17", "-O2", "-o", "main.exe", "main.cpp"], { cwd: dir }, 20000);
        if (c.error) throw c.error;
        if (c.status !== 0) {
          return { ok: false, code: c.status ?? -1, ms: Date.now() - t0, stdout: "", stderr: ((c.stderr || c.stdout || "").trim() || "Compilasi gagal") + "\n" };
        }
      } else {
        const bat = path.join(dir, "build.bat");
        fs.writeFileSync(bat,
          "@echo off\r\n" +
          `call "${MSVC.vcvars}" >nul\r\n` +
          `"${MSVC.cl}" /nologo /EHsc /std:c++17 /Fe:main.exe main.cpp\r\n`,
          "utf8");
        const c = runCompile("cmd", ["/c", "build.bat"], { cwd: dir }, 20000);
        if (c.error) throw c.error;
        if (c.status !== 0) {
          return { ok: false, code: c.status ?? -1, ms: Date.now() - t0, stdout: "", stderr: ((c.stderr || c.stdout || "").trim() || "Compilasi gagal") + "\n" };
        }
      }
      return runExe(path.join(dir, "main.exe"), t0);
    }

    if (lang === "go") {
      if (!GO) {
        return { ok: false, code: -1, ms: 0, stdout: "", stderr: "Go tidak ditemukan. Install Go atau set GO=...\n" };
      }
      fs.writeFileSync(path.join(dir, "main.go"), code, "utf8");
      const r = runCompile(GO, ["run", "main.go"], { cwd: dir }, 20000);
      if (r.error) {
        if (r.error.code === "ETIMEDOUT") {
          return { ok: false, code: -1, ms: Date.now() - t0, stdout: "", stderr: "Program melewati batas 20 detik — dihentikan.\n" };
        }
        return { ok: false, code: -1, ms: Date.now() - t0, stdout: "", stderr: String((r.error && r.error.message) || r.error) + "\n" };
      }
      if (r.status !== 0) {
        return { ok: false, code: r.status ?? -1, ms: Date.now() - t0, stdout: "", stderr: ((r.stderr || r.stdout || "").trim() || "Go error") + "\n" };
      }
      return { ok: true, code: 0, ms: Date.now() - t0, stdout: r.stdout || "", stderr: r.stderr || "" };
    }

    return { ok: false, code: -1, ms: 0, stdout: "", stderr: "Bahasa tidak dikenal: " + lang + "\n" };
  } catch (e) {
    return { ok: false, code: -1, ms: Date.now() - t0, stdout: "", stderr: String((e && e.message) || e) + "\n" };
  } finally {
    try { fs.rmSync(dir, { recursive: true, force: true }); } catch (e) {}
  }
}

const server = http.createServer((req, res) => {
  const send = (code, obj) => {
    res.writeHead(code, { "Content-Type": "application/json; charset=utf-8", "Access-Control-Allow-Origin": "*" });
    res.end(JSON.stringify(obj));
  };

  if (req.method === "GET" && (req.url === "/" || req.url === "/index.html")) {
    fs.readFile(INDEX, (err, data) => {
      if (err) { res.writeHead(500); res.end("index.html tidak ditemukan"); return; }
      res.writeHead(200, { "Content-Type": "text/html; charset=utf-8" });
      res.end(data);
    });
    return;
  }

  if (req.method === "GET" && req.url === "/version") {
    const rustInfo = versionOf(RUSTC, ["--version"]);
    const cppInfo = CPP
      ? versionOf(CPP, ["--version"])
      : MSVC
        ? { found: true, version: "MSVC cl" }
        : { found: false, version: "" };
    const goInfo = versionOf(GO, ["version"]);
    send(200, {
      found: rustInfo.found,
      rustc: rustInfo.version,
      rust: rustInfo,
      cpp: cppInfo,
      go: goInfo,
    });
    return;
  }

  if (req.method === "GET" && req.url === "/api/samples") {
    try {
      send(200, { samples: loadSamples() });
    } catch (error) {
      send(500, { error: error.message });
    }
    return;
  }

  if (req.method === "POST" && req.url === "/run") {
    let body = "";
    req.on("data", (chunk) => {
      body += chunk;
      if (body.length > 200000) { body = ""; req.destroy(); }
    });
    req.on("end", () => {
      let payload = {};
      try { payload = JSON.parse(body); } catch (e) { payload = {}; }
      const code = payload.code || "";
      const lang = payload.lang || "rust";
      if (!code.trim()) return send(400, { ok: false, code: -1, ms: 0, stdout: "", stderr: "Kode kosong.\n" });
      const out = compileAndRun(code, lang);
      send(200, { ...out, stdout: norm(out.stdout), stderr: norm(out.stderr) });
    });
    return;
  }

  res.writeHead(404, { "Content-Type": "text/plain; charset=utf-8" });
  res.end("Not found");
});

server.on("error", (e) => {
  if (e.code === "EADDRINUSE") {
    console.error(`Port ${PORT} sudah dipakai. Tutup proses lain atau ubah PORT di server.js.`);
    process.exit(1);
  }
  throw e;
});

server.listen(PORT, "127.0.0.1", () => {
  console.log(`Ferris Learn: http://localhost:${PORT}`);
  console.log(`rustc: ${RUSTC || "TIDAK DITEMUKAN"}`);
  console.log(`C++:   ${CPP || (MSVC ? "MSVC cl" : "TIDAK DITEMUKAN")}`);
  console.log(`go:    ${GO || "TIDAK DITEMUKAN"}`);
});