import styles from "./Science.module.scss";
import MicroscopeStage from "./MicroscopeStage";
import MicroscopePreview from "./MicroscopePreview";
import { InstrumentGauge } from "./InstrumentGuage";
import { useState } from "react";
import HoldBtn from "../../components/customComponents/HoldBtn";
import { useSubscriber } from "../../socket/useSubscriber";
import type { ReceiveScienceStatus } from "../../socket/data/science";

const DRILL_TRAVEL_MM = 500;
const steps = [1, 10, 100, -1, -10, -100];

function Science() {
  const temperatureC = useSubscriber<ReceiveScienceStatus>("scienceStatus")?.temperatureC;
  const [panel, setPanel] = useState("Drill");
  const [heatPadOn, setHeatPadOn] = useState(false);
  const [heightMm, setHeightMm] = useState(0);
  const [speedPercent, setSpeedPercent] = useState(0);
  const [mode, setMode] = useState<"height" | "speed">("height");
  const [speedDraft, setSpeedDraft] = useState<string | null>(null);
  const editingHeight = mode === "height";

  function adjust(step: number) {
    const setValue = editingHeight ? setHeightMm : setSpeedPercent;
    const limit = editingHeight ? DRILL_TRAVEL_MM : 1000;
    setValue((current) => Math.min(limit, Math.max(0, current + step)));
  }

  function commitSpeed() {
    if (speedDraft != null && speedDraft.trim() !== "") {
      const value = Number(speedDraft);
      if (Number.isFinite(value))
        setSpeedPercent(Math.min(100, Math.max(0, value)));
    }
    setSpeedDraft(null);
  }

  return (
    <div className={styles.science__container} data-panel={panel}>
      <div className={styles.panelPicker} role="group" aria-label="Science panel">
        {["Preview", "Drill", "Microscope", "Temperature"].map(name => (
          <button key={name} type="button" className={styles.modeButton}
            aria-pressed={panel === name} onClick={() => setPanel(name)}>
            {name}
          </button>
        ))}
      </div>
      <section className={styles.science__previewSection}>
        <MicroscopePreview />
      </section>
      <section className={styles.science__controlSection}>
        <h2 className={styles.controlSection__heading}>Motion Control</h2>
        <section
          className={styles.stage}
          data-stage="Drill"
          aria-labelledby="drill-heading"
        >
          <header className={styles.stageHeader}>
            <h3 id="drill-heading">Drill Stage</h3>
            <div
              className={styles.modeButtons}
              aria-label="Drill control mode"
            >
              {(["height", "speed"] as const).map((option) => (
                <button
                  key={option}
                  type="button"
                  className={styles.modeButton}
                  aria-pressed={mode === option}
                  onClick={() => setMode(option)}
                >
                  {option === "height" ? "Control Height" : "Control Speed"}
                </button>
              ))}
            </div>
          </header>
          <div className={styles.stageBody}>
            <InstrumentGauge
              instrument="drill"
              className={styles.controlSection__instrumentGauge}
              position={(heightMm / DRILL_TRAVEL_MM) * 100}
            />
            <div className={styles.controls}>
              <div className={styles.readout}>
                <span>Current Height</span>
                <strong>
                  {heightMm} <small>mm</small>
                </strong>
              </div>
              <label className={styles.readout}>
                <span>Current Speed</span>
                <span className={styles.speedField}>
                  <input
                    aria-label="Drill speed (%)"
                    type="number"
                    min={0}
                    max={100}
                    step="any"
                    inputMode="decimal"
                    value={speedDraft ?? speedPercent}
                    onFocus={(event) => {
                      setMode("speed");
                      event.currentTarget.select();
                    }}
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
                <legend>
                  {editingHeight ? "Adjust height (mm)" : "Adjust speed (%)"}
                </legend>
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
        <MicroscopeStage />
      </section>
      <section className={styles.science__resultsSection} aria-labelledby="temperature-heading">
        <h2 id="temperature-heading" className={styles.controlSection__heading}>
          Temperature Control
        </h2>
        <div className={styles.temperaturePanel}>
          <label className={styles.padToggle}>
            <input
              type="checkbox"
              role="switch"
              checked={heatPadOn}
              onChange={(event) => setHeatPadOn(event.currentTarget.checked)}
            />
            Heat pad
            <span aria-hidden="true">{heatPadOn ? "On" : "Off"}</span>
          </label>
          <div className={styles.readout}>
            <span>Current Temperature</span>
            <strong>
              {typeof temperatureC === "number" && Number.isFinite(temperatureC)
                ? temperatureC.toFixed(1)
                : "—"} <small>°C</small>
            </strong>
          </div>
        </div>
      </section>
    </div>
  );
}

export default Science;
