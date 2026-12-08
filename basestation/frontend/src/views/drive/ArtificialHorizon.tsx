import { useId } from "react";
import styles from "./ArtificialHorizon.module.scss";

type ArtificialHorizonProps = {
  pitch: number; // Degrees: positive = nose up
  roll: number; // Degrees: negative = visual tilt left, positive = visual tilt right
  yaw?: number; // Degrees relative to zero heading: negative = left, positive = right
};

export function ArtificialHorizon({
  pitch,
  roll,
  yaw,
}: ArtificialHorizonProps) {
  const clipId = useId();

  // SVG units per degree. Increase for more visible pitch movement.
  const pitchScale = 2;
  const pitchOffset = pitch * pitchScale;

  const pitchMarks = [-30, -20, -10, 10, 20, 30];

  return (
    <svg
      viewBox="-100 -100 200 200"
      width="200"
      height="200"
      className={styles.horizon}
      role="img"
      aria-label={`Attitude: pitch ${pitch} degrees, roll ${roll} degrees, heading ${yaw === undefined ? 'unavailable' : `${yaw} degrees`}`}
    >
      <defs>
        <clipPath id={clipId}>
          <circle r="90" />
        </clipPath>
      </defs>

      {/* Outer instrument housing */}
      <circle r="98" className={styles.horizon__housing} />

      {/* Circular window stays stationary */}
      <g clipPath={`url(#${clipId})`}>
        {/* Negative SVG rotation tilts left (counterclockwise). */}
        <g transform={`rotate(${roll})`}>
          {/* Pitch moves along the rotated vertical axis */}
          <g transform={`translate(0 ${pitchOffset})`}>
            {/* Oversized backgrounds prevent gaps during movement */}
            <rect
              x="-500"
              y="-500"
              width="1000"
              height="500"
              className={styles.horizon__sky}
            />
            <rect
              x="-500"
              y="0"
              width="1000"
              height="500"
              className={styles.horizon__ground}
            />

            {/* Horizon line */}
            <line
              x1="-500"
              y1="0"
              x2="500"
              y2="0"
              className={styles.horizon__line}
            />

            {/* Pitch ladder */}
            {pitchMarks.map((angle) => {
              const y = -angle * pitchScale;
              const halfWidth = Math.abs(angle) === 10 ? 30 : 23;

              return (
                <g
                  key={angle}
                  className={Math.abs(angle) >= 20 ? styles.horizon__pitchWarning : undefined}
                >
                  <line
                    x1={-halfWidth}
                    y1={y}
                    x2={halfWidth}
                    y2={y}
                    className={styles.horizon__line}
                  />

                  <text
                    x={-halfWidth - 10}
                    y={y}
                    textAnchor="end"
                    className={styles.horizon__label}
                  >
                    {Math.abs(angle)}
                  </text>

                  <text
                    x={halfWidth + 10}
                    y={y}
                    className={styles.horizon__label}
                  >
                    {Math.abs(angle)}
                  </text>
                </g>
              );
            })}
          </g>
        </g>
      </g>

      {/* Fixed upper reference ticks */}
      {[-60, -30, 0, 30, 60].map((angle) => (
        <line
          key={angle}
          x1="0"
          y1="-82"
          x2="0"
          y2="-75"
          transform={`rotate(${angle})`}
          className={styles.horizon__line}
        />
      ))}

      {/* Heading is independent of pitch and roll. SVG rotation moves
          negative yaw left and positive yaw right from the top reference. */}
      {yaw !== undefined && (
        <path
          d="M 0 -88 L -6 -76 L 6 -76 Z"
          transform={`rotate(${yaw})`}
          className={styles.horizon__pointer}
        />
      )}

      {/* Fixed rover reference marker */}
      <path
        d="M -40 0 H -22 V 17 M 40 0 H 22 V 17 M -5 0 H 5"
        className={styles.horizon__marker}
      />
    </svg>
  );
}
