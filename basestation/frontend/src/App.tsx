import './styles/global.scss';

import { useState, createContext } from 'react';
import type { ReactNode } from 'react';
import { SocketProvider } from './socket/SocketProvider';
import CameraRoom from './components/cameras/CameraRoom';

import type { InfoBox } from './components/banner/Banner';
import Layout from './components/layout/Layout';
import Drive from './views/drive/Drive';
import Arm from './views/arm/Arm';
import Science from './views/science/Science';
import Excavator from './views/excavator/Excavator';
import PDB from './views/pdb/PDB';
import { useSubscriber } from './socket/useSubscriber';
import type { HealthReceive } from './socket/data/health';
// Placeholders until these come from the backend

export const pages = ['Drive', 'Arm', 'Science', 'Excavator', 'PDB'] as const;
export type Page = (typeof pages)[number];


const views: Record<Page, ReactNode> = {
	Drive: <Drive />,
	Arm: <Arm />,
	Science: <Science />,
  Excavator: <Excavator />,
	PDB: <PDB />
};

type Theme = 'Dark' | 'Light';

function App() {
  const [baseUrl, setBaseUrl] = useState<string>('ws://127.0.0.1:8000')
	const [page, setPage] = useState<Page>('Drive');
	const themeContext = createContext<Theme>('Dark');



  return (

    <SocketProvider baseUrl={baseUrl} >
  		<CameraRoom>
        <Layout
      		page={page}
      		onPageChange={setPage}
        >
          {views[page]}
        </Layout>
  		</CameraRoom>
    </SocketProvider>
	);
}

export default App;
