interface InstrumentGaugeProps {
  instrument: "drill" | "microscope";
  /** Travel percentage: 0 at the top, 100 at the bottom. null means unknown. */
  position: number | null;
  /** Signed horizontal travel, from -100 (left) to 100 (right). */
  lateralPercent?: number;
  className?: string;
}

const drill = (
  <g
    stroke="#aab0b6"
    strokeWidth="1.7"
    strokeLinejoin="round"
    fill="#30353b"
  >
    <rect
      x="60"
      y="17"
      width="29"
      height="47"
      rx="3"
    />
    <path
      d="M64 22h21v33l-5 5H69l-5-5Z"
      fill="#15191e"
    />
    <path
      d="m69 36 3-3 4 3 5-3-1 7-5 5-5-5Z"
      fill="#737981"
      stroke="none"
    />
    <path
      d="M64 63h21v9H64z M69 72h12v10H69z"
      fill="#777d84"
    />
    <path d="m24 92 24-10h48l25 10v122l-25 10H48l-24-10Z" />
    <path
      d="m28 95 15-7v130l-15-6Z M103 89l14 6v117l-14 6Z"
      fill="#20252a"
      strokeWidth="1"
    />
    <path
      d="M48 83h48v140H48Z"
      fill="#252a30"
    />
    <path
      d="M51 85v135 M93 85v135"
      stroke="#60666c"
    />
    <path
      d="M50 225h44v13q-22 10-44 0Z"
      fill="#62676d"
    />
    <path d="M63 242h18v95q-9 10-18 0Z" />
    <path
      d="M66 244v91"
      stroke="#70767c"
    />
    <path
      d="M63 339q9 9 18 0v8l-3 3v9l-7 16-7-16v-9l-2-3Z"
      fill="#24292f"
    />
    <path
      d="M65 345q7 6 14 0"
      fill="none"
    />
    <circle
      cx="33"
      cy="101"
      r="4"
      fill="#d4d7db"
    />
    <circle
      cx="33"
      cy="101"
      r="1.6"
      fill="#484e56"
      stroke="none"
    />
    <circle
      cx="112"
      cy="101"
      r="4"
      fill="#d4d7db"
    />
    <circle
      cx="112"
      cy="101"
      r="1.6"
      fill="#484e56"
      stroke="none"
    />
    <circle
      cx="33"
      cy="205"
      r="4"
      fill="#d4d7db"
    />
    <circle
      cx="33"
      cy="205"
      r="1.6"
      fill="#484e56"
      stroke="none"
    />
    <circle
      cx="112"
      cy="205"
      r="4"
      fill="#d4d7db"
    />
    <circle
      cx="112"
      cy="205"
      r="1.6"
      fill="#484e56"
      stroke="none"
    />
  </g>
);

const microscope = (
  <g
    stroke="#aab0b6"
    strokeWidth="1.6"
    strokeLinejoin="round"
    fill="#30353b"
  >
    <rect
      x="61"
      y="12"
      width="24"
      height="34"
      rx="2"
    />
    <path
      d="M64 16h18v24H64Z"
      fill="#12161b"
    />
    <path
      d="m66 23 4-1 4 3 5-3-2 7-5 3-5-5Z"
      fill="#81878d"
      stroke="none"
    />
    <path
      d="M63 46h20v7H63z M66 53h14v9H66z"
      fill="#797e84"
    />
    <path
      d="M35 67h76v232H35Z"
      fill="none"
    />
    <path
      d="M39 65h5v234h-5z M103 65h5v234h-5z M46 49h5v249h-5z M95 49h5v249h-5z"
      fill="#73797f"
    />
    <path
      d="M52 58h43v9H52z M56 70h35v7H56z M48 290l25-7 26 7-26 10Z"
      fill="#41474d"
    />
    <path
      d="M32 82h82v15H32z M32 97h82v27H32z"
      fill="#24292e"
    />
    <path
      d="M41 127h64v42H41z M55 129l18 8 18-8v37l-18 18-18-18Z"
      fill="#42474d"
    />
    <circle
      cx="73"
      cy="156"
      r="8"
      fill="#161b21"
    />
    <path d="M54 171q19 30 38 0l-4 17q-15 16-29 0Z M63 195q10 8 20 0v17l-10 16-10-16Z" />
    <path
      d="M69 198v16l4 8 4-8v-16 M73 228v62"
      fill="none"
    />
    <path
      d="M49 299h10v68H49z M88 299h10v68H88z"
      fill="#42484e"
    />
    <path
      d="m60 297 13 4 14-4v69l-14 9-13-9Z"
      fill="#91969c"
    />
    <path
      d="M63 302v61 M83 301v63"
      stroke="#bfc3c7"
      strokeWidth="1"
    />
    <circle
      cx="37"
      cy="102"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="59"
      cy="102"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="85"
      cy="102"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="108"
      cy="102"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="37"
      cy="118"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="59"
      cy="118"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="85"
      cy="118"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="108"
      cy="118"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="47"
      cy="144"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="99"
      cy="144"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="47"
      cy="160"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
    <circle
      cx="99"
      cy="160"
      r="2.4"
      fill="#b2b6ba"
      stroke="#6e747b"
    />
  </g>
);

export function InstrumentGauge({
  instrument,
  position,
  lateralPercent,
  className,
}: InstrumentGaugeProps) {
  const percent =
    position !== null && Number.isFinite(position)
      ? Math.min(100, Math.max(0, position))
      : null;
  const label = instrument === "drill" ? "Drill" : "Microscope stage";
  const showLateral = instrument === "microscope" && lateralPercent !== undefined;
  const reading = percent === null ? "position unknown" : showLateral
    ? `height ${100 - percent}%, horizontal position ${lateralPercent}%`
    : `${percent}% travel`;

  return (
    <svg
      xmlns="http://www.w3.org/2000/svg"
      viewBox={showLateral ? "0 0 200 424" : "0 0 200 400"}
      width="200"
      height={showLateral ? 424 : 400}
      className={className}
      role="img"
      aria-label={`${label}, ${reading}`}
    >
      {instrument === "drill" ? drill : microscope}
      <path
        d="M181 20H165V380H181 M165 35h8 M165 50h8 M165 65h8 M165 80h13 M165 95h8 M165 110h8 M165 125h8 M165 140h13 M165 155h8 M165 170h8 M165 185h8 M165 200h13 M165 215h8 M165 230h8 M165 245h8 M165 260h13 M165 275h8 M165 290h8 M165 305h8 M165 320h13 M165 335h8 M165 350h8 M165 365h8"
        fill="none"
        stroke="#9198a0"
        strokeWidth="2"
        strokeLinecap="round"
      />
      {percent !== null && (
        <g
          data-position-arrow=""
          transform={`translate(0 ${20 + 360 * (percent / 100)})`}
        >
          <path
            d="M143 -10L165 0L143 10Z"
            fill="#f5f7fa"
            stroke="#13171c"
            strokeWidth="1.3"
            strokeLinejoin="round"
          />
        </g>
      )}
      {showLateral && (
        <g>
          <path d="M20 401v10h160v-10 M60 405v6 M100 400v11 M140 405v6"
            fill="none" stroke="#9198a0" strokeWidth="2" />
          <path d="M-7 0H7L0 12Z" fill="#f5f7fa" stroke="#13171c"
            transform={`translate(${100 + 0.8 * lateralPercent} 395)`} />
        </g>
      )}
    </svg>
  );
}
