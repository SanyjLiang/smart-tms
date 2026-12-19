<!--
  * 新建货主（/shipper/add）

  * 字段以 J8 货主服务的 `POST /Shipper/addShipper` 为准：
  *   multipart/form-data，`dto` 是货主信息 JSON 字符串，
  *   `consignorImageFile`（营业执照）与 `attachmentFiles`（附件）可多个。
  * 联系人 / 开票信息 / 银行账户 / 邮寄地址四张子表随 `dto` 一起提交。

  * 说明：
  * - 负责人的 ID 来自组织结构服务，是字符串（雪花 ID），全程按 string 传，不转 number。
  * - 真实模式（USE_REAL_API=true，见 `src/config/env.ts`）走 `/shipper-api` 代理；
  *   mock 模式走 `/api/shipper/**`，路径与字段完全一致，切换只改 .env 的两个 mock 开关。
-->
<template>
  <section class="shipper-create">
    <!-- 页头 -->
    <div class="page-head">
      <div class="head-left">
        <el-button link type="primary" @click="handleCancel">
          <el-icon><ArrowLeft /></el-icon>
          返回列表
        </el-button>
        <span class="head-title">{{ isEdit ? '编辑货主' : '新建货主' }}</span>
      </div>
      <span class="head-tip">
        {{ isEdit ? '带 * 的为必填项；四个子表里没有 id 的行会按新增处理' : '带 * 的为必填项，保存后货主处于「待校验」状态' }}
      </span>
    </div>

    <el-alert
      v-if="isMockMode"
      class="mock-tip"
      type="info"
      :closable="false"
      show-icon
      title="当前是本地 mock 模式（VITE_USE_MOCK_API 未关闭）：保存只写入内存，重启 dev server 会清空；把 .env.development.local 里的 VITE_USE_MOCK、VITE_USE_MOCK_API 都改成 false 即走真实接口，页面不用动。"
    />

    <el-form ref="formRef" :model="form" :rules="rules" label-width="104px" class="create-form">
      <!-- 基础信息 -->
      <el-card shadow="never" class="section-card">
        <template #header><span class="card-title">基础信息</span></template>
        <el-row :gutter="16">
          <el-col :span="8">
            <el-form-item label="货主名称" prop="consignor">
              <el-input v-model="form.consignor" placeholder="请输入货主名称（企业全称）" clearable />
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="货主简称" prop="shortName">
              <el-input v-model="form.shortName" placeholder="请输入货主简称" clearable />
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="货主类型" prop="shipperNature">
              <el-select v-model="form.shipperNature" placeholder="请选择货主类型" style="width: 100%">
                <el-option
                  v-for="item in SHIPPER_NATURE_OPTIONS"
                  :key="item.value"
                  :label="item.label"
                  :value="item.value"
                />
              </el-select>
            </el-form-item>
          </el-col>

          <el-col :span="8">
            <el-form-item label="业务负责人" prop="managerId">
              <el-select
                v-model="form.managerId"
                placeholder="请选择业务负责人"
                clearable
                filterable
                style="width: 100%"
              >
                <el-option
                  v-for="item in employeeOptions"
                  :key="item.value"
                  :label="item.label"
                  :value="item.value"
                />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="客服负责人">
              <el-select
                v-model="form.customerServiceId"
                placeholder="请选择客服负责人"
                clearable
                filterable
                style="width: 100%"
              >
                <el-option
                  v-for="item in employeeOptions"
                  :key="item.value"
                  :label="item.label"
                  :value="item.value"
                />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="营业执照号">
              <el-input
                v-model="form.consignorId"
                placeholder="统一社会信用代码"
                clearable
                maxlength="30"
              />
            </el-form-item>
          </el-col>

          <el-col :span="8">
            <el-form-item label="所在地区">
              <el-select v-model="form.area" placeholder="请选择所在地区" clearable style="width: 100%">
                <el-option v-for="area in AREA_OPTIONS" :key="area" :label="area" :value="area" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="标签">
              <el-select v-model="form.tagType" placeholder="请选择标签" clearable style="width: 100%">
                <el-option
                  v-for="item in SHIPPER_TAG_OPTIONS"
                  :key="item.value"
                  :label="item.label"
                  :value="item.value"
                />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="等级">
              <el-select v-model="form.grade" placeholder="请选择等级" clearable style="width: 100%">
                <el-option
                  v-for="item in SHIPPER_GRADE_OPTIONS"
                  :key="item.value"
                  :label="item.label"
                  :value="item.value"
                />
              </el-select>
            </el-form-item>
          </el-col>

          <el-col :span="8">
            <el-form-item label="业务关系">
              <el-select
                v-model="form.shipperTypeList"
                multiple
                placeholder="请选择业务关系"
                style="width: 100%"
              >
                <el-option
                  v-for="item in SHIPPER_TYPE_OPTIONS"
                  :key="item.value"
                  :label="item.label"
                  :value="item.value"
                />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="是否开票">
              <el-radio-group v-model="form.makeInvoiceFlag">
                <el-radio :value="1">需要</el-radio>
                <el-radio :value="0">不需要</el-radio>
              </el-radio-group>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="税点(%)">
              <el-input-number
                v-model="form.taxPoint"
                :min="0"
                :max="100"
                :precision="2"
                controls-position="right"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>

          <el-col :span="8">
            <el-form-item label="账期(天)">
              <el-input-number
                v-model="form.accountPeriod"
                :min="0"
                :max="99999"
                :precision="0"
                controls-position="right"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
          <el-col :span="16">
            <el-form-item label="备注">
              <el-input
                v-model="form.remark"
                type="textarea"
                :rows="1"
                maxlength="200"
                show-word-limit
                placeholder="选填"
              />
            </el-form-item>
          </el-col>
        </el-row>
      </el-card>

      <!-- 联系人 -->
      <el-card shadow="never" class="section-card">
        <template #header>
          <div class="card-head">
            <span class="card-title">联系人<span class="required-mark">*</span></span>
            <el-button size="small" icon="IconPlus" @click="addContact">添加联系人</el-button>
          </div>
        </template>
        <el-table :data="form.contactList" size="small" border empty-text="至少添加一条联系人">
          <el-table-column label="姓名" min-width="140">
            <template #default="{ row }">
              <el-input v-model="row.contactName" size="small" placeholder="必填" />
            </template>
          </el-table-column>
          <el-table-column label="电话" min-width="150">
            <template #default="{ row }">
              <el-input v-model="row.contactPhone" size="small" placeholder="必填" maxlength="20" />
            </template>
          </el-table-column>
          <el-table-column label="职位" min-width="140">
            <template #default="{ row }">
              <el-input v-model="row.position" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="备注" min-width="160">
            <template #default="{ row }">
              <el-input v-model="row.remark" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="操作" width="80" align="center">
            <template #default="{ $index }">
              <el-button link type="danger" @click="removeRow(form.contactList, $index)">删除</el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-card>

      <!-- 开票信息 -->
      <el-card shadow="never" class="section-card">
        <template #header>
          <div class="card-head">
            <span class="card-title">开票信息</span>
            <el-button size="small" icon="IconPlus" @click="addInvoice">添加开票信息</el-button>
          </div>
        </template>
        <el-table :data="form.invoiceList" size="small" border empty-text="不填则不提交开票信息">
          <el-table-column label="开票抬头" min-width="180">
            <template #default="{ row }">
              <el-input v-model="row.invoiceName" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="纳税人识别号" min-width="170">
            <template #default="{ row }">
              <el-input v-model="row.invoiceNo" size="small" placeholder="选填" maxlength="30" />
            </template>
          </el-table-column>
          <el-table-column label="开户行" min-width="150">
            <template #default="{ row }">
              <el-input v-model="row.invoiceBankName" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="银行账号" min-width="160">
            <template #default="{ row }">
              <el-input v-model="row.invoiceBankAccount" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="开票电话" min-width="140">
            <template #default="{ row }">
              <el-input v-model="row.invoicePhone" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="操作" width="80" align="center">
            <template #default="{ $index }">
              <el-button link type="danger" @click="removeRow(form.invoiceList, $index)">删除</el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-card>

      <!-- 银行账户 -->
      <el-card shadow="never" class="section-card">
        <template #header>
          <div class="card-head">
            <span class="card-title">银行账户</span>
            <el-button size="small" icon="IconPlus" @click="addPaymentWay">添加银行账户</el-button>
          </div>
        </template>
        <el-table :data="form.paymentWayList" size="small" border empty-text="不填则不提交银行账户">
          <el-table-column label="开户名" min-width="160">
            <template #default="{ row }">
              <el-input v-model="row.accountName" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="银行账号" min-width="180">
            <template #default="{ row }">
              <el-input v-model="row.accountNumber" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="银行名称" min-width="150">
            <template #default="{ row }">
              <el-input v-model="row.bankName" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="支行名称" min-width="160">
            <template #default="{ row }">
              <el-input v-model="row.bankBranchName" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="是否公户" width="110" align="center">
            <template #default="{ row }">
              <el-switch
                :model-value="row.publicAccountFlag === 1"
                @update:model-value="(value: unknown) => setPublicAccount(row, value)"
              />
            </template>
          </el-table-column>
          <el-table-column label="操作" width="80" align="center">
            <template #default="{ $index }">
              <el-button link type="danger" @click="removeRow(form.paymentWayList, $index)">
                删除
              </el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-card>

      <!-- 邮寄地址 -->
      <el-card shadow="never" class="section-card">
        <template #header>
          <div class="card-head">
            <span class="card-title">邮寄地址</span>
            <el-button size="small" icon="IconPlus" @click="addMailAddress">添加邮寄地址</el-button>
          </div>
        </template>
        <el-table :data="form.mailAddressList" size="small" border empty-text="不填则不提交邮寄地址">
          <el-table-column label="收件人" min-width="120">
            <template #default="{ row }">
              <el-input v-model="row.receivePerson" size="small" placeholder="必填" />
            </template>
          </el-table-column>
          <el-table-column label="手机号" min-width="140">
            <template #default="{ row }">
              <el-input
                v-model="row.receivePersonPhone"
                size="small"
                placeholder="必填"
                maxlength="20"
              />
            </template>
          </el-table-column>
          <el-table-column label="详细地址" min-width="260">
            <template #default="{ row }">
              <el-input v-model="row.receiveAddress" size="small" placeholder="选填" />
            </template>
          </el-table-column>
          <el-table-column label="默认地址" width="100" align="center">
            <template #default="{ row }">
              <el-radio
                :model-value="row.defaultFlag === 1"
                :value="true"
                @update:model-value="() => setDefaultAddress(row as ShipperMailAddressDTO)"
              >
                <span />
              </el-radio>
            </template>
          </el-table-column>
          <el-table-column label="操作" width="80" align="center">
            <template #default="{ $index }">
              <el-button link type="danger" @click="removeRow(form.mailAddressList, $index)">
                删除
              </el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-card>

      <!-- 附件 -->
      <el-card shadow="never" class="section-card">
        <template #header><span class="card-title">附件</span></template>
        <div class="upload-row">
          <div class="upload-item">
            <span class="upload-label">营业执照</span>
            <el-upload
              v-model:file-list="licenseFiles"
              :auto-upload="false"
              :limit="1"
              accept=".jpg,.jpeg,.png,.gif"
              list-type="picture-card"
            >
              <el-icon><Plus /></el-icon>
            </el-upload>
            <el-link
              v-if="existingLicenseUrl"
              type="primary"
              :underline="false"
              :href="existingLicenseUrl"
              target="_blank"
            >
              查看已上传的营业执照
            </el-link>
          </div>
          <div class="upload-item">
            <span class="upload-label">其他附件</span>
            <el-upload
              v-model:file-list="attachmentFiles"
              :auto-upload="false"
              multiple
              list-type="picture-card"
            >
              <el-icon><Plus /></el-icon>
            </el-upload>
          </div>
        </div>
        <p class="upload-tip">
          文件随表单一起上传（multipart 的 consignorImageFile / attachmentFiles），不走单独的文件服务。
        </p>
      </el-card>
    </el-form>

    <!-- 底部操作条 -->
    <div class="footer-bar">
      <el-button @click="handleCancel">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="handleSubmit">保存</el-button>
    </div>
  </section>
