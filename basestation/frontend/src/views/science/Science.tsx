import styles from "./Science.module.scss";
import Cameras from "../../components/cameras/Cameras";
import { InstrumentGauge } from "./InstrumentGuage";
import { useState } from "react";
import HoldBtn from "../../components/customComponents/HoldBtn";

const DRILL_TRAVEL_MM = 500;
const steps = [1, 10, 100, -1, -10, -100];

function Science() {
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
    <div className={styles.science__container}>
      <section className={styles.science__previewSection}>
        <Cameras cameras={["microscope"]} />
      </section>
      <section className={styles.science__controlSection}>
        <h2 className={styles.controlSection__heading}>Motion Control</h2>
        <section
          className={styles.drill}
          aria-labelledby="drill-heading"
        >
          <header className={styles.drillHeader}>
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
          <div className={styles.drillBody}>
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
      </section>
      <section className={styles.science__resultsSection}></section>
    </div>
  );
}

export default Science;
