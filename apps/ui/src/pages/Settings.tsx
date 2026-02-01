import { appConfig } from '../config/appConfig';
import { useTheme } from '../state/theme';
import styles from './Settings.module.css';

export const Settings = () => {
  const { theme, toggleTheme } = useTheme();

  return (
    <div className={styles.wrapper}>
      <div className={styles.card}>
        <h3>Appearance</h3>
        <p>Alterne entre tema claro e escuro.</p>
        <button className={styles.toggle} onClick={toggleTheme}>
          Tema atual: {theme === 'light' ? 'Claro' : 'Escuro'}
        </button>
      </div>
      <div className={styles.card}>
        <h3>Recorder Mode</h3>
        <p>Modo ativo: {appConfig.recorderMode.toUpperCase()}</p>
        <span className={styles.note}>
          Para mudar, ajuste VITE_RECORDER_MODE nas variaveis de ambiente.
        </span>
      </div>
    </div>
  );
};
