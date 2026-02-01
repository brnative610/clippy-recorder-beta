import type { CaptureConfig, ClipItem, RecorderStatus } from '@shared/types';
import React, { createContext, useCallback, useContext, useEffect, useMemo, useReducer } from 'react';
import { recorderClient } from '../services/recorderClient';

type RecorderState = {
  status: RecorderStatus;
  recentClips: ClipItem[];
  lastMessage: string;
  isBusy: boolean;
  captureConfig: CaptureConfig;
};

type RecorderAction =
  | { type: 'setStatus'; payload: { status: RecorderStatus; recentClips: ClipItem[] } }
  | { type: 'setBusy'; payload: boolean }
  | { type: 'setMessage'; payload: string }
  | { type: 'setConfig'; payload: CaptureConfig };

const initialState: RecorderState = {
  status: 'idle',
  recentClips: [],
  lastMessage: 'Pronto para gravar.',
  isBusy: false,
  captureConfig: {
    source: 'screen',
    withSystemAudio: false,
    withMicrophone: false,
  },
};

const recorderReducer = (state: RecorderState, action: RecorderAction): RecorderState => {
  switch (action.type) {
    case 'setStatus':
      return { ...state, status: action.payload.status, recentClips: action.payload.recentClips };
    case 'setBusy':
      return { ...state, isBusy: action.payload };
    case 'setMessage':
      return { ...state, lastMessage: action.payload };
    case 'setConfig':
      return { ...state, captureConfig: action.payload };
    default:
      return state;
  }
};

type RecorderContextValue = {
  state: RecorderState;
  startRecording: (config: CaptureConfig) => Promise<void>;
  stopRecording: () => Promise<void>;
  saveClip: () => Promise<void>;
  refreshStatus: () => Promise<void>;
  setCaptureConfig: (config: CaptureConfig) => void;
};

const RecorderContext = createContext<RecorderContextValue | null>(null);

export const RecorderProvider = ({ children }: { children: React.ReactNode }) => {
  const [state, dispatch] = useReducer(recorderReducer, initialState);

  const run = useCallback(
    async (
      command: () => Promise<{ message: string; data: { status: RecorderStatus; recentClips: ClipItem[] } }>,
    ) => {
      dispatch({ type: 'setBusy', payload: true });
      try {
        const response = await command();
        // Logs ajudam a entender o fluxo entre UI e backend.
        console.info('[Recorder]', response.message);
        dispatch({ type: 'setStatus', payload: response.data });
        dispatch({ type: 'setMessage', payload: response.message });
      } catch (error) {
        console.error('[Recorder] Falha ao chamar backend.', error);
        dispatch({
          type: 'setMessage',
          payload: 'Backend indisponivel. Verifique se o servidor esta rodando.',
        });
      } finally {
        dispatch({ type: 'setBusy', payload: false });
      }
    },
    [],
  );

  const startRecording = useCallback(
    async (config: CaptureConfig) => {
      dispatch({ type: 'setConfig', payload: config });
      await run(() => recorderClient.start(config));
    },
    [run],
  );

  const stopRecording = useCallback(async () => {
    await run(() => recorderClient.stop());
  }, [run]);

  const saveClip = useCallback(async () => {
    await run(() => recorderClient.saveClip());
  }, [run]);

  const refreshStatus = useCallback(async () => {
    await run(() => recorderClient.status());
  }, [run]);

  const setCaptureConfig = useCallback((config: CaptureConfig) => {
    dispatch({ type: 'setConfig', payload: config });
  }, []);

  useEffect(() => {
    refreshStatus();
  }, [refreshStatus]);

  const value = useMemo(
    () => ({
      state,
      startRecording,
      stopRecording,
      saveClip,
      refreshStatus,
      setCaptureConfig,
    }),
    [state, startRecording, stopRecording, saveClip, refreshStatus, setCaptureConfig],
  );

  return <RecorderContext.Provider value={value}>{children}</RecorderContext.Provider>;
};

export const useRecorderStore = () => {
  const context = useContext(RecorderContext);
  if (!context) {
    throw new Error('useRecorderStore deve ser usado dentro de RecorderProvider');
  }
  return context;
};
