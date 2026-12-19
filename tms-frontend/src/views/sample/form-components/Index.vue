<template>
  <section class="demo-page">
    <!-- 1. 表格式分组表单：对应原型“新建车辆” -->
    <my-form
      formtitle="新建车辆（表格式分组表单）"
      :model="vehicleForm"
      :items="vehicleItems"
      :rules="vehicleRules"
      :columns="3"
      submittext="提交审核"
      @do-submit="handleVehicleSubmit"
      @model-change="handleVehicleModelChange"
    >
      <!-- 文件类字段由页面接管，演示 itemdefault 插槽的用法 -->
      <template #itemdefault="{ item, model }">
        <el-upload
          v-if="item.type === 'file'"
          class="upload-placeholder"
          drag
          :auto-upload="false"
          :show-file-list="false"
        >
          <el-icon class="el-icon--upload"><IconUpload /></el-icon>
          <div class="el-upload__text">点击或拖拽上传{{ item.label }}</div>
        </el-upload>
        <my-form-render
          v-else
          :item="item"
          :model="model[item.prop]"
          @update:model="(val: any) => (model[item.prop] = val)"
        />
      </template>
    </my-form>

    <!-- 2. 订单选货主：EntitySelect 远程搜索 -->
    <section class="demo-card">
      <header class="demo-card__title"><span class="demo-card__bar" />订单选货主（EntitySelect 远程搜索）</header>
      <el-form label-width="90px" class="demo-inline-form">
        <el-form-item label="货主">
          <entity-select
            v-model="orderForm.shipperId"
            :load-options="loadShippers"
            remote
            placeholder="输入货主简称或全称搜索"
            :width="'320px'"
            @change="handleShipperChange"
          />
        </el-form-item>
        <el-form-item label="已选货主">
          <el-text>{{ selectedShipperName || '未选择' }}</el-text>
        </el-form-item>
      </el-form>
    </section>

    <!-- 3. 订单选货主：EntityPickerModal 表格弹窗 + 跨页选择 -->
    <section class="demo-card">
      <header class="demo-card__title"><span class="demo-card__bar" />货主库选择（EntityPickerModal 跨页选择）</header>
      <section class="demo-actions">
        <el-button type="primary" @click="pickerRef?.open(pickerRows)">打开货主选择</el-button>
        <el-text type="info">已选：{{ pickerIds.length }} 个</el-text>
        <el-tag v-for="name in pickerNames" :key="name" closable @close="removePickerTag(name)">
          {{ name }}
        </el-tag>
      </section>
      <entity-picker-modal
        ref="pickerRef"
        v-model="pickerIds"
        :columns="pickerColumns"
        :load-data="loadShipperPage"
        :search-items="pickerSearchItems"
        :initial-rows="pickerRows"
        title="选择货主"
        @confirm="handlePickerConfirm"
      />
    </section>

    <!-- 4. 选择司机：EntitySelect 联动（车队变化后重查并清理失效值） -->
    <section class="demo-card">
      <header class="demo-card__title"><span class="demo-card__bar" />选择司机（联动车队过滤）</header>
      <el-form label-width="90px" class="demo-inline-form">
        <el-form-item label="车队">
          <enum-select v-model="dispatchForm.fleetId" :options="fleetOptions" :width="'200px'" />
        </el-form-item>
        <el-form-item label="司机">
          <entity-select
            v-model="dispatchForm.driverId"
            :load-options="loadDrivers"
            :params="driverParams"
            placeholder="请选择司机"
            :width="'240px'"
            @change="handleDriverChange"
          />
        </el-form-item>
        <el-form-item label="已选司机">
          <el-text>{{ selectedDriverName || '未选择' }}</el-text>
        </el-form-item>
      </el-form>
    </section>

    <!-- 5. 弹窗表单 + 树/字典/枚举选择 -->
    <section class="demo-card">
      <header class="demo-card__title"><span class="demo-card__bar" />弹窗表单（MyFormDialog）与树/字典/枚举</header>
      <section class="demo-actions">
        <el-button type="primary" @click="dialogRef?.open()">新增车辆</el-button>
        <el-text type="info">弹窗内演示 entity / dict / enum / date 混合校验</el-text>
      </section>

      <my-form-dialog
        ref="dialogRef"
        :data="dialogDefault"
        :formitemdata="dialogItems"
        :rules="dialogRules"
        :loading="dialogLoading"
        title="新增车辆"
        width="720px"
        submit-text="保存"
        @confirm="handleDialogConfirm"
      />

      <el-form label-width="90px" class="demo-inline-form">
        <el-form-item label="所属部门">
          <tree-select v-model="departmentId" :data="departmentTree" :width="'260px'" />
        </el-form-item>
        <el-form-item label="车辆类型">
          <dict-select
            v-model="dictValue"
            :items="vehicleTypeDict"
            item-value-key="code"
            :width="'200px'"
          />
        </el-form-item>
      </el-form>
    </section>
  </section>
