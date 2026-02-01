const https = require('https');
const path = require('path');
const fs = require('fs');
const { execSync } = require('child_process');

const downloadUrl = 'https://www.gyan.dev/ffmpeg/builds/ffmpeg-release-essentials.zip';
const rootDir = path.resolve(__dirname, '..');
const toolsDir = path.join(rootDir, 'apps', 'recorder-core', 'tools', 'ffmpeg');
const tempZip = path.join(rootDir, 'apps', 'recorder-core', 'tools', 'ffmpeg.zip');

const ensureDir = (dir) => {
  if (!fs.existsSync(dir)) {
    fs.mkdirSync(dir, { recursive: true });
  }
};

const downloadFile = (url, destination) =>
  new Promise((resolve, reject) => {
    const file = fs.createWriteStream(destination);
    https
      .get(url, (response) => {
        if (response.statusCode >= 300 && response.statusCode < 400 && response.headers.location) {
          file.close();
          fs.unlink(destination, () => {
            downloadFile(response.headers.location, destination).then(resolve).catch(reject);
          });
          return;
        }
        if (response.statusCode !== 200) {
          reject(new Error(`Falha no download: ${response.statusCode}`));
          return;
        }
        response.pipe(file);
        file.on('finish', () => file.close(resolve));
      })
      .on('error', (error) => {
        fs.unlink(destination, () => reject(error));
      });
  });

const findFfmpegExe = (dir) => {
  const entries = fs.readdirSync(dir, { withFileTypes: true });
  for (const entry of entries) {
    const fullPath = path.join(dir, entry.name);
    if (entry.isDirectory()) {
      const nested = findFfmpegExe(fullPath);
      if (nested) {
        return nested;
      }
    }
    if (entry.isFile() && entry.name.toLowerCase() === 'ffmpeg.exe') {
      return fullPath;
    }
  }
  return null;
};

const run = async () => {
  if (process.platform !== 'win32') {
    console.error('Este script suporta apenas Windows.');
    process.exit(1);
  }

  ensureDir(path.dirname(tempZip));
  ensureDir(toolsDir);

  console.log('[ffmpeg] Baixando...');
  await downloadFile(downloadUrl, tempZip);

  const extractDir = path.join(rootDir, 'apps', 'recorder-core', 'tools', 'ffmpeg-extract');
  if (fs.existsSync(extractDir)) {
    fs.rmSync(extractDir, { recursive: true, force: true });
  }
  ensureDir(extractDir);

  console.log('[ffmpeg] Extraindo...');
  execSync(`powershell -Command "Expand-Archive -Path '${tempZip}' -DestinationPath '${extractDir}' -Force"`, {
    stdio: 'inherit',
  });

  const ffmpegPath = findFfmpegExe(extractDir);
  if (!ffmpegPath) {
    throw new Error('ffmpeg.exe nao encontrado no zip.');
  }

  const targetPath = path.join(toolsDir, 'ffmpeg.exe');
  fs.copyFileSync(ffmpegPath, targetPath);
  console.log(`[ffmpeg] OK: ${targetPath}`);

  fs.rmSync(extractDir, { recursive: true, force: true });
  fs.rmSync(tempZip, { force: true });
};

run().catch((error) => {
  console.error('[ffmpeg] Erro:', error.message);
  process.exit(1);
});
