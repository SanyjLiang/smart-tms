<template>
  <div class="voucher-groups">
    <section v-for="group in groups" :key="group.title" class="voucher-group">
      <h4>{{ group.title }}</h4>

      <template v-if="group.voucher">
        <el-descriptions :column="1" size="small">
          <el-descriptions-item label="提交人">{{ group.voucher.submitter }}</el-descriptions-item>
          <el-descriptions-item label="提交时间">{{
            group.voucher.submittedAt
          }}</el-descriptions-item>
        </el-descriptions>

        <ul v-if="group.voucher.images.length" class="voucher-images">
          <li v-for="(image, index) in group.voucher.images" :key="image.url">
            <button
              type="button"
              class="voucher-thumbnail"
              :aria-label="`预览${group.title}：${image.name}`"
              @click="openPreview(group.voucher, index, $event)"
            >
              <el-image :src="image.url" alt="" fit="contain">
                <template #error><span>图片加载失败</span></template>
              </el-image>
              <span>{{ image.name }}</span>
            </button>
          </li>
        </ul>
        <p v-else class="voucher-empty">暂无附件</p>
      </template>

      <p v-else class="voucher-empty">暂无{{ group.title }}</p>
    </section>
  </div>

  <el-image-viewer
    v-if="preview"
    :url-list="preview.urls"
    :initial-index="preview.index"
    teleported
    @close="closePreview"
  />
</template>

<script setup lang="ts">
import { computed, nextTick, ref } from 'vue'
import type { WaybillVoucher } from './type'

const props = defineProps<{
  loadingVoucher?: WaybillVoucher | null
  unloadingVoucher?: WaybillVoucher | null
}>()

const groups = computed(() => [
  { title: '装货凭证', voucher: props.loadingVoucher },
  { title: '卸货凭证', voucher: props.unloadingVoucher }
])

const preview = ref<{ urls: string[]; index: number } | null>(null)
let previewTrigger: HTMLElement | null = null

function openPreview(voucher: WaybillVoucher, index: number, event: MouseEvent) {
  previewTrigger = event.currentTarget instanceof HTMLButtonElement ? event.currentTarget : null
  preview.value = { urls: voucher.images.map((image) => image.url), index }
}

async function closePreview() {
  preview.value = null
  const trigger = previewTrigger
  previewTrigger = null
  await nextTick()
  trigger?.focus()
}
</script>

<style scoped>
.voucher-groups {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(min(100%, 250px), 1fr));
  gap: 12px;
}

.voucher-group {
  min-width: 0;
  padding: 12px;
  border: 1px solid var(--el-border-color-light);
  border-radius: var(--el-border-radius-base);
}

.voucher-group h4 {
  margin: 0 0 8px;
  font-size: 14px;
}

.voucher-images {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  padding: 0;
  margin: 8px 0 0;
  list-style: none;
}

.voucher-images li {
  min-width: 0;
  max-width: 100%;
}

.voucher-thumbnail {
  display: grid;
  width: 152px;
  max-width: 100%;
  padding: 6px;
  gap: 6px;
  border: 1px solid var(--el-border-color);
  border-radius: var(--el-border-radius-base);
  background: var(--el-bg-color);
  color: var(--el-text-color-primary);
  font: inherit;
  overflow-wrap: anywhere;
  cursor: pointer;
}

.voucher-thumbnail:hover {
  border-color: var(--el-color-primary);
}

.voucher-thumbnail .el-image {
  display: grid;
  height: 88px;
  place-items: center;
  background: var(--el-fill-color-light);
  color: var(--el-text-color-secondary);
}

.voucher-empty {
  margin: 0;
  color: var(--el-text-color-secondary);
  font-size: 13px;
}
</style>
