/**
 * 费用表单内部类型（`<script setup>` 里不允许 export 类型，统一放这里）。
 */
export interface OptionSheetItem {
  label: string
  value: string
  /** 第二行说明，例如油卡余额 */
  description?: string
}
