type ErrorBody = { code?: string; message?: string };

export class ApiError extends Error {
  readonly status: number;
  readonly code: string;

  constructor(status: number, code: string, message: string) {
    super(message);
    this.name = "ApiError";
    this.status = status;
    this.code = code;
  }

  static async fromResponse(res: Response): Promise<ApiError> {
    const body = (await res.json().catch(() => null)) as ErrorBody | null;
    return new ApiError(
      res.status,
      body?.code ?? "UNKNOWN",
      body?.message ?? `HTTP ${res.status}`
    );
  }
}
