<template>
  <section class="shipper-page">
    <section class="shipper-card">
      <!-- 查询条 -->
      <section class="filter-row">
        <el-form inline class="filter-form" @submit.prevent>
          <el-form-item label="关键字">
            <el-input
              v-model="searchData.keyword"
              placeholder="货主名称/货主简称/创建人"
              clearable
              style="width: 200px"
              @keyup.enter="handleSearch"
            />
          </el-form-item>
          <el-form-item>
            <el-button type="primary" icon="IconSearch" @click="handleSearch">查询</el-button>
            <el-button icon="IconReset" @click="handleReset">重置</el-button>
          </el-form-item>
        </el-form>
      </section>

      <!-- 工具栏 -->
      <div class="table-toolbar">
        <el-button type="primary" size="small" icon="IconPlus" @click="handleCreate">
          新建货主
        </el-button>
        <el-button size="small" :disabled="!hasSelection" @click="openAssignManager">
          分配业务负责人
        </el-button>
        <el-button size="small" :disabled="!hasSelection" @click="openAssignCustomerService">
          分配客服负责人
        </el-button>
        <el-button size="small" :disabled="!hasSelection" @click="openBatchAudit">
          批量审核
        </el-button>
        <el-button size="small" :disabled="!hasSelection" @click="openTrackDialog">
          添加跟进记录
        </el-button>
        <el-button size="small" :disabled="!hasSelection" @click="handleVerify">
          校验信息
        </el-button>
        <el-button
          size="small"
          :type="hasSelection ? 'danger' : ''"
          :disabled="!hasSelection"
          @click="handleDelete"
        >
          删除
        </el-button>
        <el-button size="small" :loading="exporting" @click="handleExport">导出</el-button>
      </div>

      <!-- Tab -->
      <el-tabs v-model="activeTab" class="table-tabs" @tab-change="handleTabChange">
        <el-tab-pane label="全部" name="all" />
        <el-tab-pane label="无业务负责人" name="noManager" />
      </el-tabs>

      <!-- 表格 -->
      <div v-loading="loading" class="table-body">
        <el-table
          :data="tableData.rows ?? []"
          row-key="shipperId"
          border
          size="small"
          class="shipper-table"
          @selection-change="handleSelectionChange"
        >
          <el-table-column type="selection" width="45" fixed="left" />

          <el-table-column prop="shortName" width="170" fixed="left">
            <template #header>
              <div class="filter-head">
                <span>货主简称</span>
                <el-input
                  v-model="filterData.shortName"
                  size="small"
                  placeholder="货主简称"
                  clearable
                >
                  <template #suffix>
                    <el-icon><Search /></el-icon>
                  </template>
                </el-input>
              </div>
            </template>
            <template #default="{ row }">
              <el-link type="primary" :underline="false" @click="openDetail(row)">
                {{ row.shortName || '-' }}
              </el-link>
            </template>
          </el-table-column>

          <el-table-column prop="shipperName" width="220">
            <template #header>
              <div class="filter-head">
                <span>货主名称</span>
                <el-input
                  v-model="filterData.consignor"
                  size="small"
                  placeholder="货主名称"
                  clearable
                >
                  <template #suffix>
                    <el-icon><Search /></el-icon>
                  </template>
                </el-input>
              </div>
            </template>
            <template #default="{ row }">
              <el-link type="primary" :underline="false" @click="openDetail(row)">
                {{ row.shipperName || '-' }}
              </el-link>
            </template>
          </el-table-column>

          <el-table-column prop="area" width="140">
            <template #header>
              <div class="filter-head">
                <span>所在地区</span>
                <el-select v-model="filterData.area" size="small" placeholder="请选择" clearable>
                  <el-option v-for="area in AREA_OPTIONS" :key="area" :label="area" :value="area" />
                </el-select>
              </div>
            </template>
          </el-table-column>

          <el-table-column prop="shipperNature" width="130">
            <template #header>
              <div class="filter-head">
                <span>货主类型</span>
                <el-select
                  v-model="filterData.shipperNature"
                  size="small"
                  placeholder="请选择"
                  clearable
                >
                  <el-option
                    v-for="item in SHIPPER_NATURE_OPTIONS"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ getShipperNatureText(row.shipperNature) }}
            </template>
          </el-table-column>

          <el-table-column prop="verifyFlag" width="130">
            <template #header>
              <div class="filter-head">
                <span>校验状态</span>
                <el-select
                  v-model="filterData.verifyFlag"
                  size="small"
                  placeholder="请选择"
                  clearable
                >
                  <el-option
                    v-for="item in VERIFY_FLAG_OPTIONS"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ getVerifyFlagText(row.verifyFlag) }}
            </template>
          </el-table-column>

          <el-table-column prop="tagType" width="130">
            <template #header>
              <div class="filter-head">
                <span>标签</span>
                <el-select v-model="filterData.tagType" size="small" placeholder="请选择" clearable>
                  <el-option
                    v-for="item in SHIPPER_TAG_OPTIONS"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ getShipperTagText(row.tagType) }}
            </template>
          </el-table-column>

          <el-table-column prop="grade" width="120">
            <template #header>
              <div class="filter-head">
                <span>等级</span>
                <el-select v-model="filterData.grade" size="small" placeholder="请选择" clearable>
                  <el-option
                    v-for="item in SHIPPER_GRADE_OPTIONS"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ getShipperGradeText(row.grade) }}
            </template>
          </el-table-column>

          <el-table-column prop="shipperType" width="130">
            <template #header>
              <div class="filter-head">
                <span>业务关系</span>
                <el-select
                  v-model="filterData.shipperType"
                  size="small"
                  placeholder="请选择"
                  clearable
                >
                  <el-option
                    v-for="item in SHIPPER_TYPE_OPTIONS"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ getShipperTypeText(row.shipperType) }}
            </template>
          </el-table-column>

          <el-table-column prop="taxPoint" label="税点" width="90" align="right" />

          <el-table-column prop="managerName" label="业务负责人" width="130">
            <template #header>
              <div class="filter-head">
                <span>业务负责人</span>
                <el-select
                  v-model="filterData.managerId"
                  size="small"
                  placeholder="请选择"
                  clearable
                >
                  <el-option
                    v-for="item in employeeOptions"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ row.managerName || '-' }}
            </template>
          </el-table-column>

          <el-table-column prop="customerServiceName" label="客服负责人" width="140">
            <template #header>
              <div class="filter-head">
                <span>客服负责人</span>
                <el-select
                  v-model="filterData.customerServiceId"
                  size="small"
                  placeholder="请选择"
                  clearable
                >
                  <el-option
                    v-for="item in employeeOptions"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              {{ row.customerServiceName || '-' }}
            </template>
          </el-table-column>

          <el-table-column
            prop="trackContent"
            label="最近跟进记录"
            width="180"
            show-overflow-tooltip
          >
            <template #default="{ row }">
              {{ row.trackContent || '-' }}
            </template>
          </el-table-column>

          <el-table-column prop="trackTime" label="最近跟进时间" width="180">
            <template #default="{ row }">
              {{ row.trackTime || '-' }}
            </template>
          </el-table-column>

          <el-table-column prop="auditStatus" width="120">
            <template #header>
              <div class="filter-head">
                <span>审核状态</span>
                <el-select
                  v-model="filterData.auditStatus"
                  size="small"
                  placeholder="请选择"
                  clearable
                >
                  <el-option
                    v-for="item in AUDIT_STATUS_OPTIONS"
                    :key="item.value"
                    :label="item.label"
                    :value="item.value"
                  />
                </el-select>
              </div>
            </template>
            <template #default="{ row }">
              <el-tag
                v-if="row.auditStatus !== null && row.auditStatus !== undefined"
                :type="getAuditStatusTagType(row.auditStatus)"
              >
                {{ getAuditStatusText(row.auditStatus) }}
              </el-tag>
              <span v-else>-</span>
            </template>
          </el-table-column>

          <el-table-column prop="createUserName" width="130">
            <template #header>
              <div class="filter-head">
                <span>创建人</span>
                <el-input
                  v-model="filterData.createUserName"
                  size="small"
                  placeholder="创建人"
                  clearable
                />
              </div>
            </template>
            <template #default="{ row }">
              {{ row.createUserName || '-' }}
            </template>
          </el-table-column>

          <el-table-column prop="createTime" label="创建时间" width="180" />

          <el-table-column width="100" fixed="right">
            <template #header>
              <div class="filter-head filter-head-action">
                <span>操作</span>
                <el-button link type="primary" @click="handleSearch">查询</el-button>
              </div>
            </template>
            <template #default="{ row }">
              <el-button link type="primary" @click="handleEdit(row)">编辑</el-button>
            </template>
          </el-table-column>
        </el-table>

        <!-- 分页 -->
        <div class="table-footer">
          <span class="total-text">共 {{ tableData.total }} 条</span>
          <el-pagination
            layout="prev, pager, next"
            :total="tableData.total"
            :current-page="tableData.pageIndex"
            :page-size="tableData.pageSize"
            @current-change="handleCurrentPageChange"
          />
          <el-select
            v-model="pageSize"
            class="page-size-select"
            size="small"
            @change="handlePageSizeChange"
          >
            <el-option
              v-for="size in PAGE_SIZE_OPTIONS"
              :key="size"
              :label="`${size} 条/页`"
              :value="size"
            />
          </el-select>
        </div>
      </div>
    </section>

    <!-- 基本信息抽屉 -->
    <shipper-detail-drawer
      v-model="detailVisible"
      :shipper-id="currentShipperId"
      :fallback="currentRow"
    />

    <!-- 分配业务负责人 -->
    <el-dialog v-model="managerDialog.visible" title="分配业务负责人" width="420px">
      <el-form label-width="96px">
        <el-form-item label="业务负责人">
          <el-select v-model="managerDialog.value" placeholder="请选择业务负责人" style="width: 100%">
            <el-option
              v-for="item in employeeOptions"
              :key="item.value"
              :label="item.label"
              :value="item.value"
            />
          </el-select>
        </el-form-item>
      </el-form>
      <p class="dialog-tip">已选择 {{ selectedRows.length }} 个货主</p>
      <template #footer>
        <el-button @click="managerDialog.visible = false">取消</el-button>
        <el-button type="primary" :loading="submitting" @click="submitAssignManager">确定</el-button>
      </template>
    </el-dialog>

    <!-- 分配客服负责人 -->
    <el-dialog v-model="customerServiceDialog.visible" title="分配客服负责人" width="420px">
      <el-form label-width="96px">
        <el-form-item label="客服负责人">
          <el-select
            v-model="customerServiceDialog.value"
            placeholder="请选择客服负责人"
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
      </el-form>
      <p class="dialog-tip">已选择 {{ selectedRows.length }} 个货主</p>
      <template #footer>
        <el-button @click="customerServiceDialog.visible = false">取消</el-button>
        <el-button type="primary" :loading="submitting" @click="submitAssignCustomerService">
          确定
        </el-button>
      </template>
    </el-dialog>

    <!-- 批量审核 -->
    <el-dialog v-model="auditDialog.visible" title="批量审核" width="440px">
      <el-form label-width="96px">
        <el-form-item label="审核结果">
          <el-radio-group v-model="auditDialog.auditStatus">
            <el-radio :value="2">审核通过</el-radio>
            <el-radio :value="3">审核驳回</el-radio>
          </el-radio-group>
        </el-form-item>
        <el-form-item label="审核意见">
          <el-input
            v-model="auditDialog.auditRemark"
            type="textarea"
            :rows="3"
            maxlength="200"
            show-word-limit
            placeholder="驳回时建议填写原因"
          />
        </el-form-item>
      </el-form>
      <p class="dialog-tip">已选择 {{ selectedRows.length }} 个待审核货主</p>
      <template #footer>
        <el-button @click="auditDialog.visible = false">取消</el-button>
        <el-button type="primary" :loading="submitting" @click="submitAudit">确定</el-button>
      </template>
    </el-dialog>

    <!-- 添加跟进记录 -->
    <el-dialog v-model="trackDialog.visible" title="添加跟进记录" width="520px">
      <el-form label-width="96px">
        <el-form-item label="跟进方式" required>
          <el-radio-group v-model="trackDialog.trackWay">
            <el-radio v-for="item in TRACK_WAY_OPTIONS" :key="item.value" :value="item.value">
              {{ item.label }}
            </el-radio>
          </el-radio-group>
        </el-form-item>
        <el-form-item label="被拜访人" required>
          <el-input v-model="trackDialog.intervieweeName" placeholder="例如：张三" clearable />
        </el-form-item>
        <el-form-item label="跟进时间" required>
          <el-date-picker
            v-model="trackDialog.trackTime"
            type="datetime"
            value-format="YYYY-MM-DD HH:mm:ss"
            placeholder="请选择跟进时间"
            style="width: 100%"
          />
        </el-form-item>
        <el-form-item label="跟进内容">
          <el-input
            v-model="trackDialog.trackContent"
            type="textarea"
            :rows="3"
            maxlength="300"
            show-word-limit
            placeholder="例如：已电话沟通，客户要求下周提供报价"
          />
        </el-form-item>
        <el-form-item label="下次跟进">
          <el-date-picker
            v-model="trackDialog.nextTrackTime"
            type="datetime"
            value-format="YYYY-MM-DD HH:mm:ss"
            placeholder="选填"
            style="width: 100%"
          />
        </el-form-item>
        <el-form-item label="备注">
          <el-input v-model="trackDialog.remark" maxlength="100" placeholder="选填" clearable />
        </el-form-item>
      </el-form>
      <p class="dialog-tip">
        将按上面的内容给已选择的 {{ selectedRows.length }} 个货主各写一条跟进记录
      </p>
      <template #footer>
        <el-button @click="trackDialog.visible = false">取消</el-button>
        <el-button type="primary" :loading="submitting" @click="submitTrack">确定</el-button>
      </template>
    </el-dialog>

    <!-- 校验结果 -->
    <el-dialog v-model="verifyDialog.visible" title="校验结果" width="600px">
      <el-alert
        v-if="verifyDialog.failed.length === 0"
        type="success"
        :closable="false"
        title="全部货主校验通过"
        show-icon
      />
      <template v-else>
        <el-alert
          type="warning"
          :closable="false"
          show-icon
          title="以下货主仍未通过校验，请补全信息后重新校验"
        />
        <el-table :data="verifyDialog.failed" size="small" border max-height="320" class="verify-table">
          <el-table-column prop="shipperName" label="货主名称" min-width="180" />
          <el-table-column prop="shortName" label="货主简称" width="150">
            <template #default="{ row }">{{ row.shortName || '-' }}</template>
          </el-table-column>
          <el-table-column label="校验状态" width="110">
            <template #default>
              <span class="problem-text">未通过</span>
            </template>
          </el-table-column>
        </el-table>
      </template>
      <template #footer>
        <el-button type="primary" @click="verifyDialog.visible = false">知道了</el-button>
      </template>
    </el-dialog>
  </section>
