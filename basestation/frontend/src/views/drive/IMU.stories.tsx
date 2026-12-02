import { useEffect, useState } from "react";
import type { Meta, StoryObj } from "@storybook/react-vite";
import IMU from "./IMU";

type HorizonArgs = {
  roll: number;
  pitch: number;
  yaw: number;
};

const meta = {
  title: "Drive/Horizon",
  args: {
    roll: 0,
    pitch: 0,
    yaw: 0,
  },
  argTypes: {
    roll: {
      description:
        "Degrees: negative tilts the horizon left; positive tilts it right.",
      control: { type: "range", min: -180, max: 180, step: 0.1 },
    },
    pitch: { control: { type: "range", min: -90, max: 90, step: 0.1 } },
    yaw: {
      description:
        "Heading in degrees relative to zero: negative moves the arrow left; positive moves it right, independently of pitch and roll.",
      control: { type: "range", min: -180, max: 180, step: 0.1 },
    },
  },
  parameters: {
    layout: "centered",
  },
  decorators: [
    (Story) => (
      <div style={{ width: 400 }}>
        <Story />
      </div>
    ),
  ],
  render: (args) => <IMU imu={{ ...args, speed: 0 }} />,
} satisfies Meta<HorizonArgs>;

export default meta;
type Story = StoryObj<typeof meta>;

export const Interactive: Story = {};

export const HeadingLeft: Story = {
  args: { yaw: -90 },
};

export const HeadingRight: Story = {
  args: { yaw: 90 },
};

export const HeadingWithTilt: Story = {
  args: { yaw: -45, pitch: 20, roll: 30 },
};

export const NoData: Story = {
  render: () => <IMU />,
  parameters: { controls: { disable: true } },
};

function AnimatedIMU() {
  const [t, setT] = useState(0);
  useEffect(() => {
    const start = performance.now();
    const id = setInterval(() => setT((performance.now() - start) / 1000), 30);
    return () => clearInterval(id);
  }, []);
  return (
    <IMU
      imu={{
        roll: 70 * Math.sin(t),
        pitch: 80 * Math.sin(t * 0.7),
        yaw: 180 * Math.sin(t),
        speed: 0,
      }}
    />
  );
}

export const Animated: Story = {
  render: () => <AnimatedIMU />,
  parameters: { controls: { disable: true } },
};
