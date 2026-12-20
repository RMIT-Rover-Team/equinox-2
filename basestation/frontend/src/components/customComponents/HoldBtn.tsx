import { useEffect, useRef, type ReactNode } from "react";

type HoldBtnProps = {
  className?: string;
  onClick: () => void;
  children: ReactNode;
};

export default function HoldBtn({ onClick, children, className }: HoldBtnProps) {
  const timer = useRef<number | null>(null);
  const repeated = useRef(false);
  const move = useRef(onClick);

  useEffect(() => {
    move.current = onClick;
  }, [onClick]);

  function stop() {
    if (timer.current !== null) {
      window.clearTimeout(timer.current);
      timer.current = null;
    }
  }

  useEffect(() => {
    window.addEventListener("blur", stop);
    return () => {
      window.removeEventListener("blur", stop);
      stop();
    };
  }, []);

  function repeat() {
    repeated.current = true;
    move.current();
    timer.current = window.setTimeout(repeat, 100);
  }

  return (
    <button
      type="button"
      className={className}
      style={{ touchAction: "none", userSelect: "none" }}
      onPointerDown={(event) => {
        if (!event.isPrimary || event.button !== 0) return;
        stop();
        repeated.current = false;
        event.currentTarget.setPointerCapture(event.pointerId);
        timer.current = window.setTimeout(repeat, 350);
      }}
      onPointerUp={stop}
      onPointerCancel={stop}
      onLostPointerCapture={stop}
      onBlur={stop}
      onClick={(event) => {
        // Keyboard activation or a short tap gets one step.
        // Releasing after a hold adds no extra step.
        if (event.detail === 0 || !repeated.current) move.current();
      }}
    >
      {children}
    </button>
  );
}
