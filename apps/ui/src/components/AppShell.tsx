import { NavLink } from 'react-router-dom';
import { useRecorderStore } from '../state/recorderStore';
import { useTheme } from '../state/theme';
import { StatusPill } from './StatusPill';
import { appConfig } from '../config/appConfig';
import styles from './AppShell.module.css';

export const AppShell = ({ children }: { children: React.ReactNode }) => {
  const {
    state: { status, lastMessage },
  } = useRecorderStore();
  const { theme, toggleTheme } = useTheme();

  return (
    <div className={styles.shell}>
      <aside className={styles.sidebar}>
        <div className={styles.brand}>
          <span className={styles.logo}>CR</span>
          <div>
            <h1>Clip Recorder</h1>
            <p>Capture rapido e focado</p>
          </div>
        </div>
        <nav className={styles.nav}>
          <NavLink to="/" className={({ isActive }) => (isActive ? styles.active : '')}>
            Home
          </NavLink>
          <NavLink to="/library" className={({ isActive }) => (isActive ? styles.active : '')}>
            Library
          </NavLink>
          <NavLink to="/settings" className={({ isActive }) => (isActive ? styles.active : '')}>
            Settings
          </NavLink>
        </nav>
        <div className={styles.sidebarFooter}>
          <p className={styles.hint}>Status atual</p>
          <StatusPill status={status} />
        </div>
      </aside>
      <main className={styles.content}>
        <header className={styles.header}>
          <div className={styles.headerLeft}>
            <div className={styles.windowControls}>
              <span className={styles.dot} />
              <span className={styles.dot} />
              <span className={styles.dot} />
            </div>
            <div>
              <h2>Clip Recorder</h2>
              <p>{lastMessage}</p>
            </div>
          </div>
          <div className={styles.headerActions}>
            <StatusPill status={status} />
            <span className={styles.modeBadge}>Mode: {appConfig.recorderMode}</span>
            <button className={styles.themeToggle} onClick={toggleTheme} type="button">
              {theme === 'light' ? 'Dark' : 'Light'} mode
            </button>
          </div>
        </header>
        <section className={styles.page}>{children}</section>
      </main>
    </div>
  );
};