</template>

<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import { ElMessage, type FormInstance, type FormRules, type UploadUserFile } from 'element-plus'
import { ArrowLeft, Plus } from '@element-plus/icons-vue'
import { createShipper, getShipperDetail, updateShipper } from '@/apis/shipper'
import { USE_REAL_API } from '@/config/env'
import type {
  ShipperContactDTO,
  ShipperCreateDTO,
  ShipperInvoiceDTO,
  ShipperMailAddressDTO,
  ShipperPaymentWayDTO
} from '@/apis/shipper/type'
import { getEmployeeOptions } from '@/apis/organization'
import type { EmployeeOption } from '@/apis/organization/type'
import {
  SHIPPER_GRADE_OPTIONS,
  SHIPPER_NATURE_OPTIONS,
  SHIPPER_TAG_OPTIONS,
  SHIPPER_TYPE_OPTIONS
} from '@/constants/shipper'

const router = useRouter()
const route = useRoute()

/** 路由带 shipperId 就是编辑模式，同一套字段、同一个页面 */
const editShipperId = computed(() => {
  const raw = route.params.shipperId
  const id = Array.isArray(raw) ? raw[0] : raw
  return id ? Number(id) : null
})
const isEdit = computed(() => editShipperId.value !== null)

/** 和列表页保持一致的地区选项（后端当前是文本字段，不是行政区划编码） */
const AREA_OPTIONS = ['华东', '华南', '华北', '西南', '东北']

