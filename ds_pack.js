const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');

(async () => {
  const cwd = process.cwd();
  const folderName = path.basename(cwd);
  const outZip = path.join(cwd, `${folderName}.zip`);

  const files = execFileSync('git', ['ls-files', '-z'], { cwd, encoding: 'buffer' })
    .toString('utf8').split('\0').filter(Boolean);

  if (files.length === 0) {
    console.error('git ls-files returned empty');
    process.exit(1);
  }

  // Ключевое изменение: динамический импорт ESM-пакета
  const { ZipArchive } = await import('archiver');
  const archive = new ZipArchive({ zlib: { level: 9 } });

  const output = fs.createWriteStream(outZip);
  output.on('close', () => {
    console.log(`Готово: ${outZip} (${archive.pointer()} байт)`);
  });
  archive.on('error', (err) => { throw err; });
  archive.pipe(output);

  for (const file of files) {
    archive.file(path.join(cwd, file), { name: `${folderName}/${file}` });
  }
  archive.finalize();
})();