import Cameras from '../../components/cameras/Cameras';
import ExcavatorView from './ExcavatorView';
import { useSubscriber } from '../../socket/useSubscriber';
import { type ReceiveExcavatorStatus } from '../../socket/data/excavator';

import styles from './Excavator.module.scss';

function Excavator() {
	const excavator = useSubscriber<ReceiveExcavatorStatus>('excavatorStatus');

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
			<section className={`${styles.panel} ${styles.side}`}>
				<ExcavatorView excavator={excavator} />
			</section>
		</div>
	);
}

export default Excavator;
