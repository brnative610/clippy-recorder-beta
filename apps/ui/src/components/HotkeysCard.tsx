import styles from './HotkeysCard.module.css';

const hotkeys = [
  { label: 'Start/Stop', value: 'Ctrl + Shift + R' },
  { label: 'Save Clip', value: 'Ctrl + Shift + S' },
  { label: 'Open Library', value: 'Ctrl + Shift + L' },
];

export const HotkeysCard = () => {
  return (
    <div className={styles.card}>
      <div>
        <h3>Hotkeys</h3>
        <p>Atalhos mockados para agilizar o fluxo.</p>
      </div>
      <div className={styles.list}>
        {hotkeys.map((hotkey) => (
          <div key={hotkey.label} className={styles.row}>
            <span>{hotkey.label}</span>
            <code>{hotkey.value}</code>
          </div>
        ))}
      </div>
    </div>
  );
};