</template>

<script setup lang="ts">
import { reactive, ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import MyForm from '@/components/myform/MyForm.vue'
import MyFormRender from '@/components/myform/MyFormRender.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import EntityPickerModal from '@/components/entity-picker/EntityPickerModal.vue'
import TreeSelect from '@/components/tree-select/TreeSelect.vue'
import DictSelect from '@/components/dict-select/DictSelect.vue'
import EnumSelect from '@/components/enum-select/EnumSelect.vue'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { MyTableColumn } from '@/components/mytable/type'
import type { DictItem } from '@/apis/common/type'

// #region 基础字典与枚举
/** 经营方式枚举 */
const businessOptions = { internal: '内管', affiliate: '挂靠', outsource: '外派' }
/** 车牌颜色枚举 */
const plateColorOptions = { blue: '蓝色', yellow: '黄色', green: '绿色', white: '白色' }
/** 能源类型枚举 */
const energyOptions = { diesel: '柴油', electric: '纯电动', hybrid: '混动', gas: '天然气' }
/** 车辆类型字典（本地字典项，便于离线调试） */
const vehicleTypeDict: DictItem[] = [
  { id: '1', code: 'ST', label: '重型半挂牵引车' },
  { id: '2', code: 'MT', label: '中型厢式货车' },
  { id: '3', code: 'LT', label: '轻型货车' }
]
/** 车队选项：使用数组形式保证数字值与后端一致 */
const fleetOptions = [
  { value: 1, label: '一号车队' },
  { value: 2, label: '二号车队' },
  { value: 3, label: '冷链车队' }
]
// #endregion

// #region 模拟后端数据
/** 货主数据 */
const shippers = Array.from({ length: 26 }).map((_, index) => ({
  id: index + 1,
  name: `${['风顺', '恒通', '远洋', '捷达', '中远'][index % 5]}物流有限公司${index + 1}号`,
  shortName: `${['风顺', '恒通', '远洋', '捷达', '中远'][index % 5]}${index + 1}`,
  contact: ['张伟', '李强', '王芳', '赵敏'][index % 4],
  phone: `1380000${String(index + 1).padStart(4, '0')}`,
  type: index % 2 === 0 ? '直客' : '同行'
}))

/** 司机数据，fleetId 用于演示联动过滤 */
const drivers = Array.from({ length: 12 }).map((_, index) => ({
  id: 101 + index,
  name: `${['王建国', '李长顺', '赵德海', '孙立新'][index % 4]}${index + 1}`,
  fleetId: (index % 3) + 1,
  phone: `1390000${String(index + 1).padStart(4, '0')}`,
  licenseStatus: index % 4 === 0 ? '即将到期' : '正常'
}))

/** 部门树 */
const departmentTree = [
  {
    id: 1,
    name: '杭州总部',
    children: [
      { id: 11, name: '调度中心', children: [{ id: 111, name: '城配组' }, { id: 112, name: '干线组' }] },
      { id: 12, name: '财务部' },
      { id: 13, name: '车务部' }
    ]
  },
  { id: 2, name: '宁波分公司', children: [{ id: 21, name: '调度中心' }] }
]

/**
 * 模拟货主远程搜索
 * @param params 查询参数，keyword 为输入关键字
 */
function loadShippers(params: Record<string, any> = {}) {
  return new Promise<Record<string, any>[]>((resolve) => {
    const keyword = String(params.keyword ?? '').trim()
    setTimeout(() => {
      resolve(
        shippers.filter(
          (item) => !keyword || item.name.includes(keyword) || item.shortName.includes(keyword)
        )
      )
    }, 250)
  })
}

/**
 * 模拟货主分页查询
 * @param query 查询条件与分页参数
 */
function loadShipperPage(query: Record<string, any>) {
  const pageIndex = query.pageIndex ?? 1
  const pageSize = query.pageSize ?? 10
  const keyword = String(query.keyword ?? '').trim()
  const list = shippers.filter(
    (item) =>
      !keyword || item.name.includes(keyword) || item.shortName.includes(keyword) || (item.contact ?? '').includes(keyword)
  )
  return new Promise<{ pageIndex: number; pageSize: number; total: number; rows: any[] }>((resolve) => {
    setTimeout(() => {
      resolve({
        pageIndex,
        pageSize,
        total: list.length,
        rows: list.slice((pageIndex - 1) * pageSize, pageIndex * pageSize)
      })
    }, 250)
  })
}

/**
 * 模拟司机加载，按车队过滤
 * @param params 查询参数，fleetId 来自联动
 */
function loadDrivers(params: Record<string, any> = {}) {
  return new Promise<Record<string, any>[]>((resolve) => {
    setTimeout(() => {
      resolve(drivers.filter((item) => (params.fleetId ? item.fleetId === params.fleetId : true)))
    }, 200)
  })
}
// #endregion

// #region 1. 新建车辆表单
/** 车辆表单数据 */
const vehicleForm = reactive<Record<string, any>>({
  businessType: 'internal',
  plateNo: '',
  plateColor: 'blue',
  vehicleType: '',
  energyType: 'diesel',
  remark: ''
})

/** 车辆表单规则 */
const vehicleRules = {
  plateNo: [{ required: true, message: '请输入车牌号', trigger: 'blur' }],
  vehicleType: [{ required: true, message: '请选择车辆类型', trigger: 'change' }],
  businessType: [{ required: true, message: '请选择经营方式', trigger: 'change' }]
}

/** 绑定司机联动参数（占位，实际由车队选择器维护） */
const bindDriverParams = reactive({ fleetId: 1 })
/** 绑定挂车联动参数 */
const bindTrailerParams = reactive({ fleetId: 1 })

/** 车辆表单配置：按原型分三组 */
const vehicleItems = reactive<MyFormItemAttr[]>([
  // ===== 基础信息 =====
  {
    type: 'enum',
    prop: 'businessType',
    label: '经营方式',
    group: '基础信息',
    rules: [{ required: true, message: '请选择经营方式', trigger: 'change' }],
    fprops: { options: businessOptions, placeholder: '请选择' }
  },
  {
    type: 'entity',
    prop: 'driverId',
    label: '绑定司机',
    group: '基础信息',
    fprops: {
      loadOptions: loadDrivers,
      params: bindDriverParams,
      placeholder: '请选择',
      labelKey: 'name'
    }
  },
  {
    type: 'entity',
    prop: 'trailerId',
    label: '绑定挂车',
    group: '基础信息',
    fprops: {
      loadOptions: async () => [
        { id: 'T01', name: '浙A·挂1234' },
        { id: 'T02', name: '浙A·挂5678' }
      ],
      params: bindTrailerParams,
      placeholder: '请选择'
    }
  },
  {
    type: 'input',
    prop: 'plateNo',
    label: '车牌号',
    group: '基础信息',
    rules: [{ required: true, message: '请输入车牌号', trigger: 'blur' }],
    fprops: { placeholder: '请输入车牌号', clearable: true }
  },
  {
    type: 'entity',
    prop: 'ownerId',
    label: '负责人',
    group: '基础信息',
    fprops: {
      loadOptions: async () => [
        { id: 1, name: '张伟' },
        { id: 2, name: '李强' },
        { id: 3, name: '王芳' }
      ],
      placeholder: '请选择负责人'
    }
  },
  {
    type: 'input',
    prop: 'remark',
    label: '备注',
    group: '基础信息',
    span: 2,
    fprops: { placeholder: '请输入备注' }
  },

  // ===== 行驶证 =====
  {
    type: 'file',
    prop: 'licenseFront',
    label: '行驶证正本附件',
    group: '行驶证'
  },
  {
    type: 'file',
    prop: 'licenseBack',
    label: '行驶证副本附件',
    group: '行驶证'
  },
  {
    type: 'enum',
    prop: 'plateColor',
    label: '车牌颜色',
    group: '行驶证',
    fprops: { options: plateColorOptions, placeholder: '请选择' }
  },
  {
    type: 'dict',
    prop: 'vehicleType',
    label: '车辆类型',
    group: '行驶证',
    rules: [{ required: true, message: '请选择车辆类型', trigger: 'change' }],
    fprops: { items: vehicleTypeDict, itemValueKey: 'code', placeholder: '请选择' }
  },
  {
    type: 'input',
    prop: 'vin',
    label: '车辆识别代码(车架号)',
    group: '行驶证',
    fprops: { placeholder: '请输入车架号' }
  },
  {
    type: 'input',
    prop: 'engineNo',
    label: '发动机号',
    group: '行驶证',
    fprops: { placeholder: '请输入发动机号' }
  },
  {
    type: 'input',
    prop: 'brandModel',
    label: '品牌型号',
    group: '行驶证',
    fprops: { placeholder: '请输入品牌型号' }
  },
  {
    type: 'date',
    prop: 'registerDate',
    label: '注册日期',
    group: '行驶证',
    fprops: { placeholder: '请选择日期', type: 'date', 'value-format': 'YYYY-MM-DD' }
  },
  {
    type: 'date',
    prop: 'issueDate',
    label: '发证日期',
    group: '行驶证',
    fprops: { placeholder: '请选择日期', type: 'date', 'value-format': 'YYYY-MM-DD' }
  },
  {
    type: 'number',
    prop: 'approvedLoad',
    label: '核定载质量(kg)',
    group: '行驶证',
    fprops: { placeholder: '请输入', min: 0, controlsPosition: 'right' }
  },
  {
    type: 'number',
    prop: 'curbWeight',
    label: '整备质量(kg)',
    group: '行驶证',
    fprops: { placeholder: '请输入', min: 0 }
  },
  {
    type: 'input',
    prop: 'outSize',
    label: '外廓尺寸',
    group: '行驶证',
    fprops: { placeholder: '如 12000×2550×3800' }
  },
  {
    type: 'enum',
    prop: 'energyType',
    label: '能源类型',
    group: '行驶证',
    fprops: { options: energyOptions, placeholder: '请选择' }
  },
  {
    type: 'input',
    prop: 'ownerUnit',
    label: '所属人',
    group: '行驶证',
    fprops: { placeholder: '请输入所属人' }
  },
  {
    type: 'enum',
    prop: 'useNature',
    label: '使用性质',
    group: '行驶证',
    fprops: { options: { freight: '货运', special: '专项作业', other: '其他' }, placeholder: '请选择' }
  },

  // ===== 道路运输证 =====
  {
    type: 'input',
    prop: 'transportCertNo',
    label: '道路运输证号',
    group: '道路运输证',
    fprops: { placeholder: '请输入道路运输证号' }
  },
  {
    type: 'date',
    prop: 'transportValidDate',
    label: '证件有效期',
    group: '道路运输证',
    fprops: { placeholder: '请选择日期', type: 'date', 'value-format': 'YYYY-MM-DD' }
  }
])

/** 表单值变化：这里可以演示“经营方式变化影响字段”这类逻辑 */
function handleVehicleModelChange(prop: string, val: any) {
  if (prop === 'businessType') {
    // 示例：挂靠方式必须填写所属人
    const owner = vehicleItems.find((item) => item.prop === 'ownerUnit')
    if (owner) owner.required = val === 'affiliate'
  }
}

/** 提交车辆表单 */
function handleVehicleSubmit(data: Record<string, any>) {
  ElMessage.success('车辆表单校验通过，数据已打印到控制台')
  console.log('vehicle submit:', data)
}
// #endregion

// #region 2. 订单选货主
/** 订单表单 */
const orderForm = reactive<Record<string, any>>({ shipperId: undefined })
/** 已选货主名称 */
const selectedShipperName = ref('')
/** 货主变化：回传对象里直接取名称 */
function handleShipperChange(_value: any, row: any) {
  selectedShipperName.value = row?.name ?? ''
}
// #endregion

// #region 3. 货主库弹窗选择
/** 弹窗引用 */
const pickerRef = ref<InstanceType<typeof EntityPickerModal>>()
/** 已选货主 ID */
const pickerIds = ref<any[]>([])
/** 已选货主行，用于回显名称 */
const pickerRows = ref<Record<string, any>[]>([])
/** 已选名称标签 */
const pickerNames = ref<string[]>([])
/** 弹窗表格列 */
const pickerColumns = reactive<MyTableColumn[]>([
  { label: '货主全称', prop: 'name', 'min-width': 220 },
  { label: '简称', prop: 'shortName', width: '140px' },
  { label: '联系人', prop: 'contact', width: '120px' },
  { label: '联系电话', prop: 'phone', width: '150px' },
  { label: '类型', prop: 'type', width: '100px' }
])
/** 弹窗搜索字段 */
const pickerSearchItems = reactive<MyFormItemAttr[]>([
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '货主全称 / 简称 / 联系人' }
  }
])

