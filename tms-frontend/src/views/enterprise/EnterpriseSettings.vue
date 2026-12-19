<template>
  <div v-loading="loading">
    <el-alert v-if="error" :title="error" type="error" :closable="false">
      <el-button link type="primary" @click="load">重试</el-button>
    </el-alert>
    <el-form v-else label-width="150px" @submit.prevent>
      <template v-if="mode === 'business'">
        <el-form-item v-for="item in reminders" :key="item.key" :label="item.label">
          <div class="setting-input">
            <el-input v-model="form[item.key]" :aria-label="item.label" placeholder="员工编号，多个编号以逗号分隔" />
            <el-button type="primary" :loading="saving === item.key" :disabled="loading || !!saving || !ready"
              @click="saveReminder(item.key, item.label)">保存</el-button>
          </div>
        </el-form-item>
      </template>
      <template v-else>
        <el-form-item v-for="item in dingtalkFields" :key="item.key" :label="item.label">
          <el-input v-model="form[item.key]" :aria-label="item.label" :type="item.secret ? 'password' : 'text'"
            :autocomplete="item.secret ? 'new-password' : 'off'" />
        </el-form-item>
        <el-form-item>
          <el-button type="primary" :loading="saving === 'dingtalk'" :disabled="loading || !!saving || !ready" @click="saveDingTalk">保存</el-button>
        </el-form-item>
      </template>
    </el-form>
  </div>
</template>

<script setup lang="ts">
import { ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { enterpriseMock, enterpriseRequest, recordUrl, sameId } from '@/apis/enterprise'
import type { EnterpriseId, EnterpriseRow } from '@/apis/enterprise'
import { mockList, mockSave } from './mock'

const props = defineProps<{ enterpriseId: EnterpriseId; mode: 'business' | 'dingtalk' }>()
const reminders = [
  { key: 'contract_message_receiver', label: '合同到期提醒人' },
  { key: 'receive_order_message_receiver', label: '应收单消息接收人' }
]
const dingtalkFields = [
  { key: 'corpId', label: 'CorpId' }, { key: 'appKey', label: 'AppKey' },
  { key: 'appSecret', label: 'AppSecret', secret: true }, { key: 'aesKey', label: '加密 AES Key', secret: true },
  { key: 'aesToken', label: '签名 Token', secret: true }, { key: 'departmentId', label: '同步部门编号' }
]
const form = ref<EnterpriseRow>({})
const error = ref('')
const loading = ref(false)
const ready = ref(false)
const saving = ref('')
const businessPath = '/enterprise/businesssetting'
let version = 0

async function load() {
  const ticket = ++version
  const { enterpriseId, mode } = props
  loading.value = true
  ready.value = false
  error.value = ''
  form.value = {}
  try {
    let data: EnterpriseRow
    if (mode === 'dingtalk') {
      const current = enterpriseMock ? mockList('dingtalk').find((row) => sameId(row.enterpriseId, enterpriseId))
        : await enterpriseRequest<EnterpriseRow>('get', recordUrl('/dingtalk/config', enterpriseId))
      data = Object.fromEntries(dingtalkFields.map(({ key }) => [key, current?.[key] ?? '']))
    } else {
      const values = await Promise.all(reminders.map(async ({ key }) => {
        const current = enterpriseMock
          ? mockList('enterpriseSettings').find((row) => sameId(row.enterpriseId, enterpriseId) && row.settingKey === key)
          : await enterpriseRequest<EnterpriseRow>('get', businessPath + '/query-by-key', undefined, { enterpriseId, settingKey: key })
        return [key, current?.settingValue ?? '']
      }))
      data = Object.fromEntries(values)
    }
    if (ticket === version) {
      form.value = data
      ready.value = true
    }
  } catch (cause) {
    if (ticket === version) error.value = cause instanceof Error ? cause.message : '配置加载失败'
  } finally {
    if (ticket === version) loading.value = false
  }
}

async function save(key: string, task: () => Promise<void>) {
  if (saving.value || !ready.value) return
  saving.value = key
  try {
    await task()
    ElMessage.success('已保存')
  } catch (cause) {
    ElMessage.error(cause instanceof Error ? cause.message : '配置保存失败')
  } finally {
    saving.value = ''
  }
}

function saveReminder(key: string, label: string) {
  const ids = String(form.value[key] ?? '').split(/[,，]/).map((id) => id.trim()).filter(Boolean)
  if (ids.some((id) => !/^[1-9]\d{0,18}$/.test(id))) {
    ElMessage.warning('请输入有效的员工编号')
    return
  }
  const settingValue = [...new Set(ids)].join(',')
  const payload = { enterpriseId: props.enterpriseId, settingKey: key, settingName: label, settingValue }
  void save(key, async () => {
    if (enterpriseMock) {
      const id = String(payload.enterpriseId) + ':' + key
      const exists = mockList('enterpriseSettings').some((row) => row.id === id)
      mockSave('enterpriseSettings', 'id', { ...payload, id }, exists)
    } else {
      await enterpriseRequest('put', businessPath + '/modify-setting', payload)
    }
    form.value[key] = settingValue
  })
}

function saveDingTalk() {
  const payload: EnterpriseRow = { enterpriseId: props.enterpriseId }
  for (const { key } of dingtalkFields) payload[key] = String(form.value[key] ?? '').trim()
  if (payload.departmentId && !/^[1-9]\d{0,18}$/.test(payload.departmentId)) {
    ElMessage.warning('请输入有效的同步部门编号')
    return
  }
  if (!payload.departmentId) payload.departmentId = null
  void save('dingtalk', async () => {
    if (enterpriseMock) {
      const exists = mockList('dingtalk').some((row) => sameId(row.enterpriseId, payload.enterpriseId))
      mockSave('dingtalk', 'enterpriseId', {
        enterpriseId: payload.enterpriseId, corpId: payload.corpId, appKey: payload.appKey, departmentId: payload.departmentId
      }, exists)
    } else {
      await enterpriseRequest('post', '/dingtalk/config/save', payload)
    }
  })
}

watch(() => [props.enterpriseId, props.mode], load, { immediate: true })
</script>

<style scoped>
.setting-input { display: flex; gap: 8px; width: 100%; }
</style>
