import React from 'react';
import { ClipList } from '../components/ClipList';
import { CaptureWizard } from '../components/CaptureWizard';
import { HotkeysCard } from '../components/HotkeysCard';
import { PrimaryButton } from '../components/PrimaryButton';
import { useRecorderStore } from '../state/recorderStore';
import styles from './Home.module.css';

export const Home = () => {
  const {
    state: { status, recentClips, isBusy, captureConfig },
    startRecording,
    stopRecording,
    saveClip,
  } = useRecorderStore();

  const isRecording = status === 'recording';
  const [showWizard, setShowWizard] = React.useState(false);

  const handleStart = () => {
    setShowWizard(true);
  };

  return (
    <div className={styles.grid}>
      <section className={styles.hero}>
        <div className={styles.heroContent}>
          <h3>Quick Capture</h3>
          <p>Grave clipes em segundos com fluxo enxuto e visibilidade total do status.</p>
          <div className={styles.actions}>
            <PrimaryButton
              label={isRecording ? 'Stop Recording' : 'Start Recording'}
              onClick={isRecording ? stopRecording : handleStart}
              disabled={isBusy}
              tone={isRecording ? 'stop' : 'start'}
            />
            <button className={styles.secondary} onClick={saveClip} disabled={isBusy}>
              Save Clip
            </button>
          </div>
        </div>
        <div className={styles.heroCard}>
          <div>
            <h4>Library</h4>
            <p>Acesse seus clipes recentes e organize por projeto.</p>
          </div>
          <div>
            <h4>Settings</h4>
            <p>Defina preferencia de tema, armazenamento e hotkeys.</p>
          </div>
        </div>
      </section>

      <section className={styles.section}>
        <div className={styles.sectionHeader}>
          <h3>Recent Clips</h3>
          <span>{recentClips.length} itens</span>
        </div>
        <ClipList clips={recentClips} />
      </section>

      <section className={styles.section}>
        <HotkeysCard />
      </section>

      {showWizard && (
        <CaptureWizard
          initial={captureConfig}
          onCancel={() => setShowWizard(false)}
          onConfirm={(config) => {
            setShowWizard(false);
            startRecording(config);
          }}
        />
      )}
    </div>
  );
};
