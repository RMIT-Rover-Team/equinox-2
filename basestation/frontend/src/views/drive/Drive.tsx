import Cameras from '../../components/cameras/Cameras';
import IMU from './IMU';
import RoverView from './RoverView';
import { useSubscriber } from '../../socket/useSubscriber';
import { type ReceiveIMU } from '../../socket/data/imu';
import { type ReceiveDriveStatus } from '../../socket/data/drive';

import styles from './Drive.module.scss';

function Drive() {
	const imu = useSubscriber<ReceiveIMU>('IMUStatus');
	const drive = useSubscriber<ReceiveDriveStatus>('driveStatus');

	return (
		<div className={styles.body}>
			<section className={styles.panel}>
				{/* Rename cameras once decided where they are going */}
				<Cameras
					cameras={['drive-front', 'drive-rear', 'drive-left', 'drive-right']}
				/>
			</section>
			<section className={`${styles.panel} ${styles.side}`}>
				<RoverView drive={drive} />
				<IMU imu={imu} />
			</section>
		</div>
	);
}

export default Drive;
