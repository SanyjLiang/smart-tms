<template>
  <el-radio-group v-model="active" aria-label="选择验证场景">
    <el-radio-button v-for="item in scenarios" :key="item.key" :value="item.key">{{
      item.title
    }}</el-radio-button>
  </el-radio-group>
  <p class="hint">本地示例数据 · 切换场景可验证不同字段、油卡状态筛选和无分页汇总。</p>
  <ListPage
    :key="scene.key"
    :table-id="scene.key"
    user-id="sample"
    :title="scene.title"
    row-key="id"
    :columns="scene.columns"
    :fields="scene.fields"
    :tabs="scene.tabs"
    :paginated="scene.paginated"
    :selectable="scene.paginated"
    :defaults="defaults"
    :load="load"
  >
    <template #actions="{ selected }">
      <el-button v-if="scene.paginated" :disabled="!selected.length" @click="showSelected(selected)"
        >查看已选（{{ selected.length }}）</el-button
      >
      <el-text v-else>客户新增统计</el-text>
    </template>
    <template #cell="{ column, row }">
      <StatusTag v-if="column.prop === 'status'" :value="row.status" :options="scene.options" />
      <template v-else>{{ row[column.prop as keyof ExampleRow] }}</template>
    </template>
    <template #summary="{ rows }">
      <el-text v-if="!scene.paginated"
        >新增客户合计：{{ rows.reduce((sum, r) => sum + r.amount, 0) }}</el-text
      >
    </template>
  </ListPage>
</template>
<script setup lang="ts">
import { ref, computed } from 'vue'
import { ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import type { ListQuery } from '@/components/listpage/type'
import { scenarios, queryExample, type ExampleRow } from './scenarios'
const active = ref('shipper')
const scene = computed(() => scenarios.find((s) => s.key === active.value)!)
const defaults = () => ({ keyword: '' })
async function load(query: ListQuery<ReturnType<typeof defaults>>) {
  return queryExample(scene.value, query)
}
function showSelected(rows: ExampleRow[]) {
  void ElMessageBox.alert(rows.map((r) => r.code).join('、'), '已选记录').catch(() => {})
}
</script>
<style scoped>
.hint {
  color: var(--el-text-color-secondary);
  margin: 10px 0;
}
</style>