/** 确认选择 */
function handlePickerConfirm(ids: any[], rows: Record<string, any>[]) {
  pickerIds.value = ids
  pickerRows.value = rows
  pickerNames.value = rows.map((row) => row.shortName ?? row.name)
  ElMessage.success(`已选择 ${ids.length} 个货主`)
}

/** 移除标签 */
function removePickerTag(name: string) {
  const index = pickerRows.value.findIndex((row) => (row.shortName ?? row.name) === name)
  if (index === -1) return
  const row = pickerRows.value[index]
  if (!row) return
  pickerRows.value.splice(index, 1)
  pickerNames.value.splice(index, 1)
  pickerIds.value = pickerIds.value.filter((id) => id !== row.id)
}
// #endregion

// #region 4. 选择司机（联动）
/** 调度表单 */
const dispatchForm = reactive<Record<string, any>>({ fleetId: 1, driverId: undefined })
/** 司机联动参数：车队变化会触发 EntitySelect 重新查询 */
const driverParams = reactive({ fleetId: dispatchForm.fleetId })
/** 已选司机名称 */
const selectedDriverName = ref('')

/** 车队变化：重查参数并清理已经失效的司机 */
watch(
  () => dispatchForm.fleetId,
  (fleetId) => {
    driverParams.fleetId = fleetId
    // 上游变化后，旧的司机可能不属于新车队，必须清空
    dispatchForm.driverId = undefined
    selectedDriverName.value = ''
  }
)

