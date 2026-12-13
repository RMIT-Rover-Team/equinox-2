import styles from "./Science.module.scss";
import DetectionStage from "./DetectionStage";
import { useState } from "react";
import HoldBtn from "../../components/customComponents/HoldBtn";
import { useSubscriber } from "../../socket/useSubscriber";
import type { ReceiveScienceStatus } from "../../socket/data/science";

const EXTRACTION_TRAVEL_MM = 10000;
const steps = [1, 10, 100, -1, -10, -100];
const panelNames = ["Preview", "Extraction", "Detection", "Temperature"];
function Science() {
  const temperatureC = useSubscriber<ReceiveScienceStatus>("scienceStatus")?.temperatureC;
  const [panel, setPanel] = useState("Extraction");
  const [heatPadOn, setHeatPadOn] = useState(false);
  const [heightMm, setHeightMm] = useState(0);
  const [speedPercent, setSpeedPercent] = useState(0);
  const [speedDraft, setSpeedDraft] = useState<string | null>(null);

  function adjust(step: number) {
    const setValue = setHeightMm;
    const limit = EXTRACTION_TRAVEL_MM;
    setValue((current) => Math.min(limit, Math.max(0, current + step)));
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
          aria-labelledby="extraction-heading"
        >
          <header className={styles.stageHeader}>
            <h3>Extraction</h3>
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
                    aria-label="Extraction speed (%)"
                    type="number"
                    min={0}
                    max={100}
                    step="any"
                    inputMode="decimal"
                    value={speedDraft ?? speedPercent}
                    onChange={(event) =>
                      setSpeedDraft(event.currentTarget.value)
                    }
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
      <section className={styles.science__resultsSection}>
        <div className={styles.temperaturePanel}>
          <label className={styles.padToggle}>
            <input
              type="checkbox"
              role="switch"
              checked={heatPadOn}
              onChange={(event) => setHeatPadOn(event.currentTarget.checked)}
            />
            Heater
            <span aria-hidden="true">{heatPadOn ? "On" : "Off"}</span>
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
      </section>
      {/*<section className={styles.science__previewSection}>
        <DetectionPreview />
      </section>*/}
    </div>
  );
}

export default Science;
