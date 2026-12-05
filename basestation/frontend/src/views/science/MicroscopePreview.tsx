import Cameras from "../../components/cameras/Cameras";
import styles from "./MicroscopePreview.module.scss";

export default function MicroscopePreview() {
  return (
    <div className={styles.panel}>
      <Cameras cameras={["microscope"]} />
      <div className={styles.toolbar}>
        <label className={styles.filter}>
          Filter
          <input type="checkbox" role="switch" />
        </label>
        <button type="button">Process sample</button>
        <div className={styles.result}>Ilmenite <output>— %</output></div>
      </div>
      <section className={styles.sample} aria-label="Processed sample">
        <header>
          <h3>Processed sample</h3>
          <button type="button" disabled aria-label="Rotate processed sample">↻</button>
        </header>
        <div className={styles.frame}>Awaiting sample</div>
      </section>
    </div>
  );
}
