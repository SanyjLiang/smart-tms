<template>
  <el-card shadow="never" class="qr-card">
    <template #header>
      <div class="card-header">
        <div class="header-left">
          <span v-if="titleIcon" class="title-icon">
            <el-icon :size="14"><component :is="titleIcon" /></el-icon>
          </span>
          <span class="header-title">{{ title }}</span>
        </div>
      </div>
    </template>
    <div class="qr-list">
      <div v-for="item in items" :key="item.label" class="qr-item">
        <!-- 有图片地址时展示图片 -->
        <div v-if="item.src" class="qr-image">
          <img :src="item.src" :alt="item.label" />
        </div>
        <!-- 没有图片地址时展示占位框 -->
        <div v-else class="qr-image is-empty">
          <el-icon :size="26"><PictureFilled /></el-icon>
        </div>
        <span class="qr-label">{{ item.label }}</span>
      </div>
    </div>
  </el-card>
</template>

<script setup lang="ts">
import { PictureFilled } from '@element-plus/icons-vue'
import type { QrCodeItem } from '@/components/dashboard/type'

/**
 * 二维码卡片
 * 只负责排版，图片地址由页面层传入；地址为空时展示占位框
 */
interface Props {
  /** 二维码条目列表 */
  items?: QrCodeItem[]
  /** 卡片标题 */
  title?: string
  /** 标题前的方形图标，不传则不显示 */
  titleIcon?: any
}

withDefaults(defineProps<Props>(), {
  items: () => [],
  title: '扫码下载'
})
</script>

<style scoped>
.qr-card {
  border: none;
  border-radius: 8px;
}

.qr-card :deep(.el-card__header) {
  padding: 12px 16px;
}

.card-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.header-left {
  display: flex;
  align-items: center;
  gap: 8px;
}

.title-icon {
  width: 22px;
  height: 22px;
  border-radius: 6px;
  background-color: #409eff;
  color: #ffffff;
  display: flex;
  align-items: center;
  justify-content: center;
  flex-shrink: 0;
}

.header-title {
  font-size: 16px;
  font-weight: 700;
  color: var(--title-color, #2c3e50);
}

.qr-list {
  display: flex;
  align-items: flex-start;
  justify-content: center;
  gap: 28px;
  padding: 4px 0 8px;
}

.qr-item {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 8px;
}

.qr-image {
  width: 108px;
  height: 108px;
  border-radius: 6px;
  overflow: hidden;
  background-color: #ffffff;
  display: flex;
  align-items: center;
  justify-content: center;
}

/* 没有图片地址时的占位框 */
.qr-image.is-empty {
  border: 1px dashed #dcdfe6;
  background-color: #fafafa;
  color: #c0c4cc;
}

.qr-image img {
  width: 100%;
  height: 100%;
  object-fit: contain;
  display: block;
}

.qr-label {
  font-size: 13px;
  color: var(--desc-color, #606266);
}
</style>
