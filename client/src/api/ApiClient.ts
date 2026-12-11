export class ApiClient {
  readonly #baseUrl: string;

  constructor(baseUrl: string) {
    this.#baseUrl = baseUrl.replace(/\/$/, "");
  }

  async get<T>(path: string, signal?: AbortSignal): Promise<T> {
    const response = await fetch(`${this.#baseUrl}${path}`, { signal });
    if (!response.ok) {
      throw new Error(`Запрос ${path} завершился с кодом ${response.status}`);
    }
    return (await response.json()) as T;
  }
}

export const api = new ApiClient("/");