/** 司机变化回调 */
function handleDriverChange(_value: any, row: any) {
  selectedDriverName.value = row?.name ?? ''
}
// #endregion

// #region 5. 弹窗表单 + 树/字典/枚举
/** 弹窗引用 */
const dialogRef = ref<any>()
/** 弹窗提交中状态 */
const dialogLoading = ref(false)
/** 弹窗默认数据 */
const dialogDefault = reactive<Record<string, any>>({
  plateNo: '',
  vehicleType: 'ST',
  driverId: undefined,
  registerDate: ''
})
/** 弹窗表单配置 */
const dialogItems = reactive<MyFormItemAttr[]>([
  {
    type: 'input',
    prop: 'plateNo',
    label: '车牌号',
    fprops: { placeholder: '请输入车牌号', clearable: true }
  },
  {
    type: 'dict',
    prop: 'vehicleType',
    label: '车辆类型',
    fprops: { items: vehicleTypeDict, itemValueKey: 'code', placeholder: '请选择' }
  },
  {
    type: 'entity',
    prop: 'driverId',
    label: '绑定司机',
    fprops: { loadOptions: loadDrivers, params: { fleetId: 1 }, placeholder: '请选择' }
  },
  {
    type: 'date',
    prop: 'registerDate',
    label: '注册日期',
    fprops: { placeholder: '请选择日期', type: 'date', 'value-format': 'YYYY-MM-DD' }
  },
  {
    type: 'input',
    prop: 'remark',
    label: '备注',
    span: 2,
    fprops: { placeholder: '请输入备注' }
  }
])
/** 弹窗校验规则 */
const dialogRules = {
  plateNo: [{ required: true, message: '请输入车牌号', trigger: 'blur' }],
  driverId: [{ required: true, message: '请选择司机', trigger: 'change' }]
}

/**
 * 弹窗提交：模拟接口请求，成功后关闭
 * @param data 表单数据
 */
function handleDialogConfirm(data: Record<string, any>) {
  dialogLoading.value = true
  setTimeout(() => {
    dialogLoading.value = false
    console.log('dialog submit:', data)
    ElMessage.success('保存成功')
    dialogRef.value?.done()
  }, 600)
}

/** 树选择值 */
const departmentId = ref<any>()
/** 字典选择值 */
const dictValue = ref<any>()
// #endregion
</script>

<style scoped>
.demo-page {
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.demo-card {
  background: #fff;
  border-radius: 5px;
  padding: 12px 14px;
}

.demo-card__title {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-bottom: 12px;
  font-size: 14px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.demo-card__bar {
  width: 3px;
  height: 16px;
  border-radius: 2px;
  background: var(--el-color-primary);
}

.demo-actions {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 10px;
  margin-bottom: 12px;
}

.demo-inline-form {
  display: flex;
  flex-wrap: wrap;
  gap: 6px 18px;
}

.upload-placeholder {
  width: 100%;

  :deep(.el-upload-dragger) {
    padding: 16px 10px;
  }
}
</style>
