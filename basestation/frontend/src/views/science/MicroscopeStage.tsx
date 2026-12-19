import { useState } from "react";
import HoldBtn from "../../components/customComponents/HoldBtn";
import styles from "./Science.module.scss";

export default function DetectionStage() {
  const [height, setHeight] = useState(0);
  const [lateral, setLateral] = useState(0);

  return (
    <section className={styles.stage} data-stage="Detection">
      <header className={styles.stageHeader}>
        <h3>Detection</h3>
      </header>
      <div className={styles.stageBody}>
        <div className={styles.controls}>
          <div className={styles.readout}>
            <span>Height</span>
            <strong>{height}<small>%</small></strong>
          </div>
          <div className={styles.readout}>
            <span>Left / right</span>
            <strong>{lateral}<small>%</small></strong>
          </div>
          <fieldset className={`${styles.steps} ${styles.axisSteps}`}>
            <legend>Adjust height</legend>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => setHeight(h => Math.min(100, h + 1))}>Up</HoldBtn>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => setHeight(h => Math.max(0, h - 1))}>Down</HoldBtn>
          </fieldset>
          <fieldset className={`${styles.steps} ${styles.axisSteps}`}>
            <legend>Move horizontally</legend>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => setLateral(x => Math.max(-100, x - 1))}>Left</HoldBtn>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => setLateral(x => Math.min(100, x + 1))}>Right</HoldBtn>
          </fieldset>
        </div>
      </div>
    </section>
  );
}
