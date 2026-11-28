import type { Meta, StoryObj } from '@storybook/react-vite';
import type { ReceiveIMU } from '../../socket/data/imu';
import IMU from "./IMU"

const meta = {
  title: 'Drive/IMU',
  tags: ['autodocs'],
  argTypes: {
     roll: { control: { type: 'range', min: -180, max: 180, step: 1 } },
     pitch: { control: { type: 'range', min: -90, max: 90, step: 1 } },
     yaw: { control: { type: 'range', min: -180, max: 180, step: 1 } },
   },
   render: (args) => <IMU imu={args} />,
} satisfies Meta<ReceiveIMU>

export default meta;
type Story = StoryObj<typeof meta>;

export const Playground: Story = {
  args: { roll: 0, pitch: 0, yaw: 0, speed: 0 },
};
