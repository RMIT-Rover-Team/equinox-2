import { useState } from "react";
import { type ArmMode, type SendArm, type ReceiveArm } from "../../socket/data/arm";
import { useSubscriber } from "../../socket/useSubscriber";
import { usePublisher } from "../../socket/usePublisher";
import styles from "./Arm.module.scss";


function Arm() {
 	const receiveArm = useSubscriber<ReceiveArm>('ReceiveArm');
  const sendArm = usePublisher<SendArm>('SendArm');

  return (
    <>
      <h1>Arm w/ Vizer</h1>
      <h3></h3>
      <button onClick={() => sendArm({ ToggleMode: receiveArm?.Mode === 'IK' ? 'Manual' : 'IK' })}>Swap Mode</button>
      <iframe
        src="http://localhost:8080"
        className={styles.arm__viserlizer}
        title="Arm display"
      />
    </>
  )
}

export default Arm
