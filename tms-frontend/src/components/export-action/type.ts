export type ExportResponse =
  | Blob
  | {
      blob: Blob
      filename?: string
    }

export type ExportFunction = (params?: Record<string, any>) => Promise<ExportResponse>
