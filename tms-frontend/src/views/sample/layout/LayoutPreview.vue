<template>
  <AdminLayout
    v-model:collapsed="collapsed"
    :menus="menus"
    :menu-width="185"
    :show-logout="false"
    @search="showSearch"
    @notice-more="router.push('/announcements')"
    @setting="ElMessage.info('当前为布局示例')"
    @user-info="ElMessage.info('当前用户：演示账号')"
    @help="ElMessage.info('可从侧栏打开示例页，再切换或关闭标签页')"
  >
    <slot />
    <template #footer>零壹 TMS · 布局演示</template>
  </AdminLayout>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import { useRouter } from 'vue-router'
import type { Menu } from '@/apis/login/type'
import AdminLayout from '@/components/layout/AdminLayout.vue'
import { useNoticeStore } from '@/stores/notice'
import { useUserStore } from '@/stores/user'

const collapsed = ref(false)
const router = useRouter()
const menus: Menu[] = [
  { id: 'overview', text: '示例工作台', icon: 'IconHomeFilled', href: '/overview' },
  {
    id: 'examples',
    text: '操作演示',
    icon: 'IconGrid',
    children: [
      {
        id: 'lists',
        text: '列表组件',
        icon: 'IconDocument',
        children: [
          { id: 'todos', text: '待办示例', icon: 'IconDocument', href: '/todos' },
          { id: 'announcements', text: '公告示例', icon: 'IconBell', href: '/announcements' }
        ]
      }
    ]
  }
]

useUserStore().user = { id: 'sample-layout', username: '演示账号', userType: 'ADMIN', avatar: '/logo.jpg' }
useNoticeStore().notices = [
  {
    id: 'sample-unread',
    title: '布局示例已就绪',
    summary: '点击消息可将它标记为已读。',
    read: false
  },
  { id: 'sample-read', title: '菜单数据已加载', read: true }
]

function showSearch(keyword: string) {
  if (keyword) ElMessage.info(`搜索关键词「${keyword}」`)
}
</script>
