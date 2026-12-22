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

const STALE_AFTER_S = 3;

function fmt(value: number | undefined, digits = 0): string {
	return typeof value === 'number' && Number.isFinite(value) ? value.toFixed(digits) : '--';
}

function Banner({ pageName }: BannerProps) {
	const healthData = useSubscriber<HealthReceive>('HealthStatus');
	const hosts = Object.entries(healthData ?? {}).sort(([a], [b]) => a.localeCompare(b));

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
				{hosts.length === 0 ? (
					<div className={styles.infoBox}>
						<p className={styles.infoLabel}>Health</p>
						<p className={styles.infoValue}>No hosts</p>
					</div>
				) : (
					hosts.map(([host, health]) => {
						const stale = health.LastSeen > STALE_AFTER_S;
						return (
							<div key={host} className={styles.infoBox} data-stale={stale}>
								<p className={styles.infoLabel}>
									{host}
									{stale && ` · lost ${fmt(health.LastSeen)}s ago`}
								</p>
								<p className={styles.hostStats}>
									<span>CPU {fmt(health.CPU)}%</span>
									<span>Mem {fmt(health.Memory)}%</span>
									<span>{fmt(health.Temperature, 1)}°C</span>
									<span>{fmt(health.Ping * 1000)}ms</span>
								</p>
							</div>
						);
					})
				)}
			</div>

			<EStop />
		</header>
	);
}

export default Banner;
