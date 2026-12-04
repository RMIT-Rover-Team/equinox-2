import styles from "./Arm.module.scss";

function Arm() {

  return (
    <>
      <h1>Arm w/ Vizer</h1>
      <iframe
        src="http://localhost:8080"
        className={styles.arm__visualizer}
        title="Arm display"
      />
    </>
  )
}

export default Arm
