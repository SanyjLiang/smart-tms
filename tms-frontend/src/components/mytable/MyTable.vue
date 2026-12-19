<template>
  <section class="table-container">
    <!-- 表格顶部 -->
    <section v-if="tabtitle || $slots.header" class="table-header">
      <h3 v-if="tabtitle">{{ tabtitle }}</h3>
      <h3 v-else></h3>
      <!-- 顶部插槽，用于支持扩展顶部操作栏 -->
      <section class="header-slot">
        <slot name="header" :table="tableRef" :props="props"></slot>
      </section>
    </section>
    <!-- 表格主体 -->
    <el-table
      ref="tableRef"
      :data="tabdata.rows"
      :="reltabattr"
      @row-click="handleRowClick"
      @row-dblclick="handleRowDblclick"
      @selection-change="handleSelectionChange"
    >
      <template #empty><slot name="empty">暂无数据</slot></template>
      <!-- 多选列 -->
      <el-table-column
        v-if="istabmultiple"
        :reserve-selection="reserveSelection"
        type="selection"
        width="55"
      />
      <!-- 自定义展开行 -->
      <el-table-column v-if="istabexpand" fixed type="expand" width="30">
        <template #default="scope">
          <!-- 声明一个具名插槽，用于支持外部自定义扩展行显示内容 -->
          <slot name="customerexpand" :row="scope.row"></slot>
        </template>
      </el-table-column>
      <!-- 序号列 -->
      <el-table-column
        v-if="istabseq"
        fixed
        type="index"
        label="序号"
        width="60"
        align="center"
        :index="(index: number) => ++index"
      />
      <!-- 数据列 -->
      <el-table-column
        v-for="(column, index) in tabdatacolumns"
        :key="column.prop || index"
        :="column"
      >
        <template v-if="$slots.columnheader" #header>
          <slot name="columnheader" :column="column" />
        </template>
        <template #default="scope">
          <!-- 声明一个具名插槽，用于支持外部自定义单元格显示内容 -->
          <slot
            name="customercell"
            :column="column"
            :prop="column.prop"
            :index="scope.$index"
            :row="scope.row"
          >
            <!-- 数据列 -->
            <template v-if="column.prop !== 'operate'">
              {{ scope.row[column.prop] }}
            </template>
            <!-- 操作列 -->
            <template v-else>
              <el-button
                v-for="(btn, index) in taboperbtns"
                :key="btn.text || index"
                :size="btn.attr?.size || tabopercolumnattr?.size"
                :="btn.attr"
                @click="emit('taboper-click', scope.$index, scope.row, btn.evtname)"
              >
                {{ btn.text }}
              </el-button>
            </template>
          </slot>
        </template>
      </el-table-column>
    </el-table>
    <!-- 独立横向滚动条：放在数据区下方，只控制表格内容 -->
    <div ref="hScrollRef" class="table-hscroll" @scroll="onHScroll">
      <div class="table-hscroll__inner" :style="{ width: scrollWidth + 'px' }"></div>
    </div>
    <!-- 表格底部 -->
    <section class="table-footer">
      <!-- 底部插槽，用于支持扩展底部操作栏或表格底部标注 -->
      <section class="footer-slot">
        <slot name="footer" :table="tableRef" :props="props"></slot>
      </section>
      <!-- 分页组件 -->
      <el-pagination
        v-if="istabpage"
        layout="sizes, prev, pager, next, total"
        :hide-on-single-page="hideSinglePage"
        :size="reltabattr.psize"
        :page-sizes="[15, 30, 50, 100]"
        :total="tabdata.total"
        v-model:current-page="current"
        v-model:page-size="size"
        @change="changePage"
      />
    </section>
  </section>
</template>

<script setup lang="ts" generic="T extends Object">
import { type PropType, computed, nextTick, onBeforeUnmount, onMounted, ref, watch } from 'vue'
import type { TableInstance } from 'element-plus'
import {
  type MyTableAttr,
  type MyTableColumn,
  type MyTableOperationsColumn,
  type MyTableOperationsBtn,
  type PageDTO,
  createMyTableOperationsColumn,
  createPageDTO
} from './type'

