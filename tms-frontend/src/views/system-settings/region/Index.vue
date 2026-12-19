<template>
  <section class="region-layout">
    <el-card shadow="never">
      <template #header>
        <div class="tree-header">
          <strong>地区目录</strong>
          <el-button link type="primary" @click="refreshAll">刷新</el-button>
        </div>
      </template>
      <el-input
        v-model="keyword"
        clearable
        placeholder="筛选已加载的地区名称或编码"
        @input="tree?.filter($event)"
      />
      <el-tree
        :key="revision"
        ref="tree"
        class="tree-body"
        lazy
        :load="loadNodes"
        node-key="areaCode"
        :props="{ label: 'areaName', isLeaf: 'leaf' }"
        :filter-node-method="matches"
        :current-node-key="current.areaCode"
        :default-expanded-keys="expanded"
        highlight-current
        :expand-on-click-node="false"
        @node-click="selectNode"
      >
        <template #default="{ data }">
          <span>{{ data.areaName }}</span>
          <el-tag v-if="data.childCount" size="small" type="info">{{ data.childCount }}</el-tag>
        </template>
      </el-tree>
    </el-card>
    <ListPage
      ref="list"
      class="region-main"
      table-id="system-region"
      row-key="areaCode"
      :title="current.depth === 4 ? current.fullName : current.fullName + ' · 下级地区'"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :defaults="defaults"
      :load="load"
    >
      <template #actions>
        <el-button type="primary" :disabled="current.depth >= 4" @click="openForm(current)">
          {{ current.areaCode ? '新增下级地区' : '新增省级地区' }}
        </el-button>
        <el-text v-if="current.depth === 4" type="info"
          >已到末级，请选择上级目录维护同级地区</el-text
        >
      </template>
      <template #cell="{ row, column }">
        <el-tag v-if="column.prop === 'depth'" size="small">{{ levels[row.depth] }}</el-tag>
        <span v-else-if="column.prop === '__ops__'">
          <el-button link type="primary" @click="openForm(current, row as AreaRow)">编辑</el-button>
          <el-button v-if="row.depth < 4" link type="primary" @click="openForm(row as AreaRow)"
            >新增下级</el-button
          >
          <el-button
            link
            type="danger"
            :disabled="row.childCount > 0 || row.hasChildren || saving"
            @click="remove(row as AreaRow)"
            >删除</el-button
          >
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>
    <el-dialog
      v-model="visible"
      :title="editing ? '编辑地区' : '新增地区'"
      width="min(480px, 94vw)"
      :close-on-click-modal="false"
      :show-close="!saving"
      :close-on-press-escape="!saving"
    >
      <el-form label-width="90px" :disabled="saving" @submit.prevent="submit">
        <el-form-item label="上级地区">{{ parent.fullName }}</el-form-item>
        <el-form-item label="地区编码" required>
          <el-input v-model="code" maxlength="10" :disabled="editing" placeholder="请输入正整数" />
        </el-form-item>
        <el-form-item label="地区名称" required>
          <el-input v-model="name" maxlength="20" @input="fillFullName" />
        </el-form-item>
        <el-form-item label="地区全称" required>
          <el-input v-model="fullName" maxlength="50" @input="manualFullName = true" />
        </el-form-item>
      </el-form>
      <template #footer>
        <el-button :disabled="saving" @click="visible = false">取消</el-button>
        <el-button type="primary" :loading="saving" @click="submit">保存</el-button>
      </template>
    </el-dialog>
  </section>
</template>

<script setup lang="ts">
import { computed, nextTick, ref } from 'vue'
import {
  ElMessage,
  ElMessageBox,
  type LoadFunction,
  type TreeInstance,
  type FilterNodeMethodFunction
} from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import {
  listAreaNodes,
  listAreasPage,
  removeArea,
  saveArea,
  type AreaRow
} from '@/apis/system/area-store'

