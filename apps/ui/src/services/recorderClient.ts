import type {
  CaptureConfig,
  ClipItem,
  RecorderResponse,
  RecorderStatus,
  RecorderStatusPayload,
} from '@shared/types';
import { appConfig } from '../config/appConfig';
import { mockClips } from '../mock/clipData';

type RecorderClient = {
  status: () => Promise<RecorderResponse<RecorderStatusPayload>>;
  start: (config: CaptureConfig) => Promise<RecorderResponse<RecorderStatusPayload>>;
  stop: () => Promise<RecorderResponse<RecorderStatusPayload>>;
  saveClip: () => Promise<RecorderResponse<RecorderStatusPayload>>;
  health: () => Promise<RecorderResponse<{ ok: boolean }>>;
};

const delay = (ms: number) => new Promise((resolve) => setTimeout(resolve, ms));

const createMockClient = (): RecorderClient => {
  let status: RecorderStatus = 'idle';
  let recentClips: ClipItem[] = [...mockClips];

  const respond = (command: string, message: string) => ({
    ok: true,
    command,
    state: status,
    message,
    data: {
      status,
      recentClips,
    },
  });

  return {
    async status() {
      await delay(300);
      return respond('status', 'Estado atual carregado (mock).');
    },
    async start(_config) {
      status = 'recording';
      await delay(300);
      return respond('start', 'Gravacao iniciada (mock).');
    },
    async stop() {
      status = 'idle';
      await delay(300);
      return respond('stop', 'Gravacao encerrada (mock).');
    },
    async saveClip() {
      status = 'saving';
      await delay(450);
      status = 'idle';
      const nextId = `clip-${String(recentClips.length + 1).padStart(3, '0')}`;
      recentClips = [
        {
          id: nextId,
          title: `New Clip ${recentClips.length + 1}`,
          createdAt: 'Agora',
          duration: '00:18',
          size: '32 MB',
        },
        ...recentClips,
      ];
      return respond('save-clip', 'Clip salvo (mock).');
    },
    async health() {
      await delay(150);
      return {
        ok: true,
        command: 'health',
        state: status,
        message: 'Mock backend OK.',
        data: { ok: true },
      };
    },
  };
};

const createHttpClient = (): RecorderClient => {
  const baseUrl = appConfig.apiBaseUrl;

  const getJson = async <T,>(path: string): Promise<T> => {
    const response = await fetch(`${baseUrl}${path}`);
    return (await response.json()) as T;
  };

  const postJson = async <T,>(path: string, body: unknown): Promise<T> => {
    const response = await fetch(`${baseUrl}${path}`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(body),
    });
    return (await response.json()) as T;
  };

  return {
    status: () => getJson('/status'),
    start: (config) => postJson('/command', { command: 'start', config }),
    stop: () => postJson('/command', { command: 'stop' }),
    saveClip: () => postJson('/command', { command: 'save-clip' }),
    health: () => getJson('/health'),
  };
};

export const recorderClient: RecorderClient =
  appConfig.recorderMode === 'real'
    ? createHttpClient()
    : createMockClient();

// ALT: poderiamos injetar o client via DI para testes mais detalhados.