</template>

<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import { useRouter } from 'vue-router'
import { ElMessage, ElMessageBox } from 'element-plus'
import { Search } from '@element-plus/icons-vue'
import { createPageDTO, type PageDTO } from '@/components/mytable/type'
import {
  addShipperTrack,
  assignCustomerService,
  assignManager,
  batchAuditShippers,
  deleteShippers,
  exportShippers,
  listShippers,
  verifyShippers
} from '@/apis/shipper'
import type { ShipperListQuery, ShipperListVO } from '@/apis/shipper/type'
import { getEmployeeOptions } from '@/apis/organization'
import type { EmployeeOption } from '@/apis/organization/type'
import {
  AUDIT_STATUS_OPTIONS,
  SHIPPER_GRADE_OPTIONS,
  SHIPPER_NATURE_OPTIONS,
  SHIPPER_TAG_OPTIONS,
  SHIPPER_TYPE_OPTIONS,
  VERIFY_FLAG_OPTIONS,
  getAuditStatusTagType,
  getAuditStatusText,
  getShipperGradeText,
  getShipperNatureText,
  getShipperTagText,
  getShipperTypeText,
  getVerifyFlagText
} from '@/constants/shipper'
import ShipperDetailDrawer from './components/ShipperDetailDrawer.vue'