const user = useUserStore()
const levels = ['全部地区', '省级', '市级', '区县级', '街道乡镇']
const root: AreaRow = {
  areaCode: 0,
  parentCode: 0,
  depth: 0,
  areaName: '全部地区',
  fullName: '全部地区',
  childCount: 0
}
const tree = ref<TreeInstance>()
const list = ref<{ reset: () => Promise<void> }>()
const keyword = ref('')
const current = ref(root)
const revision = ref(0)
const path = ref<number[]>([0])
const expanded = computed(() => [...path.value])
const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'areaName',
    label: '地区名称',
    fprops: { placeholder: '搜索当前下级地区', clearable: true }
  }
]
const defaults = () => ({ areaName: '' })
const columns: ListColumn[] = [
  { prop: 'areaCode', label: '地区编码', width: '120' },
  { prop: 'areaName', label: '地区名称', 'min-width': 120 },
  { prop: 'fullName', label: '全称', 'min-width': 180 },
  { prop: 'depth', label: '层级', width: '100' },
  { prop: 'childCount', label: '下级数量', width: '100' },
  { prop: '__ops__', label: '操作', width: '180', fixed: 'right' }
]

const matches: FilterNodeMethodFunction = (value, data) => {
  return !value || data.fullName.includes(value) || String(data.areaCode).includes(value)
}

const loadNodes: LoadFunction = async (node, resolve, reject) => {
  if (!node.level) return resolve([root])
  try {
    const rows = await listAreaNodes(node.data.areaCode)
    resolve(
      rows.map((row) => ({
        ...row,
        leaf: row.depth >= 4 || (!row.hasChildren && !Number(row.childCount))
      }))
    )
    await nextTick()
    if (keyword.value) tree.value?.filter(keyword.value)
  } catch (error) {
    reject()
    ElMessage.error(error instanceof Error ? error.message : '地区目录加载失败')
  }
}

function load(query: ListQuery<ReturnType<typeof defaults>>) {
  return listAreasPage(
    current.value.areaCode,
    query.filters.areaName,
    query.pageIndex,
    query.pageSize
  )
}

function selectNode(row: AreaRow, node: Parameters<LoadFunction>[0]) {
  current.value = row
  const keys: number[] = []
  for (let item: typeof node | null = node; item?.level; item = item.parent)
    keys.unshift(item.data.areaCode)
  path.value = keys
  void list.value?.reset()
}

function refreshAll() {
  revision.value++
  void list.value?.reset()
}

const parent = ref(root)
const visible = ref(false)
const saving = ref(false)
const editing = ref(false)
const code = ref('')
const name = ref('')
const fullName = ref('')
const manualFullName = ref(false)

function openForm(upper: AreaRow, row?: AreaRow) {
  parent.value = upper
  editing.value = !!row
  code.value = row ? String(row.areaCode) : ''
  name.value = row?.areaName ?? ''
  fullName.value = row?.fullName ?? ''
  manualFullName.value = !!row && row.fullName !== suggestedName()
  visible.value = true
}

function suggestedName() {
  return (parent.value.areaCode ? parent.value.fullName + '|' : '') + name.value.trim()
}

function fillFullName() {
  if (!manualFullName.value) fullName.value = suggestedName()
}

async function submit() {
  if (saving.value) return
  if (!/^\d+$/.test(code.value)) return ElMessage.warning('地区编码须为正整数')
  if (fullName.value.trim().length > 50) return ElMessage.warning('地区全称不能超过 50 个字符')
  saving.value = true
  try {
    await saveArea(
      {
        areaCode: Number(code.value),
        parentCode: parent.value.areaCode,
        areaName: name.value,
        fullName: fullName.value
      },
      editing.value
    )
    visible.value = false
    ElMessage.success('保存成功')
    refreshAll()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    saving.value = false
  }
}

async function remove(row: AreaRow) {
  try {
    await ElMessageBox.confirm(
      '确认删除地区“' + row.fullName + '”（' + row.areaCode + '）？',
      '删除地区',
      { type: 'warning' }
    )
  } catch {
    return
  }
  saving.value = true
  try {
    await removeArea(row)
    ElMessage.success('删除成功')
    refreshAll()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '删除失败')
  } finally {
    saving.value = false
  }
}
</script>

<style scoped>
.region-layout {
  display: grid;
  grid-template-columns: 300px minmax(0, 1fr);
  gap: 12px;
  align-items: start;
}
.tree-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}
.tree-body {
  margin-top: 8px;
  max-height: calc(100vh - 260px);
  overflow: auto;
}
.tree-body :deep(.el-tag) {
  margin-left: 8px;
}
.region-main {
  min-width: 0;
}
</style>