// el-table的引用
const tableRef = ref<TableInstance>()

// 组件属性定义
const props = defineProps({
  /** 表格标题, 默认无标题 */
  tabtitle: String,
  hideSinglePage: { type: Boolean, default: true },
  reserveSelection: Boolean,
  /** 是否显示自定义展开行，默认不显示 */
  istabexpand: {
    type: Boolean,
    default: false
  },
  /** 是否显示序号列，默认不显示 */
  istabseq: {
    type: Boolean,
    default: false
  },
  /** 是否开启多选，默认不开启 */
  istabmultiple: {
    type: Boolean,
    default: false
  },
  /** 是否开启分页，默认开启 */
  istabpage: {
    type: Boolean,
    default: true
  },
  /** 表格属性 */
  tabattr: Object as PropType<MyTableAttr>,
  /** 表格列数据 */
  tabdatacolumns: Array as PropType<MyTableColumn[]>,
  /** 表格数据 */
  tabdata: {
    type: Object as PropType<PageDTO<T>>,
    default: () => createPageDTO()
  },
  /** 表操作列按钮数据 */
  taboperbtns: {
    type: Array as PropType<MyTableOperationsBtn[]>,
    default: () => []
  }
})

/**
 * 合并表格默认属性与传入属性
 */
const reltabattr = computed<MyTableAttr>(() => {
  // 默认属性
  const defaultAttrs: MyTableAttr = {
    psize: 'default',
    border: true,
    stripe: false,
    'highlight-current-row': true
  }
  return {
    ...defaultAttrs,
    ...props.tabattr
  }
})

/**
 * 合并操作列默认属性与传入属性
 */
const tabopercolumnattr = computed<MyTableOperationsColumn>(() => {
  const defaultCol = createMyTableOperationsColumn()
  if (props.tabdatacolumns) {
    const col = props.tabdatacolumns.find((column) => column.prop === 'operate')
    if (col) {
      return { ...defaultCol, ...col }
    }
  }
  return defaultCol
})

/**
 * 声明emit事件
 */
const emit = defineEmits<{
  /** 分页事件 */
  (event: 'page-change', data: PageDTO<T>): void
  /** 选中行事件 */
  (event: 'selection-change', data: Array<T>): void
  /** 行点击事件 */
  (event: 'row-click', data: T): void
  /** 行双击事件 */
  (event: 'row-dbclick', data: T): void
  /** 操作栏点击事件 */
  (event: 'taboper-click', index: number, row: T, evtname: string): void
}>()

/**
 * 多选框选中行发生改变时候触发
 * @param rows 当前选择的行
 */
function handleSelectionChange(rows: T[]) {
  emit('selection-change', rows)
}

/**
 * 单击行触发事件
 * @param row 当前点击的行
 */
function handleRowClick(row: T) {
  emit('row-click', row)
}

/**
 * 双击行触发事件
 * @param row 当前双击的行
 */
function handleRowDblclick(row: T) {
  emit('row-dbclick', row)
}

const current = ref(props.tabdata.pageIndex),
  size = ref(props.tabdata.pageSize)
watch(
  () => [props.tabdata.pageIndex, props.tabdata.pageSize] as const,
  ([p, n]) => {
    current.value = p
    size.value = n
  }
)
function changePage(p: number, n: number) {
  const index = n !== props.tabdata.pageSize ? 1 : p
  current.value = index
  if (index !== props.tabdata.pageIndex || n !== props.tabdata.pageSize)
    emit('page-change', createPageDTO({ pageIndex: index, pageSize: n }))
}
/** 表格内部横向滚动容器 */
function bodyScrollWrap(): HTMLElement | null {
  const root = (tableRef.value as unknown as { $el?: HTMLElement } | undefined)?.$el
  return root?.querySelector<HTMLElement>('.el-table__body-wrapper .el-scrollbar__wrap') ?? null
}

