import * as React from "react";

type Props = { children: React.ReactNode };
type State = { hasError: boolean };

export class ErrorBoundary extends React.Component<Props, State> {
  state: State = { hasError: false };

  static getDerivedStateFromError(): State {
    return { hasError: true };
  }

  componentDidCatch(error: Error) {
    console.error("Ошибка рендера:", error);
  }

  render() {
    if (this.state.hasError) {
      return (
        <div className="error">
          <p>Раздел не удалось отобразить.</p>
          <button type="button" onClick={() => location.reload()}>
            Перезагрузить
          </button>
        </div>
      );
    }
    return this.props.children;
  }
}
