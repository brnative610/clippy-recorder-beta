import { ClipList } from '../components/ClipList';
import { useRecorderStore } from '../state/recorderStore';
import styles from './Library.module.css';

export const Library = () => {
  const {
    state: { recentClips },
  } = useRecorderStore();

  return (
    <div className={styles.wrapper}>
      <div className={styles.header}>
        <div>
          <h3>Library</h3>
          <p>Seus clipes mais recentes, prontos para revisar.</p>
        </div>
        <button className={styles.filter}>Filters</button>
      </div>
      <ClipList clips={recentClips} />
    </div>
  );
};
