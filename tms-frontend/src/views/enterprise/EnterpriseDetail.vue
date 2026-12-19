<template>
  <div class="enterprise-detail">
  <h2>企业详情</h2>
  <el-space class="detail-toolbar">
    <el-button @click="router.push('/business/oa/enterprise')">企业信息</el-button>
    <el-button v-if="record" type="primary" @click="openEditor('base')">编辑企业信息</el-button>
  </el-space>
  <DetailPanel :loading="loading" :error="error" :empty="!record" @retry="load">
    <template v-if="record">
      <DetailSection title="基本信息"><EnterpriseRecord :record="record" :fields="baseFields" /></DetailSection>
      <DetailSection title="站点信息">
        <el-space class="detail-toolbar">
          <el-button @click="openEditor('domain')">编辑域名</el-button>
          <el-button @click="openEditor('website')">编辑站点描述</el-button>
        </el-space>
        <EnterpriseRecord :record="record" :fields="siteFields" />
      </DetailSection>
      <el-tabs v-model="tab" class="enterprise-tabs">
        <el-tab-pane label="银行信息" name="banks" lazy>
          <EnterprisePage kind="enterpriseBanks" :key="'banks-' + record.enterpriseId" :fixed-context="{ enterpriseId: record.enterpriseId }" />
        </el-tab-pane>
        <el-tab-pane label="发票信息" name="invoices" lazy>
          <EnterprisePage kind="enterpriseInvoices" :key="'invoices-' + record.enterpriseId" :fixed-context="{ enterpriseId: record.enterpriseId }" />
        </el-tab-pane>
        <el-tab-pane label="业务设置" name="business" lazy>
          <EnterpriseSettings :enterprise-id="record.enterpriseId" mode="business" />
        </el-tab-pane>
        <el-tab-pane label="流程配置" name="flowConfig" lazy>
          <EnterpriseFlowConfig :key="String(record.enterpriseId)" :enterprise-id="record.enterpriseId" />
        </el-tab-pane>
        <el-tab-pane label="钉钉设置" name="dingtalk" lazy>
          <EnterpriseSettings :enterprise-id="record.enterpriseId" mode="dingtalk" />
        </el-tab-pane>
      </el-tabs>
    </template>
  </DetailPanel>
  </div>

  <el-dialog v-model="editing" :title="titles[mode]" width="min(680px, 95vw)" :close-on-click-modal="!saving">
    <el-form label-width="140px" @submit.prevent>
      <el-form-item v-for="item in fields" :key="item.key" :label="item.label" :required="item.required">
        <EnterpriseField v-model="form[item.key]" :field="item">
          <EnterpriseFiles v-model="form[item.key]" :label="item.label" :folder="1" accept="image/*" />
        </EnterpriseField>
      </el-form-item>
    </el-form>
    <template #footer>
      <el-button :disabled="saving" @click="editing = false">取消</el-button>
      <el-button type="primary" :loading="saving" @click="save">保存</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import { ElMessage } from 'element-plus'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import DetailSection from '@/components/detail/DetailSection.vue'
import { currentEnterpriseId, enterpriseMock, enterpriseRequest, escapedHtml, plainText, sameId } from '@/apis/enterprise'
import type { EnterpriseRow } from '@/apis/enterprise'
import EnterprisePage from './EnterprisePage.vue'
import EnterpriseSettings from './EnterpriseSettings.vue'
import EnterpriseFlowConfig from './EnterpriseFlowConfig.vue'
import EnterpriseFiles from './EnterpriseFiles.vue'
import EnterpriseRecord from './EnterpriseRecord.vue'
import EnterpriseField from './EnterpriseField.vue'
import { enterpriseFields, field } from './definitions'
import { mockList, mockSave } from './mock'

const route = useRoute()
const router = useRouter()
const record = ref<EnterpriseRow>()
const tab = ref('banks')
const loading = ref(false)
const saving = ref(false)
const error = ref('')
const editing = ref(false)
const mode = ref<'base' | 'domain' | 'website'>('base')
const form = ref<EnterpriseRow>({})
const titles = { base: '编辑企业信息', domain: '编辑域名', website: '编辑站点描述' }
const fields = computed(() => mode.value === 'base' ? enterpriseFields : mode.value === 'domain'
  ? [field('domainName', '域名', { required: true })]
  : [field('websiteDesc', '站点描述', { type: 'textarea' })])
const baseFields = enterpriseFields.filter(({ key }) => !['websiteName', 'beiAnNo'].includes(key))
const siteFields = [field('websiteName', '站点名称'), field('beiAnNo', '备案号'), field('domainName', '域名'),
  field('websiteDesc', '站点描述', { type: 'textarea' })]

let version = 0
async function load() {
  const ticket = ++version
  record.value = undefined
  error.value = ''
  loading.value = true
  try {
    const enterpriseId = typeof route.query.enterpriseId === 'string' && route.query.enterpriseId
      ? route.query.enterpriseId : await currentEnterpriseId()
    const data = enterpriseMock
      ? mockList('enterprises').find((item) => sameId(item.enterpriseId, enterpriseId))
      : await enterpriseRequest<EnterpriseRow>('get', '/enterprise/baseinfo/query-enterprise', undefined, { enterpriseId })
    if (ticket === version) record.value = data ? { ...data, enterpriseId } : undefined
  } catch (cause) {
    if (ticket === version) error.value = cause instanceof Error ? cause.message : '企业详情加载失败'
  } finally {
    if (ticket === version) loading.value = false
  }
}

function openEditor(kind: typeof mode.value) {
  mode.value = kind
  form.value = { ...record.value, websiteDesc: plainText(record.value?.websiteDesc) }
  editing.value = true
}

async function save() {
  if (!record.value || saving.value) return
  const payload: EnterpriseRow = { enterpriseId: record.value.enterpriseId }
  for (const item of fields.value) {
    const value = form.value[item.key]
    payload[item.key] = typeof value === 'string' ? value.trim() : value
    if (item.required && (payload[item.key] == null || payload[item.key] === '')) {
      ElMessage.warning('请填写' + item.label)
      return
    }
  }
  if (mode.value === 'base') {
    for (const key of ['province', 'city', 'district']) {
      if (!payload[key]) continue
      if (!/^\d+$/.test(String(payload[key]))) {
        ElMessage.warning('省市区编码须为数字')
        return
      }
      payload[key] = Number(payload[key])
      const labelKey = key + 'Name'
      if (sameId(payload[key], record.value[key]) && record.value[labelKey])
        payload[labelKey] = record.value[labelKey]
    }
  }
  if (mode.value === 'website') payload.websiteDesc = escapedHtml(payload.websiteDesc ?? '')
  const endpoint = { base: 'update-enterprise', domain: 'update-domain', website: 'update-website' }[mode.value]
  saving.value = true
  try {
    if (enterpriseMock) mockSave('enterprises', 'enterpriseId', payload, true)
    else await enterpriseRequest('put', '/enterprise/baseinfo/' + endpoint, payload)
    ElMessage.success('已保存')
    editing.value = false
    await load()
  } catch (cause) {
    ElMessage.error(cause instanceof Error ? cause.message : '保存失败')
  } finally {
    saving.value = false
  }
}

watch(() => route.query.enterpriseId, () => {
  editing.value = false
  void load()
}, { immediate: true })
</script>

<style scoped>
.enterprise-detail { padding: 18px; }
.enterprise-detail h2 { margin: 0 0 12px; font-size: 20px; }
.detail-toolbar { margin-bottom: 12px; }
.enterprise-tabs { margin-top: 12px; }
</style>
