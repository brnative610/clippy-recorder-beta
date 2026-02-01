import type { RecorderStatus } from '@shared/types';
import styles from './StatusPill.module.css';

const labels: Record<RecorderStatus, string> = {
  idle: 'Idle',
  recording: 'Recording',
  saving: 'Saving',
};

export const StatusPill = ({ status }: { status: RecorderStatus }) => {
  return <span className={`${styles.pill} ${styles[status]}`}>{labels[status]}</span>;
};