const router = useRouter()

const AREA_OPTIONS = ['华东', '华南', '华北', '西南', '东北']
const PAGE_SIZE_OPTIONS = [10, 15, 20, 50]
/** 跟进方式：1 微信，2 电话，3 面谈（与后端 trackWay 枚举一致） */
const TRACK_WAY_OPTIONS = [
  { label: '微信', value: 1 },
  { label: '电话', value: 2 },
  { label: '面谈', value: 3 }
]

// #region 查询
const searchData = reactive<ShipperListQuery>({
  pageIndex: 1,
  pageSize: 15,
  keyword: '',
  onlyNoManager: undefined
})

const createFilterData = () => ({
  shortName: '',
  consignor: '',
  area: undefined as string | undefined,
  shipperNature: undefined as number | undefined,
  verifyFlag: undefined as number | undefined,
  tagType: undefined as number | undefined,
  grade: undefined as number | undefined,
  shipperType: undefined as number | undefined,
  managerId: undefined as number | string | undefined,
  customerServiceId: undefined as number | string | undefined,
  auditStatus: undefined as number | undefined,
  createUserName: ''
})

const filterData = reactive(createFilterData())

const activeTab = ref<'all' | 'noManager'>('all')
const pageSize = ref(15)

/**
 * 执行搜索
 */
