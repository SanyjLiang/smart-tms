<template>
  <ListPage
    ref="listRef"
    table-id="notice-list"
    :user-id="user.user?.id"
    title="通知公告"
    row-key="noticeId"
    :fields="fields"
    :columns="columns"
    :tabs="tabs"
    :defaults="defaults"
    :load="load"
  >
    <template #cell="{ row, column }">
      <el-tag v-if="column.prop === 'noticeTypeText'" effect="plain" :type="row.noticeTypeId === 1 ? 'primary' : 'success'">
        {{ row.noticeTypeText }}
      </el-tag>
      <el-button
        v-else-if="column.prop === 'title'"
        link
        type="primary"
        class="notice-title"
        @click="openDetail(row as NoticeRow)"
      >
        {{ row.title }}
      </el-button>
      <span v-else-if="column.prop === '__ops__'">
        <el-button link type="primary" @click="openDetail(row as NoticeRow)">查看</el-button>
      </span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <el-drawer v-model="detailVisible" :title="detail?.title || '通知详情'" size="720px">
    <template v-if="detail">
      <el-descriptions :column="2" border size="small" class="notice-meta">
        <el-descriptions-item label="类型">
          {{ detail.noticeTypeId === 1 ? '公告' : '动态' }}
        </el-descriptions-item>
        <el-descriptions-item label="来源">{{ detail.source || '—' }}</el-descriptions-item>
        <el-descriptions-item label="作者">{{ detail.author || '—' }}</el-descriptions-item>
        <el-descriptions-item label="文号">{{ detail.documentNumber || '—' }}</el-descriptions-item>
        <el-descriptions-item label="发布时间">{{ detail.publishTime || '—' }}</el-descriptions-item>
        <el-descriptions-item label="浏览量">
          {{ detail.pageViewCount ?? 0 }}（UV {{ detail.userViewCount ?? 0 }}）
        </el-descriptions-item>
      </el-descriptions>

      <div v-if="detail.contentHtml" class="notice-content" v-html="detail.contentHtml" />
      <pre v-else class="notice-content">{{ detail.contentText || '（无正文）' }}</pre>

      <el-alert
        v-if="detail.attachment"
        class="notice-attach"
        type="info"
        :closable="false"
        :title="`附件：${detail.attachment}`"
      />
    </template>
    <el-empty v-else description="加载中…" />
  </el-drawer>
</template>

<script setup lang="ts">
import { reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { getNoticeDetail, listNotices, readNotice } from '@/apis/notify'
import type { NoticeDetailVO, NoticeVO } from '@/apis/notify/type'

/**
 * 通知公告（J7-NOTIFY）
 *
 * 入口：企业办公 → 通知/公告（/business/oa/notice）
 * 接口：POST /notice/page/query 列表、GET /notice/detail/{id} 详情、GET /notice/read/{id} 已读
 *
 * 注意：正文是后端返回的 HTML（contentHtml），这里直接 v-html 渲染。
 * 内容来自自家后台编辑器，如需防御 XSS 应先接 DOMPurify 清洗。
 */

type NoticeRow = Record<string, any>

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const detailVisible = ref(false)
const detail = ref<NoticeDetailVO>()

/** 类型页签：公告 / 动态 */
const tabs = reactive<StatusOption[]>([
  { value: 'all', label: '全部' },
  { value: 1, label: '公告' },
  { value: 2, label: '动态' }
])

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'title',
    label: '标题',
    fprops: { placeholder: '标题关键字', clearable: true }
  }
]

const defaults = () => ({ title: '' })

const columns: ListColumn[] = [
  { prop: 'title', label: '标题', 'min-width': 320, fixed: 'left' },
  { prop: 'noticeTypeText', label: '类型', width: '100' },
  { prop: 'author', label: '发布人', width: '120' },
  { prop: 'source', label: '来源', 'min-width': 140 },
  { prop: 'publishTime', label: '发布时间', 'min-width': 170 },
  { prop: 'pageViewCount', label: '浏览量', width: '100' },
  { prop: '__ops__', label: '操作', width: '90', fixed: 'right' }
]

/** 列表加载 */
const load = async (query: ListQuery<Record<string, unknown>>) => {
  try {
    const page = await listNotices({
      pageIndex: query.pageIndex ?? 1,
      pageSize: query.pageSize ?? 10,
      title: String(query.filters.title ?? '').trim() || undefined,
      noticeTypeId:
        query.status && query.status !== 'all' ? Number(query.status) : undefined
    })
    return {
      rows: page.rows.map((row: NoticeVO) => ({
        ...row,
        noticeTypeText: row.noticeTypeId === 1 ? '公告' : '动态'
      })),
      total: page.total
    }
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '加载通知公告失败')
    return { rows: [], total: 0 }
  }
}

/** 打开详情（并记为已读） */
async function openDetail(row: NoticeRow) {
  detail.value = undefined
  detailVisible.value = true
  try {
    detail.value = await getNoticeDetail(Number(row.noticeId))
    // 阅读接口失败不影响正文展示
    void readNotice(Number(row.noticeId)).catch(() => undefined)
  } catch (error) {
    detailVisible.value = false
    ElMessage.error(error instanceof Error ? error.message : '加载详情失败')
  }
}
</script>

<style scoped>
.notice-title {
  padding: 0;
  height: auto;
  white-space: normal;
  text-align: left;
}
.notice-meta {
  margin-bottom: 16px;
}
.notice-content {
  line-height: 1.8;
  font-size: 14px;
  white-space: pre-wrap;
  word-break: break-word;
}
.notice-content :deep(img) {
  max-width: 100%;
}
.notice-attach {
  margin-top: 16px;
}
</style>