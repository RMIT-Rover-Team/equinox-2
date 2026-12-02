import excavatorImage from '../../assets/Excavator_Old.png';
import { type ReceiveExcavatorStatus } from '../../socket/data/excavator';
import styles from './ExcavatorView.module.scss';

type ExcavatorViewProps = {
	excavator?: ReceiveExcavatorStatus;
};

function formatValue(value: number | undefined) {
	if (value === undefined) return '—';
	return value.toFixed(1);
}

function ExcavatorView({ excavator }: ExcavatorViewProps) {
	const hasData = excavator !== undefined;
	const payloadLost = hasData && !excavator.PayloadWorking;

	const positions = [
		{ label: 'Frame', value: excavator?.FramePosition },
		{ label: 'Bucket', value: excavator?.BucketPosition },
		{ label: 'Teeth', value: excavator?.TeethPosition },
	];

	return (
		<div className={styles.excavator}>
			<ul className={styles.excavator__status}>
				<li>
					<span>Magnet</span>
					{hasData ? (excavator.Magnet ? 'On' : 'Off') : '—'}
				</li>
				<li
					className={
						payloadLost ? styles['excavator__status--alarm'] : undefined
					}
				>
					<span>Payload</span>
					{hasData ? (payloadLost ? 'LOST' : 'OK') : '—'}
				</li>
			</ul>
			<div className={styles.excavator__positions}>
				{positions.map(({ label, value }) => (
					<div
						key={label}
						className={styles.excavator__metric}
					>
						<span>{label}</span>
						<p>{formatValue(value)}</p>
					</div>
				))}
			</div>
			<div className={styles.excavator__stage}>
				<img
					className={styles.excavator__image}
					src={excavatorImage}
					alt="Excavator"
				/>
			</div>
		</div>
	);
}

export default ExcavatorView;
