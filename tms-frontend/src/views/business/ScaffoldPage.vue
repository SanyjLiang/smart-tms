<template>
  <section class="scaffold">
    <el-card shadow="never" class="card">
      <div class="head">
        <el-icon :size="22" class="icon"><Tools /></el-icon>
        <div class="head-text">
          <h3 class="title">{{ title }}</h3>
          <p class="path">路由：<code>{{ path }}</code></p>
        </div>
        <el-tag type="warning" effect="plain" size="small">页面建设中</el-tag>
      </div>

      <el-alert type="info" :closable="false" show-icon class="tip">
        <template #title>菜单与路由已打通，页面待对应负责人补实现（当前不会 404）</template>
      </el-alert>

      <p v-if="note" class="note">说明：{{ note }}</p>

      <div class="section">
        <h4 class="section-title">本批已可用的模块</h4>
        <div class="links">
          <el-button
            v-for="item in readyLinks"
            :key="item.path"
            type="primary"
            plain
            @click="router.push(item.path)"
          >
            {{ item.text }}
          </el-button>
        </div>
      </div>

      <div class="actions">
        <el-button @click="router.back()">返回上一页</el-button>
        <el-button type="primary" @click="router.push('/dashboard')">回到工作台</el-button>
      </div>
    </el-card>
  </section>
</template>

<script setup lang="ts">
import { useRouter } from 'vue-router'
import { Tools } from '@element-plus/icons-vue'
import { SIDEBAR_MENU_TREE, isGroup } from '@/config/menu'

/**
 * 通用占位页（菜单已注册、页面待建设）
 * 由 `router/main/business/index.ts` 依据菜单配置统一挂载
 */
withDefaults(
  defineProps<{
    /** 菜单名称 */
    title: string
    /** 路由地址 */
    path: string
    /** 补充说明 */
    note?: string
  }>(),
  { note: '' }
)

const router = useRouter()

/** 已实现的模块（供占位页跳转） */
const readyLinks: Array<{ text: string; path: string }> = []
const walk = (nodes: Array<{ text: string; path?: string; status?: string; children?: unknown[] }>) => {
  for (const node of nodes) {
    if (isGroup(node as never)) {
      walk((node.children ?? []) as never)
      continue
    }
    if (node.status === 'ready' && node.path) readyLinks.push({ text: node.text, path: node.path })
  }
}
walk(SIDEBAR_MENU_TREE as never)
</script>

<style scoped>
.scaffold {
  padding-bottom: 12px;
}
.card {
  border: none;
  border-radius: 8px;
}
.head {
  display: flex;
  align-items: flex-start;
  gap: 12px;
  margin-bottom: 12px;
}
.icon {
  color: #409eff;
  margin-top: 2px;
}
.head-text {
  flex: 1;
  min-width: 0;
}
.title {
  margin: 0;
  font-size: 18px;
  font-weight: 700;
  color: #2c3e50;
}
.path {
  margin: 4px 0 0;
  font-size: 13px;
  color: #909399;
}
.tip {
  margin-bottom: 12px;
}
.note {
  margin: 0 0 12px;
  font-size: 13px;
  color: #606266;
}
.section {
  margin: 16px 0 20px;
}
.section-title {
  margin: 0 0 10px;
  font-size: 14px;
  font-weight: 700;
  color: #2c3e50;
}
.links {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
}
.actions {
  display: flex;
  gap: 8px;
  justify-content: flex-end;
  border-top: 1px solid #f0f2f5;
  padding-top: 14px;
}
</style>
