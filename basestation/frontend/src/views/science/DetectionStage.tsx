import { useState } from "react";
import HoldBtn from "../../components/customComponents/HoldBtn";
import styles from "./Science.module.scss";
import { usePublisher } from "../../socket/usePublisher";
import type { SendScienceStatus } from "../../socket/data/science";

export default function DetectionStage() {
  const [height, setHeight] = useState(0);
  const [lateral, setLateral] = useState(0);
  const sendScience = usePublisher<SendScienceStatus>("scienceControl");

  function moveHeight(step: number) {
    const next = Math.min(100, Math.max(0, height + step));
    if (next === height) return;
    setHeight(next);
    sendScience({ Action: "DetectionHeight", Value: next - height });
  }

  function moveLateral(step: number) {
    const next = Math.min(100, Math.max(-100, lateral + step));
    if (next === lateral) return;
    setLateral(next);
    sendScience({ Action: "DetectionLateral", Value: next - lateral });
  }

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
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => moveHeight(1)}>Up</HoldBtn>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => moveHeight(-1)}>Down</HoldBtn>
          </fieldset>
          <fieldset className={`${styles.steps} ${styles.axisSteps}`}>
            <legend>Move horizontally</legend>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => moveLateral(-1)}>Left</HoldBtn>
            <HoldBtn className={styles.controlSection__instrumentBtn} onClick={() => moveLateral(1)}>Right</HoldBtn>
          </fieldset>
        </div>
      </div>
    </section>
  );
}
