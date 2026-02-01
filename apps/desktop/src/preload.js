const { contextBridge } = require('electron');

contextBridge.exposeInMainWorld('clipRecorder', {
  platform: process.platform,
});
