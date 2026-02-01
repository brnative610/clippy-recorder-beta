const { app, BrowserWindow, shell } = require('electron');
const path = require('path');

const createWindow = () => {
  const win = new BrowserWindow({
    width: 1200,
    height: 760,
    minWidth: 1024,
    minHeight: 680,
    backgroundColor: '#0e1119',
    titleBarStyle: 'hiddenInset',
    webPreferences: {
      preload: path.join(__dirname, 'preload.js'),
      contextIsolation: true,
    },
  });

  const devUrl = process.env.VITE_DEV_SERVER_URL;
  if (devUrl) {
    win.loadURL(devUrl);
    win.webContents.openDevTools({ mode: 'detach' });
  } else if (app.isPackaged) {
    const uiPath = path.join(process.resourcesPath, 'ui', 'index.html');
    win.loadFile(uiPath);
  } else {
    const uiPath = path.join(__dirname, '..', '..', 'ui', 'dist', 'index.html');
    win.loadFile(uiPath);
  }

  win.webContents.setWindowOpenHandler(({ url }) => {
    shell.openExternal(url);
    return { action: 'deny' };
  });
};

app.whenReady().then(() => {
  createWindow();
  app.on('activate', () => {
    if (BrowserWindow.getAllWindows().length === 0) {
      createWindow();
    }
  });
});

app.on('window-all-closed', () => {
  if (process.platform !== 'darwin') {
    app.quit();
  }
});

// OPTIONAL: iniciar o recorder-core.exe aqui e gerenciar ciclo de vida.