/** 是否本地 mock 模式（只影响提示文案，接口路径由 api 层决定） */
const isMockMode = computed(() => !USE_REAL_API)

const formRef = ref<FormInstance>()
const submitting = ref(false)

/**
 * 页面内部使用的表单结构
 *
 * 子表在页面上始终是数组（允许为空），所以这里把 DTO 里的可选数组改成必填，
 * 避免模板里到处写 `!`。
 */
type ShipperCreateForm = Omit<
  ShipperCreateDTO,
  'invoiceList' | 'paymentWayList' | 'mailAddressList'
> & {
  invoiceList: ShipperInvoiceDTO[]
  paymentWayList: ShipperPaymentWayDTO[]
  mailAddressList: ShipperMailAddressDTO[]
}

const form = reactive<ShipperCreateForm>({
  consignor: '',
  shortName: '',
  shipperNature: 0,
  managerId: undefined,
  customerServiceId: undefined,
  consignorId: '',
  makeInvoiceFlag: 1,
  taxPoint: 9,
  area: '',
  tagType: undefined,
  grade: undefined,
  accountPeriod: 30,
  remark: '',
  shipperTypeList: [0],
  contactList: [],
  invoiceList: [],
  paymentWayList: [],
  mailAddressList: []
})

const rules: FormRules = {
  consignor: [{ required: true, message: '请输入货主名称', trigger: 'blur' }],
  shortName: [{ required: true, message: '请输入货主简称', trigger: 'blur' }],
  shipperNature: [{ required: true, message: '请选择货主类型', trigger: 'change' }],
  managerId: [{ required: true, message: '请选择业务负责人', trigger: 'change' }]
}

