import { useState } from "react";
import { type ArmMode, type SendArm, type ReceiveArm } from "../../socket/data/arm";
import { useTopic } from "../../socket/useTopic";
import styles from "./Arm.module.scss";


function Arm() {
 	const receiveArm = useTopic<ReceiveArm>('ReceiveArm');

  const toggleMode = (currentMode: ArmMode) => {

  };

  return (
    <>
      <h1>Arm w/ Vizer</h1>
      <h3></h3>
      <button onClick={toggleMode}></button>
      <iframe
        src="http://localhost:8080"
        className={styles.arm__viserlizer}
        title="Arm display"
      />
    </>
  )
}

export default Arm
