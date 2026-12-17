import { Suspense } from "react";

import styles from "./Science.module.scss";
import MicroscopeStage from "./MicroscopeStage";
import { InstrumentGauge } from "./InstrumentGuage";
import { useState } from "react";
import HoldBtn from "../../components/customComponents/HoldBtn";
import { useSubscriber } from "../../socket/useSubscriber";
import { usePublisher } from "../../socket/usePublisher";
import type { SendScienceStatus, ReceiveScienceStatus } from "../../socket/data/science";
import { Canvas } from "@react-three/fiber";
import { OrbitControls } from "@react-three/drei";
import ScienceModel from "./ScienceModel";

const EXTRACTION_TRAVEL_MM = 10000;
const steps = [1, 10, 100, -1, -10, -100];
const panelNames = ["Drill", "Microscope", "Temperature"]

function Science() {
  const temperatureC = useSubscriber<ReceiveScienceStatus>("scienceStatus")?.temperatureC;
  const [panel, setPanel] = useState("Drill");
  const [heater, setHeater] = useState(false);
  const [heightMm, setHeightMm] = useState(0);
  const [speedPercent, setSpeedPercent] = useState(0);
  const [speedDraft, setSpeedDraft] = useState<string | null>(null);

  function commitSpeed() {
    if (speedDraft != null && speedDraft.trim() !== "") {
      const value = Number(speedDraft);
      if (Number.isFinite(value)) {
        const clamped = Math.min(100, Math.max(-100, value));
        setSpeedPercent(clamped);
        sendScience({ Action: "ExtractionRPM", Value: clamped });
      }
    }
    setSpeedDraft(null);
  }

  function adjust(step: number) {
    const next = Math.min(EXTRACTION_TRAVEL_MM, Math.max(0, heightMm + step));
    if (next === heightMm) return;
    setHeightMm(next);
    // Send the move actually made, so the rover and the readout agree at the limits.
    sendScience({ Action: "ExtractionHeight", Value: next - heightMm });
  }


  return (
    <div className={styles.science__container} data-panel={panel}>
      <div className={styles.panelPicker} role="group" aria-label="Science panel">
        {panelNames.map(name => (
          <button key={name} type="button" className={styles.modeButton}
            data-activate={panel === name} onClick={() => setPanel(name)}>
            {name}
          </button>
        ))}
      </div>
      <section className={styles.science__controlSection}>
        <section
          className={styles.stage}
          data-stage="Extraction"
        >
          <header className={styles.stageHeader}>
            <h3>Drill Stage</h3>
            <div
              className={styles.modeButtons}
              aria-label="Drill control mode"
            >
            </div>
          </header>
          <div className={styles.stageBody}>
            <div className={styles.controls}>
              <div className={styles.readout}>
                <span>Height</span>
                <strong>
                  {heightMm} <small>mm</small>
                </strong>
              </div>
              <label className={styles.readout}>
                <span>Speed</span>
                <span className={styles.speedField}>
                  <input
                    type="number"
                    min={-100}
                    max={100}
                    step="any"
                    inputMode="decimal"
                    value={speedDraft ?? speedPercent}
                    onChange={(event) =>
                      setSpeedDraft(event.currentTarget.value)
                    }
                    onBlur={commitSpeed}
                    onKeyDown={(event) => {
                      if (event.key === "Enter") event.currentTarget.blur();
                    }}
                  />
                  <small>%</small>
                </span>
              </label>
              <fieldset className={styles.steps}>
                <legend>Adjust height (mm)</legend>
                {steps.map((step) => (
                  <HoldBtn
                    key={step}
                    className={styles.controlSection__instrumentBtn}
                    onClick={() => adjust(step)}
                  >
                    {step > 0 ? "+" : ""}
                    {step}
                  </HoldBtn>
                ))}
              </fieldset>
            </div>
          </div>
        </section>
        <DetectionStage />
      </section>
      <section className={styles.science__resultsSection} aria-labelledby="temperature-heading">
        <h2 className={styles.controlSection__heading}>
          Temperature Control
        </h2>
        <div className={styles.temperaturePanel}>
          <label className={styles.padToggle}>
            <input
              type="checkbox"
              role="switch"
              checked={heater}
              onChange={(event) => setHeater(event.currentTarget.checked)}
            />
            Heat pad
            <span aria-hidden="true">{heater ? "On" : "Off"}</span>
          </label>
          <div className={styles.readout}>
            <span>Temperature</span>
            <strong>
              {typeof temperatureC === "number" && Number.isFinite(temperatureC)
                ? temperatureC.toFixed(1)
                : "-"} <small>°C</small>
            </strong>
          </div>
        </div>
        <div>
          <span>{heaterOn}</span>
          <span>{drillRPM}</span>
        </div>
      </section>
      {/*<section className={styles.science__previewSection}>
        <DetectionPreview />
      </section>*/}
      <section>
        <Canvas camera={{ position: [50, 50, 50], fov: 45, zoom: 3 }}>
          <pointLight position={[50, 50, 50]} color={0xff0000} intensity={1} distance={100} decay={0} />
          <Suspense fallback={null}>
            <ScienceModel drillOffset={0} microscopeOffset={0} microscopeSwivel={0} />
          </Suspense>
          <OrbitControls />
        </Canvas>
      </section>
    </div>
  );
}

export default Science;
