import type { ReactNode } from 'react';
import Banner from '../banner/Banner';
import type { InfoBox } from '../banner/Banner';
import Navbar from '../navbar/Navbar';
import type { Page } from '../../types/Pages';
import styles from './Layout.module.scss';
import Science from '../../views/science/Science';

type LayoutProps = {
	page: Page;
	onPageChange: (page: Page) => void;
  infoBoxes: InfoBox[];
	showNav?: boolean;
	children: ReactNode;
};

function Layout({ page, onPageChange, infoBoxes, showNav = true, children }: LayoutProps) {
	return (
		<div className={styles.layout}>
      {showNav && <Banner pageName={page} infoBoxes={infoBoxes} />}
      {showNav && <Navbar page={page} onPageChange={onPageChange} />}
      {/*<main className={styles.content}>{children}</main>*/}
      <main className={styles.content}><Science/></main>
		</div>
	);
}

export default Layout;
