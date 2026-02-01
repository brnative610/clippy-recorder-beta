export type RecorderStatus = 'idle' | 'recording' | 'saving';

export type CaptureSource = 'screen' | 'window' | 'app';

export type CaptureConfig = {
  source: CaptureSource;
  withSystemAudio: boolean;
  withMicrophone: boolean;
};

export type ClipItem = {
  id: string;
  title: string;
  createdAt: string;
  duration: string;
  size: string;
};

export type RecorderResponse<T> = {
  ok: boolean;
  command: string;
  state: RecorderStatus;
  message: string;
  data: T;
};

export type RecorderStatusPayload = {
  status: RecorderStatus;
  recentClips: ClipItem[];
};
