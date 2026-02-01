import type { ClipItem } from '@shared/types';
import styles from './ClipList.module.css';

export const ClipList = ({ clips }: { clips: ClipItem[] }) => {
  if (clips.length === 0) {
    return (
      <div className={styles.empty}>
        <h4>Nenhum clip ainda</h4>
        <p>Inicie uma gravacao e use Save Clip para gerar o primeiro item.</p>
      </div>
    );
  }
  return (
    <div className={styles.list}>
      {clips.map((clip) => (
        <div key={clip.id} className={styles.item}>
          <div>
            <h4>{clip.title}</h4>
            <p>{clip.createdAt}</p>
          </div>
          <div className={styles.meta}>
            <span>{clip.duration}</span>
            <span>{clip.size}</span>
          </div>
        </div>
      ))}
    </div>
  );
};
