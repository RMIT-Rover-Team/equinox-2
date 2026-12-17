import type { HealthReceive } from '../../socket/data/health';
import { useSubscriber } from '../../socket/useSubscriber';
import EStop from '../estop/EStop';
import styles from './Banner.module.scss';

export type InfoBox = {
	label: string;
	value: string;
};

type BannerProps = {
	pageName: string;
};

function Banner({ pageName }: BannerProps) {
 	const healthData = useSubscriber<HealthReceive>("HealthStatus");
  const cpu = healthData?.cpu;
  const host = healthData?.host;
  const mem = healthData?.mem;
  const temp = healthData?.temp;
  const timestamp = healthData?.timestamp;

   const infoBoxes: InfoBox[] = [
    { label: 'CPU', value: cpu ? cpu.toString() : '--' },
   	{ label: 'Host', value: host ?host.toString() : '--'  },
    { label: 'Mem', value: mem ? mem.toString() : '--' },
    { label: 'Temp', value: temp ? temp.toString() : '--'  },
    { label: 'Timestamp', value: timestamp ? timestamp.toString() : '--'  },
  ];
	return (
		<header className={styles.banner}>
			<div
				className={styles.title}
			>
				<div className={styles.marker}></div>
				<div>
					<h1 className={styles.pageName} >
						RMIT ROVER TEAM - {pageName}
					</h1>
				</div>
			</div>

			<div className={styles.infoBoxes}>
				{infoBoxes.map(({ label, value }) => (
					<div
						key={label}
						className={styles.infoBox}
					>
						<p className={styles.infoLabel}>{label}</p>
            <p className={styles.infoValue}>{value}</p>

					</div>
				))}
			</div>

			<EStop />
		</header>
	);
}

export default Banner;