function handleSearch() {
  tableData.value.pageIndex = 1
  loadData()
}

/**
 * 重置查询和表头筛选
 */
function handleReset() {
  searchData.keyword = ''
  Object.assign(filterData, createFilterData())
  tableData.value.pageIndex = 1
  loadData()
}

/**
 * 切换「全部 / 无业务负责人」
 */
function handleTabChange(name: string | number) {
  searchData.onlyNoManager = name === 'noManager'
  tableData.value.pageIndex = 1
  loadData()
}
// #endregion

// #region 表格
const loading = ref(false)
const tableData = ref(createPageDTO<ShipperListVO>({ pageSize: 15 }))
const selectedRows = ref<ShipperListVO[]>([])
const hasSelection = computed(() => selectedRows.value.length > 0)

let requestSeq = 0

/**
 * 加载货主列表
 * @param done 加载完成后的回调（校验信息后需要按最新 verifyFlag 判断哪些没通过）
 */
function loadData(done?: () => void) {
  const seq = ++requestSeq
  loading.value = true
  listShippers(
    {
      ...searchData,
      ...filterData,
      pageIndex: tableData.value.pageIndex,
      pageSize: tableData.value.pageSize
    },
    (data: PageDTO<ShipperListVO>) => {
      if (seq !== requestSeq) return
      tableData.value = createPageDTO({
        ...data,
        rows: data.rows ?? []
      })
      selectedRows.value = []
      loading.value = false
      done?.()
    },
    (error: unknown) => {
      if (seq !== requestSeq) return
      loading.value = false
      ElMessage.error(resolveErrorMessage(error, '货主列表加载失败'))
    }
  )
}

