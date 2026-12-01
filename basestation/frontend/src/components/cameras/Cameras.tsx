import { useState } from 'react';
import { useTracks, VideoTrack } from '@livekit/components-react';
import { Track } from 'livekit-client';

import styles from './Cameras.module.scss';

type CamerasProps = {
	cameras: string[];
};

function Cameras({ cameras }: CamerasProps) {
	// Sorted so each <video> keeps its place in the page; moving it would pause the stream
	const tracks = useTracks([Track.Source.Camera, Track.Source.Unknown]).filter(
		(track) => track.publication.kind === Track.Kind.Video,
	);

	// order[0] is the large panel, order[1..3] are the small ones
	const [order, setOrder] = useState(cameras);

	function makeMain(slot: number) {
		const next = [...order];
		[next[0], next[slot]] = [next[slot], next[0]];
		setOrder(next);
	}

	return (
		<div className={styles.grid}>
			{/* Rendered in the prop's order so each <video> keeps its place in the page */}
			{cameras.map((name) => {
				const track = tracks.find((t) => t.participant.identity === name);
				const slot = order.indexOf(name);

				return (
					<button
						key={name}
						className={styles.feed}
						style={
							slot === 0
								? { gridRow: 1, gridColumn: '1 / -1' }
								: { gridRow: 2, gridColumn: slot }
						}
						disabled={slot === 0}
						onClick={() => makeMain(slot)}
					>
						{track && <VideoTrack trackRef={track} />}
						<span className={styles.label}>
							{track ? name : `${name} (no signal)`}
						</span>
					</button>
				);
			})}
		</div>
	);
}

export default Cameras;
