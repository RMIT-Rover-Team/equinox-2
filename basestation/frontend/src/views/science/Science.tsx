import styles from "./Science.module.scss";

function Science() {
  return (
    <>
      <div className={styles.science__container}>
        <section className={styles.science__previewSection}></section>
        <section className={styles.science__controlSection}></section>
        <section className={styles.science__resultsSection}></section>
      </div>
    </>
  );
}

export default Science;