/**
 * 页码变化
 */
function handleCurrentPageChange(pageIndex: number) {
  tableData.value.pageIndex = pageIndex
  loadData()
}

/**
 * 每页条数变化
 */
function handlePageSizeChange(size: number) {
  pageSize.value = size
  tableData.value.pageSize = size
  tableData.value.pageIndex = 1
  loadData()
}

/**
 * 表格多选
 */
function handleSelectionChange(rows: ShipperListVO[]) {
  selectedRows.value = rows
}

/**
 * 解析接口错误提示
 */
function resolveErrorMessage(error: unknown, fallback: string): string {
  if (error instanceof Error) return error.message
  if (error && typeof error === 'object' && 'message' in error) {
    const message = (error as { message?: unknown }).message
    if (typeof message === 'string' && message.length > 0) return message
  }
  return fallback
}

/**
 * 新建货主：跳转独立表单页 `/shipper/add`
 *
 * 不做弹窗，是因为字段有 20 多个还带四张子表，弹窗装不下也不好回填；
 * 编辑复用同一页面，路由 `/shipper/edit/:shipperId`。
 */
function handleCreate() {
  router.push('/shipper/add')
}

/**
 * 编辑货主：跳到同一套表单，页面按路由参数自动回填
 */
function handleEdit(row: ShipperListVO | Record<string, unknown>) {
  const shipper = row as ShipperListVO
  router.push(`/shipper/edit/${shipper.shipperId}`)
}

