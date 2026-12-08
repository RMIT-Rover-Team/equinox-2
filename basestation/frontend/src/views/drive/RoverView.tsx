import roverTopView from '../../assets/Full_Rover_Top_View_.png';
import { type ReceiveDriveStatus } from '../../socket/data/drive';
import styles from './RoverView.module.scss';

type RoverViewProps = {
	drive?: ReceiveDriveStatus;
};

type SideProps = {
	label: string;
	speed?: number;
	position?: number;
	className: string;
};

function formatValue(value: number | undefined) {
	if (value === undefined) return '—';
	return value.toFixed(1);
}

function Side({ label, speed, position, className }: SideProps) {
	return (
		<div className={`${styles.rover__side} ${className}`}>
			<h3>{label}</h3>
			<div className={styles.rover__metric}>
				<span>Speed</span>
				<p>{formatValue(speed)}</p>
			</div>
			<div className={styles.rover__metric}>
				<span>Distance</span>
				<p>{formatValue(position)}</p>
			</div>
		</div>
	);
}

// Speeds smaller than this count as stopped
const MOVING_THRESHOLD = 0.1;

function isMoving(speed: number | undefined) {
	return speed !== undefined && Math.abs(speed) > MOVING_THRESHOLD;
}

type ArrowProps = {
	side: 'left' | 'right';
	speed?: number;
};

// Points forward, or backward when that side is reversing; green while moving
function Arrow({ side, speed }: ArrowProps) {
	const reversing = (speed ?? 0) < 0;
	const moving = isMoving(speed);
	const className = [
		styles.rover__arrow,
		styles[`rover__arrow--${side}`],
		reversing ? styles['rover__arrow--reverse'] : '',
		moving ? styles['rover__arrow--moving'] : '',
	].join(' ');
	const label = `${side === 'left' ? 'Left' : 'Right'} side ${
		moving ? (reversing ? 'reversing' : 'moving forward') : 'stopped'
	}`;

	return (
		<span
			className={className}
			role="img"
			aria-label={label}
		/>
	);
}

function RoverView({ drive }: RoverViewProps) {
	const hasData = drive !== undefined;

	return (
		<div className={styles.rover}>
			<ul className={styles.rover__status}>
				<li>
					<span>Drive</span>
					{hasData ? (drive.Enabled ? 'Enabled' : 'Disabled') : '—'}
				</li>
				<li>
					<span>Mode</span>
					{hasData ? (drive.DriveMode === 2 ? 'Locked' : 'Unlocked') : '—'}
				</li>
				<li
					className={drive?.Slip ? styles['rover__status--alarm'] : undefined}
				>
					<span>Slip</span>
					{hasData ? (drive.Slip ? 'ALARM' : 'OK') : '—'}
				</li>
			</ul>
			<div className={styles.rover__stage}>
				<div className={styles.rover__frame}>
					<img
						className={styles.rover__image}
						src={roverTopView}
						alt="Top-down view of the rover"
					/>
					<Side
						label="Left"
						speed={drive?.LeftSpeed}
						position={drive?.LeftPosition}
						className={styles['rover__side--left']}
					/>
					<Arrow
						side="left"
						speed={drive?.LeftSpeed}
					/>
					<Side
						label="Right"
						speed={drive?.RightSpeed}
						position={drive?.RightPosition}
						className={styles['rover__side--right']}
					/>
					<Arrow
						side="right"
						speed={drive?.RightSpeed}
					/>
				</div>
			</div>
		</div>
	);
}

export default RoverView;
