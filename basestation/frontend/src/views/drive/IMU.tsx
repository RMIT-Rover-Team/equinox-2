import styles from './IMU.module.scss';
import { ArtificialHorizon } from './ArtificialHorizon';
import { type ReceiveIMU } from '../../socket/data/imu';

type IMUProps = {
  imu?: ReceiveIMU; // undefined until the first IMU message arrives
};

function formatAngle(value: number | undefined, signed = true) {
  if (value === undefined) return '—';
  return `${signed && value > 0 ? '+' : ''}${value.toFixed(1)}°`;
}

function IMU({ imu }: IMUProps) {
  return (
    <div id='IMU' className={styles.module}>
      <div className={styles.horizon}>
        <h2 className={styles.horizon__title}>Horizon</h2>
        <section className={styles.horizon__container}>
          <div className={styles.horizon__instrument}>
            <ArtificialHorizon
              pitch={imu?.pitch ?? 0}
              roll={imu?.roll ?? 0}
              yaw={imu?.yaw}
            />
          </div>
          <section className={styles.horizon__metrics}>
            <div className={styles.horizon__metric}>
              <h3>Pitch</h3>
              <p className={Math.abs(imu?.pitch ?? 0) >= 20 ? styles.horizon__warning : undefined}>
                {formatAngle(imu?.pitch)}
              </p>
            </div>
            <div className={styles.horizon__metric}>
              <h3>Roll</h3>
              <p className={Math.abs(imu?.roll ?? 0) >= 20 ? styles.horizon__warning : undefined}>
                {formatAngle(imu?.roll)}
              </p>
            </div>
            <div className={`${styles.horizon__metric} ${styles.horizon__yaw}`}>
              <h3>Heading (Yaw)</h3>
              <p>{formatAngle(imu?.yaw, false)}</p>
            </div>
          </section>
        </section>
      </div>
    </div>
  );
}

export default IMU;
