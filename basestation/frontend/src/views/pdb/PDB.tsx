import { type ChannelGroup, type PDBReceive, type PDBSend } from "../../socket/data/pdb";
import { usePublisher } from "../../socket/usePublisher";
import { useSubscriber } from "../../socket/useSubscriber";

// switch boards have the same voltage. voltage should be global component
// currents are diff
// 2 3 4 5 are wheels 0 1 are payload
// temp is important
// state is important
//
// 2 and 3 buck are payload
// 0 and 1 are core system (pi), toggle = turn off pi
//
type PDBRow = {
  channel: number;
  voltage: number;
  current: number;
  power: number;
  temp: number;
  on: boolean;
};


function toRows(g: ChannelGroup): PDBRow[] {
  return g.Current.map((current, channel) => ({
    channel,
    current,
    voltage: g.Voltage[channel],
    power: g.Power[channel],
    temp: g.Temp[channel],
    on: g.State[channel] === 1,
  }));
}

const zeros = (n: number): ChannelGroup => ({
  Current: Array(n).fill(0), Voltage: Array(n).fill(0), Power: Array(n).fill(0),
  Temp: Array(n).fill(0), State: Array(n).fill(0),
});
const EMPTY_PDB: PDBReceive = { Switch: zeros(6), Buck: zeros(4) };

function PDB() {
  const pdbData = useSubscriber<PDBReceive>("pdbStatus") ?? EMPTY_PDB;
  const pdbSend = usePublisher<PDBSend>("pdbControl");

  const switchRows = toRows(pdbData.Switch);
  const buckRows = toRows(pdbData.Buck);


  function togglePdb(target: "Switch" | "Buck", channel: number) {
    pdbSend({ Target: target, Channel: channel, SetValue: pdbData[target].State ? 0 : 1});
  }

  return (
    <>
      <h3>Switch Board</h3>
      <table>
        <tbody>
          <tr>
            <td>Channel</td>
            <td>Voltage</td>
            <td>Current</td>
            <td>Power</td>
            <td>Temp</td>
            <td>Status</td>

          </tr>
          {switchRows.map((row) => (
            <tr key={row.channel} onClick={() => togglePdb("Buck", row.channel)}>
              <td>{row.channel}</td>
              <td>{row.voltage.toFixed(2)}</td>
              <td>{row.current.toFixed(2)}</td>
              <td>{row.power.toFixed(1)}</td>
              <td>{row.temp.toFixed(1)}</td>
              <td>{row.on ? "On" : "Off"}</td>
            </tr>
          ))}
        </tbody>
      </table>
      <h3>Buck Board</h3>
      <table>
        <tbody>
          <tr>
            <td>Channel</td>
            <td>Voltage</td>
            <td>Current</td>
            <td>Power</td>
            <td>Temp</td>
            <td>Status</td>
          </tr>
            {buckRows.map((row) => (
              <tr key={row.channel} onClick={() => togglePdb("Buck", row.channel)}>
                  <td>{row.channel}</td>
                  <td>{row.voltage.toFixed(2)}</td>
                  <td>{row.current.toFixed(2)}</td>
                  <td>{row.power.toFixed(1)}</td>
                  <td>{row.temp.toFixed(1)}</td>
                  <td>{row.on ? "On" : "Off"}</td>
              </tr>
            ))}
        </tbody>
      </table>
    </>
  );
}
export default PDB;
