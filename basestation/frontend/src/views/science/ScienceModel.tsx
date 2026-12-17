import { useMemo, useRef } from 'react'
import { Center, useGLTF } from '@react-three/drei'
import { useFrame } from '@react-three/fiber'
import * as THREE from 'three'

const MODEL_URL = '/models/SciencePayload.glb'

// Object names from the Blender export. three.js turns spaces into
// underscores and drops dots, so "Detection Swivel" becomes "Detection_Swivel".
const PARTS = {
  drill: 'Drill',
  gantry: 'Detetion_Gantry_', // "Detetion Gantry " in Blender (typo and trailing space)
  swivel: 'Detection_Swivel',
} as const

// How quickly parts catch up to their target (higher is snappier).
// Unlike a fixed lerp factor, damp gives the same speed at any frame rate.
const SMOOTHING = 6

const UP = new THREE.Vector3(0, 1, 0)
const turn = new THREE.Quaternion()

interface ScienceModelProps {
  drillOffset?: number;
  microscopeOffset?: number;
  microscopeSwivel?: number;
}

function ScienceModel({ drillOffset = 0, microscopeOffset = 0, microscopeSwivel = 0 }: ScienceModelProps) {
  const { scene, nodes } = useGLTF(MODEL_URL)

  // Each part's pose as exported, so offsets apply on top of the model
  // instead of hardcoding its positions here.
  const rest = useMemo(() => {
    const missing = Object.values(PARTS).filter((name) => !nodes[name])
    if (missing.length) console.warn(`${MODEL_URL} has no ${missing.join(', ')}`)
    return {
      drillY: nodes[PARTS.drill]?.position.y ?? 0,
      gantryY: nodes[PARTS.gantry]?.position.y ?? 0,
      swivel: nodes[PARTS.swivel]?.quaternion.clone() ?? new THREE.Quaternion(),
    }
  }, [nodes])
  const swivelAngle = useRef(0)

  useFrame((_, delta) => {
    const drill = nodes[PARTS.drill]
    if (drill) {
      drill.position.y = THREE.MathUtils.damp(drill.position.y, rest.drillY - drillOffset, SMOOTHING, delta)
    }

    const gantry = nodes[PARTS.gantry]
    if (gantry) {
      gantry.position.y = THREE.MathUtils.damp(gantry.position.y, rest.gantryY - microscopeOffset, SMOOTHING, delta)
    }

    const swivel = nodes[PARTS.swivel]
    if (swivel) {
      // Turn about the gantry's vertical axis, on top of the exported rotation.
      swivelAngle.current = THREE.MathUtils.damp(swivelAngle.current, microscopeSwivel, SMOOTHING, delta)
      swivel.quaternion.copy(rest.swivel).premultiply(turn.setFromAxisAngle(UP, swivelAngle.current))
    }
  })

  return (
    <Center>
      <primitive object={scene} />
    </Center>
  )
}

useGLTF.preload(MODEL_URL)

export default ScienceModel
