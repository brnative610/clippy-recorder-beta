export type RecorderMode = 'mock' | 'real';

export const appConfig = {
  // Centraliza a configuracao para evitar hardcodes espalhados.
  recorderMode: (import.meta.env.VITE_RECORDER_MODE ?? 'mock') as RecorderMode,
  apiBaseUrl: import.meta.env.VITE_RECORDER_BASE_URL ?? 'http://localhost:4895',
};
