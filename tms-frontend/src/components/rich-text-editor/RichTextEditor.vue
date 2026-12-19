<template>
  <div class="rich-editor" :class="{ 'is-disabled': disabled }">
    <Toolbar
      v-show="!disabled"
      :editor="editorRef"
      :default-config="toolbarConfig"
      :mode="mode"
      class="toolbar"
    />
    <Editor
      :model-value="modelValue"
      :default-config="editorConfig"
      :mode="mode"
      :style="{ height, overflowY: 'auto' }"
      @on-created="created"
      @on-change="changed"
    />
  </div>
</template>

<script setup lang="ts">
import { shallowRef, watch, onBeforeUnmount } from 'vue'
import { Editor, Toolbar } from '@wangeditor/editor-for-vue'
import type { IDomEditor } from '@wangeditor/editor'
import '@wangeditor/editor/dist/css/style.css'
import type { RichTextMode } from './type'

const props = withDefaults(
  defineProps<{
    modelValue: string
    height?: string
    placeholder?: string
    disabled?: boolean
    mode?: RichTextMode
  }>(),
  {
    modelValue: '',
    height: '300px',
    placeholder: '请输入内容...',
    disabled: false,
    mode: 'default'
  }
)
const emit = defineEmits<{
  (e: 'update:modelValue', value: string): void
  (e: 'change', value: string): void
}>()
const editorRef = shallowRef<IDomEditor>()
const toolbarConfig = {}
const editorConfig = {
  placeholder: props.placeholder,
  readOnly: props.disabled
}

function created(editor: IDomEditor) {
  editorRef.value = editor
  if (props.modelValue && editor.getHtml() !== props.modelValue) editor.setHtml(props.modelValue)
}
function changed(editor: IDomEditor) {
  const html = editor.getHtml()
  emit('update:modelValue', html)
  emit('change', html)
}
watch(
  () => props.modelValue,
  (value) => {
    if (editorRef.value && value !== editorRef.value.getHtml()) editorRef.value.setHtml(value || '')
  }
)
watch(
  () => props.disabled,
  (value) => {
    if (!editorRef.value) return
    value ? editorRef.value.disable() : editorRef.value.enable()
  }
)
onBeforeUnmount(() => editorRef.value?.destroy())
</script>

<style scoped>
.rich-editor {
  overflow: hidden;
  border: 1px solid var(--el-border-color);
  border-radius: 4px;
}
.toolbar {
  border-bottom: 1px solid var(--el-border-color);
}
.rich-editor :deep(.w-e-text-container) {
  background: var(--el-bg-color);
}
.rich-editor.is-disabled {
  background: var(--el-fill-color-light);
}
</style>