/**
 * 批量删除（DELETE /delete?shipperIds=）
 *
 * 后端是逻辑删除，会连带把联系人/开票/地址/收付款方式一起标记删除。
 */
async function handleDelete() {
  if (!requireSelection()) return
  const names = selectedRows.value
    .map((row) => row.shortName || row.shipperName)
    .slice(0, 3)
    .join('、')
  const more = selectedRows.value.length > 3 ? ' 等' : ''
  try {
    await ElMessageBox.confirm(
      `确定删除「${names}」${more}共 ${selectedRows.value.length} 个货主吗？删除后不可恢复。`,
      '删除货主',
      { type: 'warning', confirmButtonText: '删除', cancelButtonText: '取消' }
    )
  } catch {
    return
  }

  submitting.value = true
  try {
    const count = await deleteShippers(selectedIds.value)
    ElMessage.success(`已删除 ${count} 个货主`)
    loadData()
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '删除货主失败'))
  } finally {
    submitting.value = false
  }
}

const exporting = ref(false)

/**
 * 导出（GET /export）
 *
 * 后端返回的是文件下载地址：真实模式直接新窗口打开；
 * mock 模式返回 data URL，用 a[download] 触发下载。
 */
async function handleExport() {
  exporting.value = true
  try {
    const url = await exportShippers()
    if (url.startsWith('data:')) {
      const link = document.createElement('a')
      link.href = url
      link.download = '货主列表.csv'
      link.click()
    } else {
      window.open(url, '_blank')
    }
    ElMessage.success('导出已开始')
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '导出货主失败'))
  } finally {
    exporting.value = false
  }
}
// #endregion

// #region 员工下拉（企业办公-组织结构 /employees/query）
const employeeOptions = ref<EmployeeOption[]>([])

/**
 * 拉员工列表：负责人下拉（业务负责人 + 客服负责人）共用一份
 *
 * 组织结构服务的 employeeId 是字符串（雪花 ID），整条链路都按 string 传，
 * 不要转 number，否则精度丢失后后端查不到人。
 */
async function loadEmployees() {
  try {
    employeeOptions.value = await getEmployeeOptions()
  } catch (error) {
    employeeOptions.value = []
    ElMessage.warning(resolveErrorMessage(error, '员工列表加载失败，负责人下拉暂不可用'))
  }
}
// #endregion

// #region 批量操作（分配负责人 / 审核 / 跟进 / 校验）
const submitting = ref(false)

/** 当前选中的货主 ID */
const selectedIds = computed(() => selectedRows.value.map((row) => row.shipperId))

const managerDialog = reactive({
  visible: false,
  value: undefined as string | undefined
})
const customerServiceDialog = reactive({
  visible: false,
  value: undefined as string | undefined
})
const auditDialog = reactive({
  visible: false,
  auditStatus: 2,
  auditRemark: ''
})
const trackDialog = reactive({
  visible: false,
  trackWay: 2,
  intervieweeName: '',
  trackTime: '',
  trackContent: '',
  nextTrackTime: '',
  remark: ''
})
const verifyDialog = reactive({
  visible: false,
  failed: [] as ShipperListVO[]
})

/** 没选数据时统一提示，避免每个入口重复写 */
function requireSelection() {
  if (selectedIds.value.length > 0) return true
  ElMessage.warning('请先选择货主')
  return false
}