/** 左右滚动表格内容（工具栏小箭头使用） */
function scrollBy(delta: number) {
  bodyScrollWrap()?.scrollBy({ left: delta, behavior: 'smooth' })
}

/** 下方独立滚动条 */
const hScrollRef = ref<HTMLElement>()
const scrollWidth = ref(0)
/** 正在同步滚动位置，避免两个滚动容器互相触发 */
let syncing = false
let boundWrap: HTMLElement | null = null
let resizeObserver: ResizeObserver | null = null

/** 把内部滚动宽度同步到下方滚动条，并保持滚动位置一致 */
function syncScrollbarWidth() {
  const wrap = bodyScrollWrap()
  if (!wrap) return
  if (boundWrap !== wrap) {
    boundWrap?.removeEventListener('scroll', onTableScroll)
    boundWrap = wrap
    boundWrap.addEventListener('scroll', onTableScroll)
    // 表格列宽/数据变化后重新测量，避免下方滚动条长度不同步
    if (typeof ResizeObserver !== 'undefined') {
      resizeObserver?.disconnect()
      resizeObserver = new ResizeObserver(() => {
        scrollWidth.value = wrap.scrollWidth
      })
      resizeObserver.observe(wrap)
      const table = wrap.querySelector('table')
      if (table) resizeObserver.observe(table)
    }
  }
  scrollWidth.value = wrap.scrollWidth
  if (hScrollRef.value) hScrollRef.value.scrollLeft = wrap.scrollLeft
}

/** 下方滚动条滚动 → 表格内容跟随 */
function onHScroll() {
  const wrap = bodyScrollWrap()
  const bar = hScrollRef.value
  if (!wrap || !bar || syncing) return
  syncing = true
  wrap.scrollLeft = bar.scrollLeft
  window.setTimeout(() => {
    syncing = false
  }, 0)
}

/** 表格内容横向滚动 → 下方滚动条跟随 */
function onTableScroll() {
  const wrap = bodyScrollWrap()
  const bar = hScrollRef.value
  if (!wrap || !bar || syncing) return
  syncing = true
  bar.scrollLeft = wrap.scrollLeft
  window.setTimeout(() => {
    syncing = false
  }, 0)
}

onMounted(async () => {
  await nextTick()
  syncScrollbarWidth()
  window.addEventListener('resize', syncScrollbarWidth)
})
onBeforeUnmount(() => {
  window.removeEventListener('resize', syncScrollbarWidth)
  boundWrap?.removeEventListener('scroll', onTableScroll)
  resizeObserver?.disconnect()
})
watch(
  () => [props.tabdata.rows, props.tabdatacolumns],
  async () => {
    await nextTick()
    syncScrollbarWidth()
  }
)

defineExpose({ clearSelection: () => tableRef.value?.clearSelection(), scrollBy })
</script>
<style scoped>
.table-container {
  width: 100%;
  max-width: 100%;
  min-width: 0;
  background-color: white;
  border-radius: 5px;
  box-sizing: border-box;
  padding: 10px;
}
.table-header {
  margin: 0.8% 0.5%;
  display: flex;
  flex-direction: row;
  justify-content: space-between;
  align-items: center;
  .header-slot {
    display: flex;
    justify-content: flex-end;
    gap: 10px;
    align-items: center;
  }
}
/* 隐藏表格内部覆盖式横向滚动条，改用下方独立滚动条 */
.table-container :deep(.el-table .el-scrollbar__bar.is-horizontal) {
  display: none;
}

.table-hscroll {
  overflow-x: auto;
  overflow-y: hidden;
  margin-top: 4px;
}

.table-hscroll__inner {
  height: 1px;
}

.table-footer {
  margin: 1% 0.5%;
  display: flex;
  flex-direction: row;
  justify-content: space-between;
  align-items: flex-start;
  .footer-slot {
    display: flex;
    justify-content: flex-start;
    align-items: center;
    gap: 10px;
  }
}
</style>
