export interface ImportError {
  row: number
  reason: string
  raw?: Record<string, any>
}

export interface ImportResult {
  success: boolean
  message: string
  errors?: ImportError[]
}
