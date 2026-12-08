// Ferris Learn: editor di browser -> rustc -> jalankan exe.
// Jalankan: node server.js  (port 7878, hanya 127.0.0.1)
const http = require("http");
const fs = require("fs");
const path = require("path");
const os = require("os");
const { spawnSync } = require("child_process");

const PORT = process.env.PORT || 7878;
const INDEX = path.join(__dirname, "index.html");
// Sumber sample: inti (di web compiler) + modul 09-advanced.
// Tiap sample adalah folder berisi main.rs + meta.json.
const SAMPLE_ROOTS = [
  { dir: path.join(__dirname, "samples", "core"), group: "core", groupLabel: "Sample" },
  { dir: path.join(__dirname, "..", "09-advanced", "samples"), group: "modul-09", groupLabel: "Modul 09" },
];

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
      const codePath = path.join(dir, "main.rs");
      const metaPath = path.join(dir, "meta.json");
      if (!fs.existsSync(codePath) || !fs.existsSync(metaPath)) {
        throw new Error(
          `sample tidak lengkap: ${path.relative(process.cwd(), dir)} (butuh main.rs + meta.json)`,
        );
      }
      const meta = JSON.parse(fs.readFileSync(metaPath, "utf8"));
      if (!meta.title) throw new Error(`meta.json tanpa title: ${path.relative(process.cwd(), metaPath)}`);

      samples.push({
        id: meta.id || dirName,
        title: meta.title,
        group: root.group,
        groupLabel: root.groupLabel,
        topic: meta.topic || "",
        code: fs.readFileSync(codePath, "utf8"),
        notes: Array.isArray(meta.notes) ? meta.notes : [],
        guide: meta.guide || null,
      });
    }
  }
  return samples;
}

function findRustc() {
  if (process.env.RUSTC) return process.env.RUSTC;
  const r = spawnSync("rustc", ["--version"], { encoding: "utf8" });
  if (!r.error) return "rustc";
  const candidates = [
    path.join(process.env.USERPROFILE || "", ".cargo", "bin", "rustc.exe"),
    "C:\\Users\\Engineer\\.cargo\\bin\\rustc.exe",
  ];
  for (const c of candidates) {
    try { if (fs.existsSync(c)) return c; } catch (e) {}
  }
  return null;
}

const RUSTC = findRustc();

function compileAndRun(code) {
  const t0 = Date.now();
  if (!RUSTC) {
    return {
      ok: false, code: -1, ms: 0, stdout: "",
      stderr: "rustc tidak ditemukan. Install Rust (rustup) atau set RUSTC=C:\\path\\to\\rustc.exe",
    };
  }
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), "rustc-web-"));
  try {
    fs.writeFileSync(path.join(dir, "main.rs"), code, "utf8");

    const c = spawnSync(RUSTC, ["--edition", "2021", "-O", "-o", "main.exe", "main.rs"], {
      cwd: dir, encoding: "utf8", timeout: 20000, maxBuffer: 8 * 1024 * 1024,
    });
    if (c.error) throw c.error;
    if (c.status !== 0) {
      return {
        ok: false, code: c.status ?? -1, ms: Date.now() - t0, stdout: "",
        stderr: ((c.stderr || c.stdout || "").trim() || "Compilasi gagal") + "\n",
      };
    }

    const exe = path.join(dir, "main.exe");
    const r = spawnSync(exe, [], { cwd: dir, encoding: "utf8", timeout: 5000, maxBuffer: 8 * 1024 * 1024 });
    if (r.error) {
      if (r.error.code === "ETIMEDOUT") {
        return { ok: true, code: -1, ms: Date.now() - t0, stdout: "", stderr: "Program melewati batas 5 detik — dihentikan.\n" };
      }
      throw r.error;
    }
    return {
      ok: true, code: r.status ?? -1, ms: Date.now() - t0,
      stdout: r.stdout || "", stderr: r.stderr || "",
    };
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
    const r = spawnSync(RUSTC || "rustc", ["--version"], { encoding: "utf8" });
    send(200, { found: !!RUSTC, rustc: r.error ? "" : (r.stdout || "").trim() });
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
      let code = "";
      try { code = JSON.parse(body).code || ""; } catch (e) { code = ""; }
      if (!code.trim()) return send(400, { ok: false, code: -1, ms: 0, stdout: "", stderr: "Kode kosong.\n" });
      send(200, compileAndRun(code));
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
  console.log(RUSTC ? `rustc: ${RUSTC}` : "rustc: TIDAK DITEMUKAN (set RUSTC=...)\nSet RUSTC=C:\\path\\to\\rustc.exe");
});
