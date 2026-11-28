import Cameras from '../../components/cameras/Cameras'
import IMU from './IMU'
import { useTopic } from '../../socket/useTopic';
import { type ReceiveIMU } from '../../socket/data/imu';

import styles from './Drive.module.scss'

function Drive() {
  const imu = useTopic<ReceiveIMU>('IMU');

	return (
		<div className={styles.body}>
			<section className={styles.panel}>
				<Cameras />
			</section>
      <section className={styles.panel}>
        <IMU imu={imu} />
			</section>
		</div>
	);
}

export default Drive
