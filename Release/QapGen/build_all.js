#!/usr/bin/env node
'use strict';

const fs = require('fs');
const path = require('path');
const crypto = require('crypto');
const { spawnSync } = require('child_process');

// ---- Конфигурация ----
const SCRIPT_DIR = __dirname;
const QAPGEN = path.join(SCRIPT_DIR, 'QapGen.exe');
const CACHE_FILE = path.join(SCRIPT_DIR, 'qapgen_cache.json');

// Пары: вход -> выход. Пути к выходам относительны SCRIPT_DIR.
const TARGETS = [
  {
    input:  't_simple_stat_lex(source).qapdsl2.hpp',
    output: '../../Sgon/tssls.inl',
  },
  {
    input:  't_asmcpplike2016.qapdsl2.hpp',
    output: '../../Sgon/tacl2016.inl',
  },
  {
    input:  't_qap_run2026.qapdsl2.hpp',
    output: '../../Sgon/tqr2026.inl',
  },
];

// ---- Утилиты ----

function sha256File(filePath) {
  const data = fs.readFileSync(filePath);
  return crypto.createHash('sha256').update(data).digest('hex');
}

function fileExists(p) {
  try { fs.accessSync(p, fs.constants.F_OK); return true; }
  catch { return false; }
}

function loadCache() {
  if (!fileExists(CACHE_FILE)) return {};
  try {
    const raw = fs.readFileSync(CACHE_FILE, 'utf8');
    return JSON.parse(raw);
  } catch (e) {
    console.warn(`[qapgen] не удалось прочитать кэш (${CACHE_FILE}): ${e.message}. Начинаю с нуля.`);
    return {};
  }
}

function saveCache(cache) {
  fs.writeFileSync(CACHE_FILE, JSON.stringify(cache, null, 2) + '\n', 'utf8');
}

function ensureDir(filePath) {
  const dir = path.dirname(filePath);
  if (!fileExists(dir)) {
    fs.mkdirSync(dir, { recursive: true });
  }
}

// ---- Основная логика ----

function main() {
  if (!fileExists(QAPGEN)) {
    console.error(`[qapgen] не найден QapGen.exe: ${QAPGEN}`);
    process.exit(1);
  }

  const qapgenHash = sha256File(QAPGEN);
  const cache = loadCache();

  // Если сам QapGen изменился — сбрасываем кэш входов,
  // чтобы перегенерировать всё.
  if (cache._qapgenHash !== qapgenHash) {
    if (cache._qapgenHash) {
      console.log('[qapgen] QapGen.exe изменился — перегенерирую всё.');
    }
    cache._qapgenHash = qapgenHash;
    cache.targets = {};
  }

  if (!cache.targets) cache.targets = {};

  let built = 0;
  let skipped = 0;
  let failed = 0;

  for (const t of TARGETS) {
    const inputPath = path.join(SCRIPT_DIR, t.input);
    const outputPath = path.resolve(SCRIPT_DIR, t.output);

    if (!fileExists(inputPath)) {
      console.error(`[qapgen] нет входного файла: ${inputPath}`);
      failed++;
      continue;
    }

    const inputHash = sha256File(inputPath);
    const prev = cache.targets[t.input];

    const needBuild =
      !prev ||
      prev.inputHash !== inputHash ||
      prev.qapgenHash !== qapgenHash ||
      !fileExists(outputPath);

    if (!needBuild) {
      console.log(`[qapgen] ${t.input} — без изменений, пропускаю.`);
      skipped++;
      continue;
    }

    console.log(`[qapgen] ${t.input} -> ${t.output} ...`);
    ensureDir(outputPath);

    // Запускаем QapGen.exe и перенаправляем stdout в файл.
    const res = spawnSync(QAPGEN, [t.input], {
      cwd: SCRIPT_DIR,
      // stdout в файл, stderr — в консоль
      stdio: ['ignore', 'pipe', 'inherit'],
      // Важно: без shell, чтобы > не интерпретировался.
    });

    if (res.error) {
      console.error(`[qapgen] ошибка запуска для ${t.input}: ${res.error.message}`);
      failed++;
      continue;
    }

    if (res.status !== 0) {
      console.error(`[qapgen] QapGen вернул код ${res.status} для ${t.input}`);
      // Всё равно запишем то, что успело выйти, чтобы не потерять диагностику.
      if (res.stdout) fs.writeFileSync(outputPath, res.stdout);
      failed++;
      continue;
    }

    fs.writeFileSync(outputPath, res.stdout);
    cache.targets[t.input] = {
      inputHash,
      qapgenHash,
      output: t.output,
      builtAt: new Date().toISOString(),
    };
    built++;
    console.log(`[qapgen]   готово.`);
  }

  saveCache(cache);

  console.log(`[qapgen] итог: собрано ${built}, пропущено ${skipped}, ошибок ${failed}.`);
  process.exit(failed ? 1 : 0);
}

main();