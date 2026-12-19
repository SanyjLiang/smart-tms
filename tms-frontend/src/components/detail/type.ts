/** 操作日志记录，供详情页和日志组件共同使用。 */
export interface OperationLogRecord {
  /** 操作时间，统一使用北京时间 YYYY-MM-DD HH:mm:ss 格式。 */
  operationtime: string
  operationperson: string
  operation: string
  remark: string
}

export interface WaybillAddress {
  /** 可直接展示的完整地址。 */
  formattedAddress: string | null
  /** 高德 GCJ-02 坐标，缺失时填 null。 */
  longitude: number | null
  latitude: number | null
}

export interface WaybillVoucher {
  submitter: string
  /** 北京时间，格式 YYYY-MM-DD HH:mm:ss。 */
  submittedAt: string
  images: ReadonlyArray<{ name: string; url: string }>
}