/** 打开「分配业务负责人」 */
function openAssignManager() {
  if (!requireSelection()) return
  managerDialog.value = undefined
  managerDialog.visible = true
}

/** 提交「分配业务负责人」 */
async function submitAssignManager() {
  const managerId = managerDialog.value
  if (!managerId) {
    ElMessage.warning('请选择业务负责人')
    return
  }
  submitting.value = true
  try {
    await assignManager(selectedIds.value, managerId)
    ElMessage.success(`已为 ${selectedIds.value.length} 个货主分配业务负责人`)
    managerDialog.visible = false
    loadData()
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '分配业务负责人失败'))
  } finally {
    submitting.value = false
  }
}

/** 打开「分配客服负责人」 */
function openAssignCustomerService() {
  if (!requireSelection()) return
  customerServiceDialog.value = undefined
  customerServiceDialog.visible = true
}

/** 提交「分配客服负责人」 */
async function submitAssignCustomerService() {
  const employeeId = customerServiceDialog.value
  if (!employeeId) {
    ElMessage.warning('请选择客服负责人')
    return
  }
  submitting.value = true
  try {
    await assignCustomerService(selectedIds.value, employeeId)
    ElMessage.success(`已为 ${selectedIds.value.length} 个货主分配客服负责人`)
    customerServiceDialog.visible = false
    loadData()
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '分配客服负责人失败'))
  } finally {
    submitting.value = false
  }
}

/** 打开「批量审核」：只允许待审核的货主，和原型一致 */
function openBatchAudit() {
  if (!requireSelection()) return
  const notWaiting = selectedRows.value.filter((row) => row.auditStatus !== 1)
  if (notWaiting.length > 0) {
    const names = notWaiting.map((row) => row.shortName || row.shipperName).join('、')
    ElMessage.warning(`只能审核待审核的货主，请移除：${names}`)
    return
  }
  auditDialog.auditStatus = 2
  auditDialog.auditRemark = ''
  auditDialog.visible = true
}

/** 提交「批量审核」 */
async function submitAudit() {
  submitting.value = true
  try {
    await batchAuditShippers({
      shipperIds: selectedIds.value,
      auditStatus: auditDialog.auditStatus,
      auditRemark: auditDialog.auditRemark.trim() || undefined
    })
    ElMessage.success(`已审核 ${selectedIds.value.length} 个货主`)
    auditDialog.visible = false
    loadData()
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '批量审核失败'))
  } finally {
    submitting.value = false
  }
}

/** 打开「添加跟进记录」：默认跟进时间取当前时间 */
function openTrackDialog() {
  if (!requireSelection()) return
  trackDialog.trackWay = 2
  trackDialog.intervieweeName = ''
  trackDialog.trackTime = formatNow()
  trackDialog.trackContent = ''
  trackDialog.nextTrackTime = ''
  trackDialog.remark = ''
  trackDialog.visible = true
}

/** 当前时间，格式 YYYY-MM-DD HH:mm:ss（后端 date-time 能直接吃） */
function formatNow(): string {
  const now = new Date()
  const pad = (value: number) => String(value).padStart(2, '0')
  return (
    `${now.getFullYear()}-${pad(now.getMonth() + 1)}-${pad(now.getDate())} ` +
    `${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`
  )
}

/** 提交「添加跟进记录」 */
async function submitTrack() {
  if (!trackDialog.intervieweeName.trim()) {
    ElMessage.warning('请填写被拜访人')
    return
  }
  if (!trackDialog.trackTime) {
    ElMessage.warning('请选择跟进时间')
    return
  }
  submitting.value = true
  try {
    const count = await addShipperTrack(selectedIds.value, {
      trackWay: trackDialog.trackWay,
      intervieweeName: trackDialog.intervieweeName.trim(),
      trackTime: trackDialog.trackTime,
      trackContent: trackDialog.trackContent.trim() || undefined,
      nextTrackTime: trackDialog.nextTrackTime || undefined,
      remark: trackDialog.remark.trim() || undefined
    })
    ElMessage.success(`已为 ${count} 个货主添加跟进记录`)
    trackDialog.visible = false
    loadData()
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '添加跟进记录失败'))
  } finally {
    submitting.value = false
  }
}

