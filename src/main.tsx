import {createRoot} from 'react-dom/client';
import App from './App.tsx';
import NativeEditorPreview from './components/NativeEditorPreview.tsx';
import './index.css';

function isNativeEditorPreviewRoute(): boolean {
  if (typeof window === 'undefined') return false;
  const params = new URLSearchParams(window.location.search);
  const view = params.get('view');
  const path = window.location.pathname;
  return view === 'native-editor' || path === '/native-preview' || path === '/native-preview/';
}

const RootComponent = isNativeEditorPreviewRoute() ? NativeEditorPreview : App;

createRoot(document.getElementById('root')!).render(<RootComponent />);
