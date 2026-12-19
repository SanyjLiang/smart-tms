<template>
  <section class="order-list">
    <header class="order-list__header">
      <section class="order-list__title">
        <span class="order-list__bar" />
        <span>订单列表</span>
        <el-tag type="warning" size="small" effect="plain">占位页</el-tag>
      </section>
      <section class="order-list__actions">
        <el-button @click="loadRows">刷新本地模拟数据</el-button>
        <el-button type="primary" icon="IconPlus" @click="goCreate">新建订单</el-button>
      </section>
    </header>

    <el-alert
      class="order-list__tip"
      type="info"
      :closable="false"
      title="本页只是新建订单的返回落点"
      description="正式的订单列表（查询、分页、状态流转）由订单列表负责人实现。这里读取新建页写入的本地模拟数据，用来验证「保存后回到列表」的闭环。"
    />

    <!--
      占位表格：字段只是证明「新建 → 保存 → 回列表」闭环
      接真实接口后这些列整体替换，字段对照见 README「字段映射表」
    -->
    <el-table :data="rows" border empty-text="还没有模拟保存的订单，去新建一单试试">
      <!-- 接口字段：orderNo -->
      <el-table-column prop="orderNo" label="订单编号" min-width="200" />
      <!-- 接口字段是 consignor（货主名称）/ shipperId（货主ID），推荐展示名称 -->
      <el-table-column prop="shipperId" label="货主ID" width="120" />
      <!-- 接口字段：businessTypeCode，1002998 集装箱 / 1002996 普货 -->
      <el-table-column prop="businessTypeCode" label="运输类型" width="130">
        <template #default="{ row }">
          {{ row.businessTypeCode === TRANSPORT_TYPE.CONTAINER ? '集装箱运输' : '普货运输' }}
        </template>
      </el-table-column>
      <!-- 接口字段：loadTime / unloadTime（ISO 字符串，展示前建议 dayjs 格式化） -->
      <el-table-column prop="loadTime" label="装货时间" min-width="170" />
      <!-- 接口列表没有单趟金额字段，正式列换成 status（订单状态）或 createTime -->
      <el-table-column prop="singleTripReceiveAmount" label="单趟应收(元)" width="140" />
      <el-table-column prop="createTime" label="保存时间" min-width="190" />
      <!-- 行操作：编辑跳正式编辑页（/order/edit/:orderId），再建一单回新增页 -->
      <el-table-column label="操作" width="150" align="center">
        <template #default="{ row }">
          <el-link type="primary" underline="never" @click="goEdit(row.orderId)">编辑</el-link>
          <el-link type="primary" underline="never" class="order-list__row-link" @click="goCreate">
            再建一单
          </el-link>
        </template>
      </el-table-column>
    </el-table>
  </section>
</template>

<script setup lang="ts">
/**
 * ===================== 交接说明（给订单列表负责人） =====================
 * 本页现在是「订单列表占位页」，只读新建页写进 localStorage 的模拟数据。
 * 接真实列表按下面 3 步改，路由、页面路径、新建按钮都不用动：
 *   1. src/apis/order/index.ts 增加 queryOrderPage(query) → POST /order/page/query；
 *   2. 本页 loadRows() 换成调用该接口，并补上 loading / total / pageIndex / pageSize；
 *   3. el-table 的列按 README 的字段映射表换成接口字段（orderNo/consignor/status 等）。
 * 详细接口契约、字段表、验收清单见同目录 README.md。
 * =======================================================================
 */
import { onActivated, onMounted, ref } from 'vue'
import { useRouter } from 'vue-router'
import { TRANSPORT_TYPE } from '@/apis/order/constants'

/**
 * 本地模拟保存的订单（占位页专用，接真实接口后可删除）
 * 字段对应新建页 mockCreateOrder 写入 localStorage 的结构
 * FIXME[ORDER_LIST_API]：正式列表用 OrderPageVO，不再使用此类型
 */
interface MockOrderRow {
  orderId: number
  orderNo: string
  shipperId: number
  businessTypeCode: number
  loadTime?: string
  singleTripReceiveAmount?: number
  createTime: string
}

/**
 * 本地模拟数据存储键，与 src/apis/order/mock.ts 中的 ORDER_STORAGE_KEY 保持一致
 * 接真实接口后本常量连同 loadRows 里的 localStorage 读取一起删掉
 */
const ORDER_STORAGE_KEY = 'tms:mock:order-create'

const router = useRouter()

/**
 * 列表数据
 * 接接口后建议改为 ref<OrderPageVO[]>([])，并增加 total/pageIndex/pageSize 三个状态
 */
const rows = ref<MockOrderRow[]>([])

/**
 * 加载列表数据
 * FIXME[ORDER_LIST_API]：当前读 localStorage；正式实现替换为：
 *   const res = await queryOrderPage({ pageIndex, pageSize, ...查询条件 })
 *   rows.value = res.rows        // 文档同时返回 rows 和 list，用 rows 即可
 *   total.value = res.total
 * 同时把 onMounted(loadRows) 保留，作为首屏加载入口
 */
function loadRows() {
  try {
    const raw = localStorage.getItem(ORDER_STORAGE_KEY)
    rows.value = raw ? (JSON.parse(raw) as MockOrderRow[]) : []
  } catch {
    rows.value = []
  }
}

/**
 * 跳转新建订单
 * 路由 name 固定为 OrderCreate，不要改成字符串硬编码，避免以后改 path 时漏改
 */
function goCreate() {
  router.push({ name: 'OrderCreate' })
}

/** 跳转编辑订单：复用新建页组件，路由 name=OrderEdit */
function goEdit(orderId: number) {
  router.push({ name: 'OrderEdit', params: { orderId } })
}

onMounted(loadRows)
// 列表页被 KeepAlive 缓存时，从新建/编辑页返回不会重新 onMounted，需要在激活时刷新
onActivated(loadRows)
</script>

<style scoped>
.order-list {
  display: flex;
  flex-direction: column;
  gap: 12px;
  padding: 12px 14px;
  background-color: #fff;
  border-radius: 5px;
}

.order-list__header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
}

.order-list__title {
  display: flex;
  align-items: center;
  gap: 8px;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.order-list__bar {
  width: 3px;
  height: 16px;
  border-radius: 2px;
  background-color: var(--el-color-primary);
}

.order-list__actions {
  display: flex;
  align-items: center;
  gap: 10px;
}

.order-list__row-link {
  margin-left: 12px;
}

.order-list__tip {
  margin-bottom: 0;
}
</style>