/**
 * 校验信息：后端只回成功条数，缺项规则在后端
 *
 * 调完刷新列表，勾选的货主里 verifyFlag 仍不是 1 的，就是没通过校验的。
 */
async function handleVerify() {
  if (!requireSelection()) return
  const ids = [...selectedIds.value]
  try {
    await verifyShippers(ids)
    loadData(() => {
      verifyDialog.failed = (tableData.value.rows ?? []).filter(
        (row) => ids.includes(row.shipperId) && row.verifyFlag !== 1
      )
      verifyDialog.visible = true
    })
  } catch (error) {
    ElMessage.error(resolveErrorMessage(error, '校验失败'))
  }
}
// #endregion

// #region 基本信息抽屉
const detailVisible = ref(false)
const currentRow = ref<ShipperListVO | null>(null)
const currentShipperId = ref<number | null>(null)

/**
 * 打开货主基本信息
 */
function openDetail(row: ShipperListVO | Record<string, unknown>) {
  const shipper = row as ShipperListVO
  currentRow.value = shipper
  currentShipperId.value = shipper.shipperId
  detailVisible.value = true
}
// #endregion

onMounted(() => {
  loadEmployees()
  loadData()
})
</script>

<style scoped>
.shipper-page {
  display: flex;
  flex-direction: column;
  min-height: calc(100vh - var(--home-header-height, 60px) - 40px);
  background: #f0f2f5;
}

.shipper-card {
  padding: 12px 16px 8px;
  background: #fff;
  min-height: 420px;
}

.filter-row {
  padding-bottom: 8px;
}

.filter-form {
  display: flex;
  flex-wrap: nowrap;
  align-items: center;
  gap: 8px;
}

.filter-form :deep(.el-form-item) {
  margin-right: 8px;
  margin-bottom: 0;
}

.filter-form :deep(.el-form-item__label) {
  color: #1f2329;
  font-weight: 500;
}

.table-toolbar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 8px;
}

.table-toolbar :deep(.el-button + .el-button) {
  margin-left: 0;
}

.table-tabs :deep(.el-tabs__header) {
  margin: 6px 0 0;
}

.table-tabs :deep(.el-tabs__nav-wrap::after) {
  height: 1px;
  background-color: #f0f0f0;
}

.table-body {
  min-height: 320px;
}

.shipper-table :deep(.el-table__header-wrapper th.el-table__cell) {
  padding: 6px 0;
  color: #1f2329;
  font-size: 13px;
  font-weight: 600;
  background: #fff;
}

.shipper-table :deep(.el-table__body-wrapper td.el-table__cell) {
  padding: 6px 0;
  font-size: 13px;
}

.shipper-table :deep(.el-table .cell) {
  line-height: 18px;
}

.filter-head {
  display: flex;
  flex-direction: column;
  gap: 4px;
  align-items: stretch;
  width: 100%;
}

.filter-head > span {
  text-align: left;
}

.filter-head :deep(.el-input__wrapper),
.filter-head :deep(.el-select__wrapper) {
  min-height: 26px;
  padding: 0 8px;
  box-shadow: 0 0 0 1px #e5e7eb inset;
}

.filter-head :deep(.el-input__inner),
.filter-head :deep(.el-select__placeholder) {
  font-size: 12px;
  font-weight: 400;
}

.filter-head-action {
  align-items: flex-start;
}

.filter-head-action :deep(.el-button) {
  height: 26px;
  padding: 0;
}

.table-footer {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding-top: 10px;
}

.total-text {
  color: #606266;
  font-size: 13px;
}

.page-size-select {
  width: 100px;
}

.dialog-tip {
  margin: 0;
  color: #8a9099;
  font-size: 12px;
}

.problem-text {
  color: #f56c6c;
}

.verify-table {
  margin-top: 8px;
}
</style>
