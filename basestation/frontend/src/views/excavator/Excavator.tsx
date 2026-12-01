import Cameras from '../../components/cameras/Cameras';

import styles from './Excavator.module.scss';

function Excavator() {
	return (
		<div className={styles.body}>
			<section className={styles.panel}>
				{/* Rename cameras once decided where they are going */}
				<Cameras
					cameras={[
						'excavator-bucket',
						'drive-front',
						'excavator-left',
						'excavator-right',
					]}
				/>
			</section>
		</div>
	);
}

export default Excavator;
