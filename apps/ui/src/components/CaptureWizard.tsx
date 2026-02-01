import type { CaptureConfig } from '@shared/types';
import { useState } from 'react';
import styles from './CaptureWizard.module.css';

type CaptureWizardProps = {
  initial: CaptureConfig;
  onCancel: () => void;
  onConfirm: (config: CaptureConfig) => void;
};

export const CaptureWizard = ({ initial, onCancel, onConfirm }: CaptureWizardProps) => {
  const [config, setConfig] = useState<CaptureConfig>(initial);

  return (
    <div className={styles.backdrop}>
      <div className={styles.modal}>
        <div className={styles.header}>
          <h3>Antes de gravar</h3>
          <p>Escolha a fonte e o audio para esta captura.</p>
        </div>

        <div className={styles.section}>
          <h4>Fonte de captura</h4>
          <div className={styles.options}>
            <button
              type="button"
              className={config.source === 'screen' ? styles.active : ''}
              onClick={() => setConfig({ ...config, source: 'screen' })}
            >
              Tela inteira
            </button>
            <button
              type="button"
              className={config.source === 'window' ? styles.active : ''}
              onClick={() => setConfig({ ...config, source: 'window' })}
            >
              Janela
            </button>
            <button
              type="button"
              className={config.source === 'app' ? styles.active : ''}
              onClick={() => setConfig({ ...config, source: 'app' })}
            >
              Aplicativo
            </button>
          </div>
        </div>

        <div className={styles.section}>
          <h4>Audio</h4>
          <label className={styles.toggle}>
            <input
              type="checkbox"
              checked={config.withSystemAudio}
              onChange={(event) =>
                setConfig({ ...config, withSystemAudio: event.target.checked })
              }
            />
            Audio do sistema
          </label>
          <label className={styles.toggle}>
            <input
              type="checkbox"
              checked={config.withMicrophone}
              onChange={(event) =>
                setConfig({ ...config, withMicrophone: event.target.checked })
              }
            />
            Microfone
          </label>
        </div>

        <div className={styles.actions}>
          <button type="button" className={styles.secondary} onClick={onCancel}>
            Cancelar
          </button>
          <button type="button" className={styles.primary} onClick={() => onConfirm(config)}>
            Iniciar gravacao
          </button>
        </div>
      </div>
    </div>
  );
};