/* ==================== 子表增删 ==================== */

function addContact() {
  form.contactList.push({ contactName: '', contactPhone: '', position: '', remark: '' })
}

function addInvoice() {
  form.invoiceList.push({ invoiceName: '', invoiceNo: '', invoiceBankName: '', invoiceBankAccount: '', invoicePhone: '' })
}

function addPaymentWay() {
  form.paymentWayList.push({
    accountName: '',
    accountNumber: '',
    bankName: '',
    bankBranchName: '',
    publicAccountFlag: 0
  })
}

function addMailAddress() {
  const isFirst = form.mailAddressList.length === 0
  form.mailAddressList.push({
    receivePerson: '',
    receivePersonPhone: '',
    receiveAddress: '',
    // 第一条默认设为默认地址
    defaultFlag: isFirst ? 1 : 0
  })
}

/** 邮寄地址只能有一个默认 */
function setDefaultAddress(row: ShipperMailAddressDTO) {
  form.mailAddressList.forEach((item) => {
    item.defaultFlag = item === row ? 1 : 0
  })
}

/** 公户开关：后端用 0/1 */
function setPublicAccount(row: ShipperPaymentWayDTO, value: unknown) {
  row.publicAccountFlag = value ? 1 : 0
}

function removeRow<T>(list: T[], index: number) {
  list.splice(index, 1)
}

/* ==================== 附件 ==================== */

const licenseFiles = ref<UploadUserFile[]>([])
const attachmentFiles = ref<UploadUserFile[]>([])

/** el-upload 的 file.raw 才是浏览器 File 对象（UploadRawFile 继承自 File） */
function pickFiles(files: UploadUserFile[]): File[] {
  const result: File[] = []
  files.forEach((file) => {
    if (file.raw) result.push(file.raw)
  })
  return result
}

/* ==================== 员工下拉 ==================== */

const employeeOptions = ref<EmployeeOption[]>([])

async function loadEmployees() {
  try {
    employeeOptions.value = await getEmployeeOptions()
  } catch {
    employeeOptions.value = []
    ElMessage.warning('员工列表加载失败，负责人下拉暂不可用')
  }
}

/* ==================== 提交 ==================== */

/** 判断一行子表是不是全空（全空就不提交，省得后端报错） */
function isEmptyRow(row: Record<string, unknown>): boolean {
  return Object.entries(row).every(([key, value]) => {
    if (key === 'defaultFlag' || key === 'publicAccountFlag') return true
    return value === '' || value === null || value === undefined
  })
}

