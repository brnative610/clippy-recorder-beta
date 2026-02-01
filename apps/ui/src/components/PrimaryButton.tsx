import styles from './PrimaryButton.module.css';

type PrimaryButtonProps = {
  label: string;
  onClick: () => void;
  disabled?: boolean;
  tone?: 'start' | 'stop';
};

export const PrimaryButton = ({ label, onClick, disabled, tone = 'start' }: PrimaryButtonProps) => {
  return (
    <button
      className={`${styles.button} ${styles[tone]}`}
      type="button"
      onClick={onClick}
      disabled={disabled}
    >
      {label}
    </button>
  );
};
