<template>
  <section class="sample-section">
    <h2>富文本编辑与打印</h2>
    <el-card shadow="never" header="富文本编辑">
      <div class="editor-options">
        <el-radio-group v-model="mode" aria-label="选择工具栏模式">
          <el-radio-button value="default">标准工具栏</el-radio-button>
          <el-radio-button value="simple">简洁工具栏</el-radio-button>
        </el-radio-group>
        <el-switch v-model="readOnly" active-text="只读" />
      </div>
      <RichTextEditor
        v-show="mode === 'default'"
        v-model="drafts.default"
        mode="default"
        :disabled="readOnly"
        height="320px"
      />
      <RichTextEditor
        v-if="hasOpenedSimple"
        v-show="mode === 'simple'"
        v-model="drafts.simple"
        mode="simple"
        :disabled="readOnly"
        height="320px"
      />
      <details class="editor-output">
        <summary>查看编辑器输出</summary>
        <pre>{{ drafts[mode] }}</pre>
      </details>
    </el-card>
    <el-card shadow="never" header="指定区域打印">
      <PrintView>
        <template #action>打印交接单</template>
        <article class="handover-sheet">
          <h3>物料交接单</h3>
          <p>示例单号 TMS-DEMO-001</p>
          <table>
            <thead>
              <tr>
                <th>物料</th>
                <th>数量</th>
                <th>交接状态</th>
              </tr>
            </thead>
            <tbody>
              <tr>
                <td>装卸封签</td>
                <td>24</td>
                <td>已核对</td>
              </tr>
              <tr>
                <td>防水文件袋</td>
                <td>12</td>
                <td>已核对</td>
              </tr>
            </tbody>
          </table>
          <p>交接人 ____________________</p>
        </article>
      </PrintView>
    </el-card>
  </section>
</template>

<script setup lang="ts">
import { reactive, ref, watch } from 'vue'
import PrintView from '@/components/print-view/PrintView.vue'
import RichTextEditor from '@/components/rich-text-editor/RichTextEditor.vue'
import type { RichTextMode } from '@/components/rich-text-editor/type'

const mode = ref<RichTextMode>('default')
const hasOpenedSimple = ref(false)
const readOnly = ref(false)
const drafts = reactive({
  default: '<p><strong>装货通知</strong></p><p>请在发车前核对件数并留存装车照片。</p>',
  simple: '<p>交接备注：核对数量后签字确认。</p>'
})

watch(mode, (value) => {
  if (value === 'simple') hasOpenedSimple.value = true
})
</script>

<style scoped>
.sample-section {
  display: grid;
  gap: 16px;
}
.sample-section h2 {
  margin: 0;
}
.editor-options {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 12px;
  margin-bottom: 12px;
}
.editor-output {
  margin-top: 12px;
}
.editor-output pre {
  white-space: pre-wrap;
  overflow-wrap: anywhere;
}
.handover-sheet {
  padding: 16px;
  color: #222;
  background: #fff;
}
.handover-sheet h3 {
  margin: 0 0 12px;
}
.handover-sheet table {
  width: 100%;
  border-collapse: collapse;
}
.handover-sheet th,
.handover-sheet td {
  padding: 8px 12px;
  border: 1px solid #bbb;
  text-align: left;
}
</style>