/** 提交前校验子表，返回错误提示（null 表示通过） */
function validateSubTables(): string | null {
  const contacts = form.contactList
  if (contacts.length === 0) return '至少要添加一条联系人'
  for (const [index, contact] of contacts.entries()) {
    if (!contact.contactName.trim()) return `第 ${index + 1} 个联系人姓名为空`
    if (!contact.contactPhone.trim()) return `第 ${index + 1} 个联系人电话为空`
  }

  const addresses = form.mailAddressList ?? []
  for (const [index, address] of addresses.entries()) {
    if (!address.receivePerson.trim()) return `第 ${index + 1} 个邮寄地址收件人为空`
    if (!address.receivePersonPhone.trim()) return `第 ${index + 1} 个邮寄地址手机号为空`
  }
  return null
}

/**
 * 组装提交给后端的 dto
 *
 * 必填子表（联系人）全量提交；
 * 开票 / 银行 / 邮寄地址里整行没填的丢掉，避免后端在空行上报校验错。
 */
function buildPayload(): ShipperCreateDTO {
  const contacts: ShipperContactDTO[] = form.contactList.map((item) => ({
    contactName: item.contactName.trim(),
    contactPhone: item.contactPhone.trim(),
    position: item.position?.trim() || undefined,
    remark: item.remark?.trim() || undefined
  }))

  const invoices = (form.invoiceList ?? [])
    .filter((item) => !isEmptyRow(item as unknown as Record<string, unknown>))
    .map<ShipperInvoiceDTO>((item) => ({
      ...item,
      invoiceName: item.invoiceName?.trim(),
      invoiceNo: item.invoiceNo?.trim()
    }))

  const paymentWays = (form.paymentWayList ?? [])
    .filter((item) => !isEmptyRow(item as unknown as Record<string, unknown>))
    .map<ShipperPaymentWayDTO>((item) => ({ ...item }))

  const mailAddresses = (form.mailAddressList ?? [])
    .filter((item) => !isEmptyRow(item as unknown as Record<string, unknown>))
    .map<ShipperMailAddressDTO>((item) => ({
      ...item,
      receivePerson: item.receivePerson.trim(),
      receivePersonPhone: item.receivePersonPhone.trim(),
      receiveAddress: item.receiveAddress?.trim() || undefined
    }))

  return {
    ...form,
    consignor: form.consignor.trim(),
    shortName: form.shortName.trim(),
    consignorId: form.consignorId?.trim() || undefined,
    area: form.area || undefined,
    remark: form.remark?.trim() || undefined,
    contactList: contacts,
    invoiceList: invoices,
    paymentWayList: paymentWays,
    mailAddressList: mailAddresses
  }
}

async function handleSubmit() {
  if (!formRef.value) return
  const valid = await formRef.value.validate().catch(() => false)
  if (!valid) {
    ElMessage.warning('请先补全必填项')
    return
  }

  const subError = validateSubTables()
  if (subError) {
    ElMessage.warning(subError)
    return
  }

  submitting.value = true
  try {
    if (editShipperId.value !== null) {
      // 修改走 JSON（PUT /operate/{shipperId}），子表里的 id 会原样回传
      await updateShipper(editShipperId.value, buildPayload())
      ElMessage.success('保存成功')
    } else {
      await createShipper(buildPayload(), {
        consignorImage: pickFiles(licenseFiles.value)[0] ?? null,
        attachments: pickFiles(attachmentFiles.value)
      })
      ElMessage.success('新建货主成功')
    }
    router.push('/shipper/list')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存货主失败')
  } finally {
    submitting.value = false
  }
}

/** 取消：直接回列表，不做草稿暂存（新建表单字段多，暂存后续再看） */
function handleCancel() {
  router.push('/shipper/list')
}

/** 已上传的营业执照地址（编辑模式展示用，改图需重新上传） */
const existingLicenseUrl = ref('')

/**
 * 编辑模式回填
 *
 * 注意四个子表：联系人有 contactId、开票有 invoiceId、银行有 paymentWayId、地址有 mailAddressId，
 * 这些 id 必须原样带回提交，否则后端会当成新增一条（子表就重复了）。
 */
