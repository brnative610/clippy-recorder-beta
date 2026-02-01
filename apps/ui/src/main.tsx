import React from 'react';
import ReactDOM from 'react-dom/client';
import { HashRouter } from 'react-router-dom';
import { App } from './App';
import { RecorderProvider } from './state/recorderStore';
import { ThemeProvider } from './state/theme';
import './styles/global.css';

ReactDOM.createRoot(document.getElementById('root')!).render(
  <React.StrictMode>
    <ThemeProvider>
      <RecorderProvider>
        <HashRouter>
          <App />
        </HashRouter>
      </RecorderProvider>
    </ThemeProvider>
  </React.StrictMode>,
);
