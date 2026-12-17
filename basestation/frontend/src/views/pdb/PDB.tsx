import { useSubscriber } from "../../socket/useSubscriber";

function PDB() {
  const pdbData = useSubscriber("pdbControl");
  return (
    <>
      <table>

      </table>
    </>
  );
}
export default PDB;