async function loadDetail(shipperId: number) {
  try {
    const detail = await getShipperDetail(shipperId)
    form.consignor = detail.shipperName
    form.shortName = detail.shortName ?? ''
    form.shipperNature = detail.shipperNature ?? 0
    form.managerId = detail.managerId ?? undefined
    form.customerServiceId = detail.customerServiceId ?? undefined
    form.consignorId = detail.consignorId ?? ''
    form.area = detail.area ?? ''
    form.tagType = detail.tagType ?? undefined
    form.grade = detail.grade ?? undefined
    form.makeInvoiceFlag = detail.makeInvoiceFlag ?? 0
    form.taxPoint = detail.taxPoint ?? 0
    form.accountPeriod = detail.accountPeriod ?? 0
    form.remark = detail.remark ?? ''
    form.shipperTypeList = detail.shipperTypeList.length
      ? [...detail.shipperTypeList]
      : detail.shipperType !== null
        ? [detail.shipperType]
        : []
    existingLicenseUrl.value = detail.consignorImage ?? ''

    form.contactList = detail.contactList.map((item) => ({
      contactId: item.contactId,
      contactName: item.contactName,
      contactPhone: item.contactPhone,
      position: item.position ?? '',
      remark: item.remark ?? ''
    }))
    if (form.contactList.length === 0) addContact()

    form.invoiceList = detail.invoiceList.map((item) => ({
      invoiceId: item.invoiceId,
      invoiceName: item.invoiceName ?? '',
      invoiceNo: item.invoiceNo ?? '',
      invoiceBankName: item.invoiceBankName ?? '',
      invoiceBankAccount: item.invoiceBankAccount ?? '',
      invoicePhone: item.invoicePhone ?? ''
    }))

    form.paymentWayList = detail.paymentWayList.map((item) => ({
      paymentWayId: item.paymentWayId,
      accountName: item.accountName ?? '',
      accountNumber: item.accountNumber ?? '',
      bankName: item.bankName ?? '',
      bankBranchName: item.bankBranchName ?? '',
      publicAccountFlag: item.publicAccountFlag ?? 0
    }))

    form.mailAddressList = detail.mailAddressList.map((item) => ({
      mailAddressId: item.mailAddressId,
      receivePerson: item.receivePerson ?? '',
      receivePersonPhone: item.receivePersonPhone ?? '',
      receiveProvinceCode: item.receiveProvinceCode,
      receiveProvinceName: item.receiveProvinceName,
      receiveCityCode: item.receiveCityCode,
      receiveCityName: item.receiveCityName,
      receiveDistrictCode: item.receiveDistrictCode,
      receiveDistrictName: item.receiveDistrictName,
      receiveAddress: item.receiveAddress ?? '',
      defaultFlag: item.defaultFlag ?? 0
    }))
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '货主详情加载失败')
  }
}

onMounted(async () => {
  loadEmployees()
  if (editShipperId.value === null) {
    // 默认给一行空白联系人，省得用户忘了点「添加联系人」
    addContact()
    return
  }
  await loadDetail(editShipperId.value)
})
</script>

<style scoped>
.shipper-create {
  display: flex;
  flex-direction: column;
  min-height: calc(100vh - var(--home-header-height, 60px) - 40px);
  padding: 12px 16px 64px;
  background: #f0f2f5;
}

.page-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 4px 4px 10px;
}

.head-left {
  display: flex;
  align-items: center;
  gap: 10px;
}

.head-title {
  color: #1f2329;
  font-size: 16px;
  font-weight: 600;
}

.head-tip {
  color: #8a9099;
  font-size: 12px;
}

.mock-tip {
  margin-bottom: 10px;
}

.section-card {
  margin-bottom: 10px;
  border-radius: 4px;
}

.section-card :deep(.el-card__header) {
  padding: 8px 16px;
  background: #fafafa;
}

.section-card :deep(.el-card__body) {
  padding: 14px 16px 2px;
}

.card-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.card-title {
  color: #1f2329;
  font-size: 14px;
  font-weight: 600;
}

.required-mark {
  margin-left: 2px;
  color: #f56c6c;
}

.create-form :deep(.el-form-item) {
  margin-bottom: 16px;
}

.upload-row {
  display: flex;
  gap: 40px;
}

.upload-item {
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.upload-label {
  color: #606266;
  font-size: 13px;
}

.upload-tip {
  margin: 8px 0 6px;
  color: #8a9099;
  font-size: 12px;
}

.footer-bar {
  position: sticky;
  bottom: 0;
  display: flex;
  justify-content: flex-end;
  gap: 8px;
  padding: 10px 16px;
  background: #fff;
  box-shadow: 0 -1px 4px rgba(0, 0, 0, 0.06);
}
</style>