import type { CarCostCategory, CarCostForm, CostType, ExpenseScene, ExpenseSceneMeta, FileVO } from '@/api/business/types'
import { computed, reactive, ref } from 'vue'
import { EXPENSE_SCENES } from '@/api/business/dict'
import { fetchCarCostCategories, submitCarCost } from '@/api/business/expense'
import { COST_TYPE, PAY_MODE } from '@/api/business/types'

/**
 * 费用上报 / 费用申请表单（对齐参考项目 AddCarCostPayModel 与两个 ReceiveModal）。
 *
 * 字段规则来自后端 AddForm：
 * - 上报：车辆、费用项、金额、凭证必填；油费另有加油类型、升数必填；
 *   费用项 payMode=油卡（或油卡充值场景）时油卡必填
 * - 申请（出车款）：车辆、金额必填，凭证选填
 * - 申请（油卡充值）：车辆、油卡、金额必填，凭证选填
 *
 * 批注：原型把「支付方式」并进了「费用项」抽屉（油卡加油 / 现金加油 这类就是费用项主数据），
 * 所以选中费用项即确定 payMode，不再单独维护支付方式字段。
 */
export interface CarCostFormModel {
  waybillId: string
  waybillNumber: string
  vehicleId: string
  vehicleNumber: string
  costType: CostType
  categoryId: string
  categoryName: string
  payMode?: number
  fuelType?: 1 | 2
  oilConsumption?: number
  oilCardId: string
  /** 油卡号：后端 `FuelRechargeDTO.oilCardNo` 要卡号，油卡选择行回传后写入 */
  oilCardNo: string
  amount?: number
  remark: string
  attachment: FileVO[]
  createTime: string
}

function nowText() {
  const d = new Date()
  const pad = (n: number) => String(n).padStart(2, '0')
  return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:00`
}

/**
 * @param scene 场景 key（页面从路由 query 取值）
 */
export function useExpenseForm(scene: ExpenseScene) {
  const meta = computed<ExpenseSceneMeta>(() => EXPENSE_SCENES[scene])
  const isApply = computed(() => meta.value.kind === 'apply')
  const isOil = computed(() => scene === 'oil')

  const form = reactive<CarCostFormModel>({
    waybillId: '',
    waybillNumber: '',
    vehicleId: '',
    vehicleNumber: '',
    costType: meta.value.costType ?? COST_TYPE.CASH,
    categoryId: '',
    categoryName: '',
    payMode: undefined,
    fuelType: undefined,
    oilConsumption: undefined,
    oilCardId: '',
    oilCardNo: '',
    amount: undefined,
    remark: '',
    attachment: [],
    createTime: nowText(),
  })

  const categories = ref<CarCostCategory[]>([])
  const categoriesLoading = ref(false)
  const submitting = ref(false)

  /** 油卡充值场景必须选油卡；油费/尿素选了油卡支付的费用项时也要选油卡 */
  const needOilCard = computed(() => scene === 'oilRecharge'
    || ((isOil.value || scene === 'urea') && form.payMode === PAY_MODE.OIL_CARD))

  /** 上报场景才拉费用项（申请场景没有费用项） */
  async function loadCategories() {
    if (isApply.value)
      return
    categoriesLoading.value = true
    try {
      categories.value = await fetchCarCostCategories(form.costType)
    }
    finally {
      categoriesLoading.value = false
    }
  }

  /** 选费用项同时沿用它的支付方式（原型里「油卡加油 / 现金加油」就是费用项本身） */
  function selectCategory(category: CarCostCategory) {
    form.categoryId = category.categoryId
    form.categoryName = category.categoryName
    form.payMode = category.payMode
    if (form.payMode !== PAY_MODE.OIL_CARD) {
      form.oilCardId = ''
      form.oilCardNo = ''
    }
  }

  /** 选油卡：同时记下卡号（后端充值接口要卡号，不是 ID） */
  function selectOilCard(card?: { oilCardId: string, oilCardNo: string }) {
    form.oilCardId = card?.oilCardId ?? ''
    form.oilCardNo = card?.oilCardNo ?? ''
  }

  const attachmentRequired = computed(() => meta.value.attachmentRequired)

  /** 校验：返回第一条错误文案，通过返回空串（文案与原型 toast 一致） */
  function validate(): string {
    if (scene === 'oilRecharge' && !form.waybillId)
      return '请选择关联运单'
    if (!form.vehicleId)
      return '请选择车辆'
    if (!isApply.value && !form.categoryId)
      return '请选择费用项'
    if (needOilCard.value && !form.oilCardId)
      return scene === 'oilRecharge' ? '请选择充值油卡' : '请选择支出油卡'
    if (isOil.value && form.fuelType == null)
      return '请选择加油类型'
    if (form.amount === undefined || form.amount === null || !Number.isFinite(Number(form.amount)))
      return isApply.value ? '请输入申请金额' : '请输入费用金额'
    if (Number(form.amount) <= 0)
      return isApply.value ? '请输入申请金额' : '请输入费用金额'
    if (isOil.value && (form.oilConsumption === undefined || form.oilConsumption === null || !Number.isFinite(Number(form.oilConsumption)) || Number(form.oilConsumption) <= 0))
      return '请输入升数'
    if (attachmentRequired.value && !form.attachment.length)
      return '请上传凭证'
    if (form.remark && form.remark.length > 140)
      return '备注最多 140 个字符'
    if (!form.createTime)
      return '请选择费用时间'
    return ''
  }

  async function submit() {
    const message = validate()
    if (message)
      throw new Error(message)

    const payload: CarCostForm = {
      scene,
      payMode: form.payMode,
      waybillId: form.waybillId || undefined,
      waybillNumber: form.waybillNumber || undefined,
      vehicleId: form.vehicleId || undefined,
      costType: isApply.value ? undefined : form.costType,
      categoryId: form.categoryId || undefined,
      fuelType: isOil.value ? form.fuelType : undefined,
      oilConsumption: isOil.value ? form.oilConsumption : undefined,
      oilCardId: needOilCard.value ? form.oilCardId : undefined,
      oilCardNo: needOilCard.value ? form.oilCardNo : undefined,
      amount: Number(form.amount),
      attachment: form.attachment,
      remark: form.remark || undefined,
      createTime: form.createTime,
    }

    submitting.value = true
    try {
      await submitCarCost(payload)
    }
    finally {
      submitting.value = false
    }
  }

  /** 由「选择运单」页回填运单与车辆 */
  function applyWaybill(payload: {
    waybillId: string
    waybillNumber?: string
    vehicleId?: string
    vehicleNumber?: string
  }) {
    form.waybillId = payload.waybillId
    form.waybillNumber = payload.waybillNumber ?? ''
    form.vehicleId = payload.vehicleId ?? ''
    form.vehicleNumber = payload.vehicleNumber ?? ''
  }

  return {
    meta,
    isApply,
    isOil,
    needOilCard,
    attachmentRequired,
    form,
    categories,
    categoriesLoading,
    submitting,
    loadCategories,
    selectCategory,
    selectOilCard,
    validate,
    submit,
    applyWaybill,
  }
}
